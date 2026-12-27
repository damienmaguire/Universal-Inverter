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

#include "ipacefdu.h"
#include "digio.h"
#include "params.h"
#include "hwdefs.h"

/**
 * \brief How long to wait before turning the logic supply off
 * after T15 goes away, in 100 ms ticks. Same delay as the Tesla M3 board.
 */
static const int32_t PowerOffDelay = 100;

/**
 * \brief Take control of the FDU_V2 power hold and DC-link discharge.
 *
 * Tesla M3 discharge on PE12 is active high: Clear() turns discharge off.
 * FDU_V2 is the opposite. PC10 goes through non-inverting buffer IC12, and
 * R80 pulls PC10 low at boot so discharge is ON while the MCU is in reset.
 * Driving PC10 HIGH turns discharge OFF. That is why this function Sets
 * hv_disch_en instead of Clearing it.
 *
 * MAIN_PSU_EN on PA15 is the same active-high power hold as Tesla M3.
 * Gate PSU enable follows MAIN_PSU_EN through IC13, so there is no extra
 * gate-driver SPI bring-up on this board.
 */
void IPaceFdu::Initialize()
{
    // Hold the 12 V logic supply now that firmware is running.
    DigIo::main_psu_en.Set();
    powerOffCountdown = PowerOffDelay;

    // PC10 HIGH -> IC12 output HIGH -> LINK DISCH off.
    DigIo::hv_disch_en.Set();
}

/**
 * \brief Keep the power hold alive while T15 is present, then shut down.
 *
 * GATE PSU STAT IN on PE2 is configured as an input (3 V = OK, 0 V = OFF)
 * but is not used to trip the inverter until the bench polarity is checked.
 */
void IPaceFdu::Ms100Task()
{
    // Keep LINK DISCH off for as long as firmware is in control.
    DigIo::hv_disch_en.Set();

    if (!DigIo::t15_ign.Get())
    {
        if (powerOffCountdown == PowerOffDelay)
        {
            Param::SetInt(Param::opmode, MOD_OFF);
            powerOffCountdown--;
        }
        else if (powerOffCountdown == 0)
        {
            // Release MAIN_PSU_EN. Once the MCU loses power, R80 pulls PC10
            // low again and the hardware turns LINK DISCH back on.
            DigIo::main_psu_en.Clear();
        }
        else
        {
            powerOffCountdown--;
        }
    }
    else
    {
        powerOffCountdown = PowerOffDelay;
        DigIo::main_psu_en.Set();
    }
}

int32_t IPaceFdu::powerOffCountdown;
