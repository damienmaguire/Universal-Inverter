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

//! \brief bmwpumptmp at this value means "use the motor temperature"
static const int32_t UseMotorTemp = -1;

/**
 * \brief The command byte sent to make the pump run, chosen by bmwpumpop.
 * 0x55 is what the 330e uses. 0xCC and 0x33 exist in the pump's protocol
 * but are untested and the 330e calibration never uses them. They are only
 * here so they can be tried on the bench if the pump runs too slowly.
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
: lin(nullptr), pump(), polledId(0), speedLow(false), faultPosted(false)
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
      pump.OnResponse(polledId, lin->GetReceivedBytes(), 9);
   }
   polledId = 0;
}

/**
 * \brief Run the LIN schedule. The protocol code counts in 1 ms steps and
 * starts one frame every 10 ms, so ten steps here give exactly one frame.
 */
void BmwOilPump::Ms10Task()
{
   ProcessResponse();

   bool run = PumpWanted();
   // The pump wants the gearbox oil temperature. There is no sump sensor on
   // the inverter, so the motor temperature is the closest reading we have.
   // Setting bmwpumptmp to anything other than -1 sends that temperature
   // instead, to rule out a cold or warm-up reading slowing the pump down.
   int32_t oilTemp = Param::GetInt(Param::bmwpumptmp);

   if (oilTemp == UseMotorTemp)
      oilTemp = Param::GetInt(Param::tmpm);

   for (int i = 0; i < TicksPer10ms; i++)
   {
      LinSlot slot;

      if (pump.Tick1ms(true, run, oilTemp, &slot))
      {
         if (slot.publish)
         {
            // Our command frame (0x30). If the pump is told to run, swap
            // in the run byte chosen by bmwpumpop. Byte 6 is a check value
            // worked out from byte 0, so it is worked out again here.
            if (slot.id == LINPUMP_ID_CMD && slot.data[0] == LINPUMP_OP_RUN)
            {
               slot.data[0] = RunOperatingPoint();
               slot.data[6] = Lin::Crc8(slot.data, 1);
            }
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
   if (st.seen32 && !(pump.StatusWord() & LINPUMP_ST_NORX))
   {
      Param::SetInt(Param::pmprpm, st.rpm);
      Param::SetInt(Param::pmpop, st.opPoint);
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
}
