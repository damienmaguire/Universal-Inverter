/*
 * This file is part of the stm32-sine project.
 *
 * Copyright (C) 2026 Damien Maguire <info@evbmw.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
/*
 * BMW 330e (ZF IEP85) LIN oil pump. See bmwoilpump.h for an overview and
 * linpump.h for the frame layout.
 */

#include "bmwoilpump.h"
#include "digio.h"
#include "errormessage.h"
#include "params.h"

//! \brief The pump keeps running until the motor is this much faster than
//! bmwpumprpm, so it does not flick on and off around the switch point
//! (LIN_HYST_RPM in the 8HP-TCU)
static const int32_t SpeedHysteresis = 50;

//! \brief Number of 1 ms protocol steps in each 10 ms task
static const int TicksPer10ms = 10;

//! \brief bmwpumptmp at this value means "use the standard temperature"
static const int32_t UseDefaultTemp = -1;

//! \brief Temperature byte sent during the first part of a cold start
//! (0x0A, -40 degC), from Damien's working pump controller
static const uint8_t ColdStartTempByte = 0x0A;

//! \brief Temperature byte sent after the cold start, unless bmwpumptmp is
//! set (0x42, 16 degC), from Damien's working pump controller
static const uint8_t DefaultTempByte = 0x42;

//! \brief Byte 6 sent until the pump has accepted the run command. This is
//! the value the pump itself sends back while it is off.
static const uint8_t StartEchoByte = 0x73;

//! \brief How long the cold start part lasts, in 10 ms steps (900 ms)
static const uint16_t ColdStartTicks = 90;

//! \brief Least time spent "off" with the normal temperature byte before the
//! run command is sent, in 10 ms steps (100 ms, five commands). Damien's notes
//! do not give a time for this step, so this is a short, safe pause.
static const uint16_t ReadyTicks = 10;

//! \brief If no status frame (0x32) arrives for this long, in 10 ms steps,
//! the start-up sequence begins again (1.8 s, the OEM bus fault time)
static const uint16_t NoReplyTicks = 180;

/**
 * \brief The command byte sent to make the pump run, chosen by bmwpumpop.
 * 0x55 is what the 330e uses. 0xCC and 0x33 exist in the pump's protocol
 * but are untested and the 330e calibration never uses them. They are only
 * here so they can be tried on the bench if the pump runs too slowly.
 * Byte 6 is not worked out from this byte: it follows the start-up sequence
 * below (0x73, then a copy of the pump's own byte 6).
 */
static uint8_t RunOperatingPoint()
{
   switch (Param::GetInt(Param::bmwpumpop))
   {
   case BMWPUMPOP_CC:
      return 0xCC;
   case BMWPUMPOP_33:
      return 0x33;
   default:
      return LINPUMP_OP_RUN;
   }
}

/**
 * \brief Initialise the BMW oil pump controller. The protocol timings are the
 * defaults in LinPump, which match the 8HP-TCU settings.
 */
BmwOilPump::BmwOilPump()
: lin(nullptr), pump(), polledId(0), speedLow(false), faultPosted(false),
  startState(START_COLD), stateTicks(0), statusAge(NoReplyTicks),
  status32{}, newStatus(false)
{
}

/**
 * \brief Remember which LIN port the pump is connected to and switch on the
 * LIN transceiver. This is the same port the Tesla oil pump uses.
 */
void BmwOilPump::SetLinInterface(LinBus* l)
{
   lin = l;

   DigIo::lin_wake.Clear();
   DigIo::lin_nslp.Set();
}

/**
 * \brief Decide whether the pump should run. This depends on "pumpmode":
 * - Off: never. The pump is sent the off command (0xAA) but still answers.
 * - Norm: only in Run mode and while the motor is slow enough that the
 *   gearbox's mechanical pump is not enough.
 * - Run: always, whatever the inverter is doing and however fast the motor
 *   turns. This pressurises the gearbox (it then holds a gear) so the motor
 *   can be turned by hand through the output shaft while setting up the
 *   resolver.
 */
