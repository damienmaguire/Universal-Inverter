/*
 * This file is part of the stm32-sine project.
 *
 * Copyright (C) 2026 Damien Maguire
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
#ifndef IPACEFDU_H
#define IPACEFDU_H

#include <stdint.h>

/**
 * \brief Board support for the Jaguar I-Pace Front Drive Unit logic board
 * rev 2 (FDU_V2 / HW_IPACE).
 *
 * This board shares the Tesla M3 power-hold and ignition pins, but it does
 * not have the Tesla LIN oil pump or the STGAP1AS SPI gate drivers.
 */
class IPaceFdu
{
public:
    static void Initialize();
    static void Ms100Task();

private:
    static int32_t powerOffCountdown;
};

#endif // IPACEFDU_H
