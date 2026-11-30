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
 * Placeholder for controlling the LIN electric oil pump used with the
 * BMW 330e (PHEV) gearbox motor.
 *
 * Frames not yet known - to be filled from a LIN capture of the 330e aux pump.
 * Until then this class sends nothing on the LIN bus and reads nothing back.
 * It has the same interface as TeslaM3OilPump so it can be swapped in easily.
 */

#ifndef BMWOILPUMP_H
#define BMWOILPUMP_H

#include "linbus.h"

class BmwOilPump
{
public:
   BmwOilPump();

   void SetLinInterface(LinBus* l);
   void Ms10Task();
   void Ms100Task();

private:
   LinBus* lin;
};

#endif // BMWOILPUMP_H