bool BmwOilPump::PumpWanted()
{
   int32_t speed = Param::GetInt(Param::speed);
   int32_t onRpm = Param::GetInt(Param::bmwpumprpm);

   if (speed < 0)
      speed = -speed;

   if (speedLow)
      speedLow = speed < onRpm + SpeedHysteresis;
   else
      speedLow = speed < onRpm;

   switch (Param::GetInt(Param::pumpmode))
   {
   case PUMPMODE_OFF:
      return false;
   case PUMPMODE_RUN:
      return true;
   default:
      return Param::GetInt(Param::opmode) == MOD_RUN && speedLow;
   }
}

/**
 * \brief Pass the pump's answer to the frame we polled last time to the
 * protocol code. LinBus has already checked the LIN checksum. The pointer
 * covers the 8 data bytes followed by the checksum byte.
 */
void BmwOilPump::ProcessResponse()
{
   if (polledId != 0 && lin->HasReceived(polledId, 8))
   {
      uint8_t frame[9];
      const uint8_t* bytes = lin->GetReceivedBytes();

      for (int i = 0; i < 9; i++)
         frame[i] = bytes[i];

      if (polledId == LINPUMP_ID_STATUS)
      {
         // Keep our own copy of the status frame. Byte 6 is the "echo"
         // byte that has to be sent back to the pump in every command, and
         // the status, operating point and speed are shown from here so
         // they still show up if the checks below throw the frame away.
         for (int i = 0; i < 8; i++)
            status32[i] = frame[i];
         statusAge = 0;
         newStatus = true;

         // The shared protocol code expects byte 6 to be a check value of
         // byte 2 and drops the frame if it is not. On this pump byte 6 is
         // an echo byte, so swap in the value the check expects (and fix
         // the LIN checksum to suit). This only affects the copy handed
         // over for fault reporting.
         frame[6] = Lin::Crc8(&frame[2], 1);
         frame[8] = Lin::ChecksumEnhanced(Lin::Pid(polledId), frame, 8);
      }

      pump.OnResponse(polledId, frame, 9);
   }
   polledId = 0;
}

/**
 * \brief The temperature byte (byte 2) to send once the cold start is over:
 * bmwpumptmp + 50 if it is set, otherwise 0x42 (16 degC). This is what
 * Damien's working controller sends.
 */
static uint8_t TempByte()
{
   int32_t t = Param::GetInt(Param::bmwpumptmp);

   if (t == UseDefaultTemp)
      return DefaultTempByte;

   t += 50;
   return (uint8_t)(t < 0 ? 0 : (t > 255 ? 255 : t));
}

/**
 * \brief Step the start-up sequence once every 10 ms. It follows Damien's
 * working pump controller:
 * 1. Cold start: "off" (0xAA), temperature byte 0x0A, byte 6 0x73, for
 *    900 ms.
 * 2. Ready: still "off", now with the normal temperature byte, for at least
 *    100 ms.
 * 3. Starting: when the pump should run, send the run byte with byte 6 still
 *    0x73, and wait for a status frame saying all is well (byte 0 = 0).
 * 4. Running: from then on byte 6 of every command is a copy of byte 6 of the
 *    last status frame. Without this the pump reports a comms fault. When the
 *    pump should stop we send "off" but keep copying byte 6.
 * If the pump stops answering for 1.8 s we go back to step 1.
 */
void BmwOilPump::UpdateStartState(bool run)
{
   if (statusAge < NoReplyTicks)
      statusAge++;

   if (stateTicks < 0xFFFF)
      stateTicks++;

   if (startState != START_COLD && statusAge >= NoReplyTicks)
   {
      startState = START_COLD;
      stateTicks = 0;
   }

   switch (startState)
   {
   case START_COLD:
      if (stateTicks >= ColdStartTicks)
         startState = START_READY;
      break;
   case START_READY:
      if (run && stateTicks >= ColdStartTicks + ReadyTicks)
      {
         startState = START_STARTING;
         newStatus = false; // wait for a status frame sent after our command
      }
      break;
   case START_STARTING:
      if (!run)
         startState = START_READY;
      else if (newStatus && status32[0] == 0)
         startState = START_ECHO;
      break;
   default: // START_ECHO
      break;
   }
   newStatus = false;
}

