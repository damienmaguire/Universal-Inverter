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
 * Placeholder for the BMW 330e (PHEV) LIN oil pump.
 *
 * Frames not yet known - to be filled from a LIN capture of the 330e aux pump.
 * Nothing is sent on the LIN bus until the real message IDs and data layout
 * have been measured.
 */

#include "bmwoilpump.h"

/**
 * \brief Initialise the BMW oil pump controller
 */
BmwOilPump::BmwOilPump()
: lin(nullptr)
{
}

/**
 * \brief Remember which LIN port the pump is connected to. This is the same
 * port used by the Tesla oil pump. The LIN transceiver is already switched on
 * by the Tesla pump code.
 */
void BmwOilPump::SetLinInterface(LinBus* l)
{
   lin = l;
}

/**
 * \brief Fast loop for sending commands and reading the pump status.
 * Empty until the LIN frames are known from a capture.
 */
void BmwOilPump::Ms10Task()
{
}

/**
 * \brief Slow loop for oil temperature control.
 * Empty until the LIN frames are known from a capture.
 */
void BmwOilPump::Ms100Task()
{
}
