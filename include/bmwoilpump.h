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
 * Drives the ZF IEP85 electric oil pump of the BMW 330e (PHEV) gearbox over
 * LIN. The protocol itself lives in linpump.h / linpump.cpp, which are shared
 * with the 8HP-TCU project and follow Ian's decode in 330E_LIN_OIL_PUMP.md.
 * This class only moves the bytes between that code and the LIN port.
 *
 * The pump has no speed setting: it is either running or off. Here it is
 * told to run while the inverter is in Run mode and the motor is turning
 * slower than the "bmwpumprpm" parameter (500 rpm by default, as LinPumpRpm
 * in the 8HP-TCU). Above that speed the gearbox's own mechanical pump takes
 * over, as on the car.
 *
 * The "pumpmode" parameter changes this: Off keeps the pump off, Norm is the
 * behaviour above, and Run keeps the pump running all the time, even with the
 * inverter off. Run is there so the gearbox can be pressurised and the motor
 * turned by hand while setting up the resolver.
 *
 * The command frame follows the start-up sequence from Damien's working
 * pump controller (see UpdateStartState() in bmwoilpump.cpp): a 900 ms cold
 * start, then the run command, then byte 6 of every command is a copy of
 * byte 6 of the pump's last status frame. The pump needs that copy, or it
 * reports a comms fault.
 *
 * For bench tests, "bmwpumpop" picks the run command byte (0x55 normally;
 * 0xCC and 0x33 are untested) and "bmwpumptmp" sets the oil temperature sent
 * to the pump (-1 = the standard 16 degC, byte 0x42).
 *
 * Bus settings are the same as for the Tesla pump: 19200 baud on the same
 * LIN port, enhanced (LIN 2.x) checksum, 8-byte frames, one frame every
 * 10 ms.
 */

#ifndef BMWOILPUMP_H
#define BMWOILPUMP_H

#include "linbus.h"
#include "linpump.h"
#include <stdint.h>

class BmwOilPump
{
public:
   BmwOilPump();

   void SetLinInterface(LinBus* l);
   void Ms10Task();
   void Ms100Task();
   void Stop();

private:
   //! Steps of the start-up sequence, see UpdateStartState()
   enum StartState
   {
      START_COLD,     //!< "off", cold temperature byte, for 900 ms
      START_READY,    //!< "off", normal temperature byte
      START_STARTING, //!< run byte sent, waiting for a good status frame
      START_ECHO,     //!< pump accepted, byte 6 copied from the pump
   };

   void ProcessResponse();
   bool PumpWanted();
   void UpdateStartState(bool run);
   void FillCommand(uint8_t d[8], bool run);

private:
   LinBus*  lin;
   LinPump  pump;
   uint8_t  polledId;
   bool     speedLow;
   bool     faultPosted;
   StartState startState;
   uint16_t stateTicks;  //!< 10 ms steps since the sequence (re)started
   uint16_t statusAge;   //!< 10 ms steps since the last status frame
   uint8_t  status32[8]; //!< last status frame (0x32) from the pump
   bool     newStatus;   //!< a status frame arrived since the last step
};

#endif // BMWOILPUMP_H