/**
 * \brief Fill in our command frame (0x30) for the current step of the
 * start-up sequence. Bytes 3 to 5 stay 0 and byte 7 (the counter, 0 to 15,
 * one up for each command) comes from the shared protocol code.
 */
void BmwOilPump::FillCommand(uint8_t d[8], bool run)
{
   bool sendRun = run &&
                  (startState == START_STARTING || startState == START_ECHO);

   d[0] = sendRun ? RunOperatingPoint() : LINPUMP_OP_OFF;
   d[1] = 0; // no flags, as in Damien's working controller
   d[2] = startState == START_COLD ? ColdStartTempByte : TempByte();
   d[6] = startState == START_ECHO ? status32[6] : StartEchoByte;
}

/**
 * \brief Run the LIN schedule. The protocol code counts in 1 ms steps and
 * starts one frame every 10 ms, so ten steps here give exactly one frame.
 * Our command (0x30) goes every 20 ms, with a status request in between.
 */
void BmwOilPump::Ms10Task()
{
   ProcessResponse();

   bool run = PumpWanted();

   UpdateStartState(run);

   for (int i = 0; i < TicksPer10ms; i++)
   {
      LinSlot slot;

      if (pump.Tick1ms(true, run, 0, &slot))
      {
         if (slot.publish)
         {
            // Our command frame (0x30), filled in by the start-up sequence
            FillCommand(slot.data, run);
            lin->Request(slot.id, slot.data, sizeof(slot.data));
         }
         else
         {
            // Ask the pump for a status frame, read on the next tick
            lin->Request(slot.id, 0, 0);
            polledId = slot.id;
         }
      }
   }
}

/**
 * \brief Update the spot values and flag pump faults at a slower rate
 */
void BmwOilPump::Ms100Task()
{
   const LinPumpStatus& st = pump.Status();

   Param::SetInt(Param::pmprev, st.rpm);
   Param::SetFloat(Param::upmp, st.supplymV / 1000.0f);
   Param::SetFloat(Param::pmpcur, st.currentmA / 1000.0f);
   Param::SetInt(Param::pmpeb0, st.eb0);
   Param::SetInt(Param::pmpeb1, st.eb1);

   // The pump's own report of its speed and the command it is acting on.
   // These read 0 until the pump has answered and while its answers are
   // missing, so a 0 here can mean "no reply" as well as "stopped".
   if (statusAge < NoReplyTicks)
   {
      Param::SetInt(Param::pmprpm, status32[3] * 32);
      Param::SetInt(Param::pmpop, status32[2]);
   }
   else
   {
      Param::SetInt(Param::pmprpm, 0);
      Param::SetInt(Param::pmpop, 0);
   }

   uint8_t classes = pump.Classes();
   Param::SetInt(Param::pmpfault, classes);

   // Report only, as in the 8HP-TCU: log the fault once and keep running
   if (classes != 0 && !faultPosted)
   {
      ErrorMessage::Post(ERR_OILPUMPFAULT);
      faultPosted = true;
   }
   else if (classes == 0)
   {
      faultPosted = false;
   }
}

/**
 * \brief Called while another pump type is selected. Puts the protocol code
 * in its off state so that if BMW is selected again it starts cleanly
 * (clearing the pump's errors as the OEM does at switch-on). Sends nothing.
 */
void BmwOilPump::Stop()
{
   LinSlot slot;

   pump.Tick1ms(false, false, 0, &slot);
   polledId = 0;
   speedLow = false;
   startState = START_COLD;
   stateTicks = 0;
   statusAge = NoReplyTicks;
   newStatus = false;
}
