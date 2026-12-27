# Jaguar I-Pace FDU_V2 firmware notes

This branch adds `HW_IPACE` support for Damien Maguire's Jaguar I-Pace Front Drive Unit logic board rev 2 (`FDU_V2`) on top of the `M3_DU` FOC firmware.

The board is detected from the PC5 divider (47K to +5 V / 3K9 to GND, about 475 ADC counts, window 460–490). After detection, `hwver` should read `14=IPaceFDU`. If it reads `6=MiniMainboard`, stop and do not run the inverter.

## Pin map that differs from Tesla M3_DU

| Function | FDU_V2 pin | Notes |
|---|---|---|
| Start | PB6 | Tesla uses PD7 |
| Cruise | PB5 | Tesla uses this pin as SPI MOSI |
| Brake / Fwd / Rev | PE4 / PA4 / PA3 | Same as Tesla |
| T15 / MAIN_PSU_EN | PA2 / PA15 | Same as Tesla |
| LINK DISCH | PC10 | Active low at the MCU pin |
| Gate PSU status | PE2 | Optional, 3 V = OK |
| Throttle 1 / 2 | PC1 / PC0 | Standard order, not the swapped Tesla order |
| Heatsink / coolant / motor 1 / motor 2 | PC4 / PA0 / PC2 / PA1 | Do not treat PA0 and PA1 as extra heatsink sensors |
| HF resolver | PC6 excite, PA6/PA7 feedback | Same as Tesla, use `encmode=6` |

PWM polarity stays `pwmpol=ActHigh`. High-side buffer IC6 is non-inverting and low-side buffer IC9 is inverting, which matches the STM32 complementary outputs.

## Bench calibration items

These values are board-specific and still need a scope / meter check before HV:

1. **`il1gain` / `il2gain`**. Current-sense dividers are 2K61 / 5K1, not the Tesla 3K6 / 6K2. Start from the Tesla gains, then calibrate against a clamp meter.
2. **`udcgain`**. DC-link sense is an AMC1301 plus a gain-of-1 MCP6291 into PC3. Confirm volts against a meter at a known DC-link voltage.
3. **I-Pace NTC curves**. Heatsink, coolant, and both motor sensors need their own lookup tables. Until those curves exist, `tmphs`, `tmpm`, `tmpm2`, and `tmpwtr` are only rough indications. Heatsink derating uses PC4 only.
4. **PC10 discharge polarity**. At boot R80 holds PC10 low and LINK DISCH is on. Firmware drives PC10 high to turn discharge off. Confirm on the bench that PC10 high really disables discharge, and that a reset turns it back on.
5. **HF resolver scope check**. Keep `encmode=6` (HFResolver) and `pwmfrq=8.8 kHz`. Check the existing 28 µs / 85 µs sample delays against the FDU_V2 excite and sine/cosine waveforms.

Also check low-side PWM polarity during reset (R77–R79 pull PWM_xN up, which turns the low side on while the gate PSU is off) and the idle level of the PB12 fault NAND.
