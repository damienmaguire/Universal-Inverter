# Universal-Inverter

[![Build status](../../actions/workflows/CI-build.yml/badge.svg)](../../actions/workflows/CI-build.yml)

Firmware for running the **Tesla Model 3 drive unit inverter**, fitted with Damien Maguire's replacement openinverter control board, on **motors other than the Tesla one**.

The first target is the **BMW 330e hybrid motor**, the electric motor built into the ZF 8HP hybrid gearbox. It has 8 pole pairs and a resolver for rotor position.

The firmware is based on David Fiddes's [stm32-sine M3_DU](https://github.com/davefiddes/stm32-sine/tree/M3_DU) firmware for Damien's [Tesla Model 3 inverter replacement project](https://github.com/damienmaguire/Tesla-Model-3-Drive-Unit). That firmware is itself a fork of Johannes Huebner's [stm32-sine](https://github.com/jsphuebner/stm32-sine).

## Where things stand

**Done on the bench:** the BMW (ZF IEP85) electric oil pump in the 8HP runs from this firmware over LIN. It reached 832 rpm with no faults. This pressurises the gearbox so it holds 6th gear. The motor can then be turned by hand through the output shaft, which is needed to set up the resolver.

**Still to do:** the 330e motor settings (see [330e motor settings still to do](#330e-motor-settings-still-to-do)). The motor has not been run from this firmware yet.

## Credits

* **David Fiddes**: the [M3_DU](https://github.com/davefiddes/stm32-sine/tree/M3_DU) firmware this is built on. It adds the Tesla Model 3 board, gate driver set-up and monitoring, and Tesla oil pump control.
* **Johannes Huebner**: the original [stm32-sine](https://github.com/jsphuebner/stm32-sine) inverter firmware and the [libopeninv](https://github.com/jsphuebner/libopeninv) library.
* **Ian**: the decode of the BMW 330e / 8HP LIN oil pump. His pump protocol code is reused from the open-source [8HP-TCU](https://github.com/damienmaguire/8HP-TCU) project (`src/linpump.cpp` and `include/linpump.h`).
* **Damien Maguire**: the hardware, this project and the working pump start-up sequence found on the bench.

## Branches

| Branch | What it is |
|---|---|
| `main` | The starting point of the repository. |
| `M3_DU` | An exact copy of David Fiddes's M3_DU branch, kept unchanged as a reference. |
| `BMW_PHEV` | Work for the BMW 330e motor and its 8HP gearbox: the BMW oil pump support described below, and later the motor settings. |

## Oil pump settings

These are in the **Oil Pump** section of the parameter list. The number after each name is its parameter ID.

| Parameter | ID | Choices / units | Default | What it does |
|---|---|---|---|---|
| `oilpump` | 170 | 0=Off, 1=Tesla, 2=BMW | Tesla | Which pump is fitted. **Off** means no pump and nothing is sent on the LIN bus, whatever the other settings say. |
| `bmwpumprpm` | 171 | rpm | 500 | BMW pump only, in **Norm** mode: the pump runs while the motor is slower than this. Above it, the gearbox's own mechanical pump takes over, as on the car. |
| `pumpmode` | 172 | 0=Off, 1=Norm, 2=Run | Norm | **Off** holds the pump off. **Norm** is normal automatic running. **Run** keeps the pump running all the time, even when the inverter is off or not in Run mode. Use Run to pressurise the gearbox so it holds a gear and the motor can be turned by hand to set up the resolver. |
| `bmwpumpop` | 173 | 0=Run55, 1=OpCC, 2=Op33 | Run55 | BMW pump only: the "run" command byte sent to the pump. 0x55 is what the 330e uses. **0xCC and 0x33 are untested** and the 330e never uses them. They are only there for bench experiments. |
| `bmwpumptmp` | 174 | °C, -1 to 150 | -1 | BMW pump only: the oil temperature told to the pump. -1 sends the standard 16 °C (byte 0x42). Any other value is sent instead. |

The Tesla pump settings from M3_DU (`pumpspeed`, `pumpspeedidle`, `tmpoillow`, `tmpoilhigh`, `tmpoilmax`) are unchanged. They only affect the Tesla pump. The BMW pump has no speed setting: it is either running or off.

### Oil pump readings (spot values)

| Value | ID | Meaning |
|---|---|---|
| `upmp` | 2064 | Pump supply voltage. |
| `pmprev` | 2065 | Pump speed (rpm). |
| `pmpcur` | 2067 | Pump current (A). BMW pump only. |
| `pmpeb0`, `pmpeb1` | 2068, 2069 | BMW pump error bytes, as reported by the pump. |
| `pmpfault` | 2070 | BMW pump fault summary: Temporary, Permanent, Comms, NoReply, NotDelivering. |
| `pmprpm` | 2071 | BMW pump speed from its status frame. Reads 0 if the pump has not answered for 1.8 s. |
| `pmpop` | 2072 | The command the BMW pump says it is acting on: 170 (0xAA) = off, 85 (0x55) = run. Reads 0 if the pump has not answered for 1.8 s. |

**Known issue:** on the real BMW pump the voltage and current readings look swapped. `pmpcur` showed about 12.18, which is probably the supply voltage. A fix is pending, so for now read `upmp` and `pmpcur` with care.

### BMW pump start-up sequence

The pump is strict about what it is sent. The firmware follows the sequence from Damien's working pump controller. The command frame (LIN ID 0x30) goes out every 20 ms:

1. **Cold start, 900 ms:** "off" (0xAA), temperature byte 0x0A, byte 6 = 0x73.
2. **Ready:** still "off", now with the normal temperature byte (0x42 unless `bmwpumptmp` is set).
3. **Start:** when the pump should run, the run byte (0x55) is sent with byte 6 still 0x73. The firmware then waits for a status frame (0x32) from the pump saying all is well.
4. **Running:** from then on, byte 6 of every command is a copy of byte 6 of the pump's last status frame (the "echo"). Without this echo the pump reports a comms fault.

To stop the pump the firmware sends "off" again. If the pump stops answering for 1.8 s, the sequence starts again from step 1.

## 330e motor settings still to do

Suggested starting values from the BMW EME3 calibration are in [`misc/bmw-330e-foc-suggested-params.json`](misc/bmw-330e-foc-suggested-params.json), with notes in [`misc/bmw-330e-foc-suggested-params.md`](misc/bmw-330e-foc-suggested-params.md).

These still have to be set, and where needed measured, on the bench before the motor is run:

* `polepairs` = 8
* `respolepairs` = 8
* `encmode`: the resolver mode to suit the 330e resolver
* `syncofs` and the other values that can only be found by measurement on the bench

## Estimated motor torque

The FOC firmware has a spot value `tqest` (ID 2073, unit Nm). It is an estimate of shaft torque from the measured `id` and `iq` currents, not a torque sensor:

T = 1.5 * pole pairs * (flux linkage * iq + (Ld - Lq) * id * iq)

`fluxlinkage` is in mWb and `lqminusld` is in mH. (Ld - Lq) is minus `lqminusld`. For the 330e calibration (8 pole pairs, flux linkage 45 mWb, Lq - Ld about 0.042 mH) this is about 0.54 Nm per amp of `iq` when `id` is 0.

Map `tqest` on the CAN map and send it to the 8HP controller's `TorqueSet` (Nm, signed). A gain of 1 sends whole Nm.

## 330e motor temperature sensor

Set `snsm` to 25 (BMW-330e) once the stator NTC is wired to the Tesla Model 3 motor-temp input. The table is from Damien's measurements of 6-50 °C (R25 2398 Ω, Beta 3868 K). Values outside that range are extrapolated from the Beta fit and are provisional.

The ADC counts use the same front end as the Tesla motor sensor in the M3_DU firmware: 1 kΩ from 3.3 V, 47 kΩ to ground, and a 12-bit ADC. Those resistor values come from the firmware tables (`misc/temp_sensors.ods`), not from a measurement on the board.

The 47 kΩ was chosen for Tesla's ~95 kΩ motor sensor. On this ~2.4 kΩ NTC the ADC barely moves above about 60 °C (less than one count per 2 °C around 100 °C). If you want a usable reading for BMW's 100 °C current derate, replace the 47 kΩ with 1.5 kΩ or 2.2 kΩ and the firmware table has to be rebuilt to match. Leave `tmpmmax` at 300 °C (derating off) until the reading has been checked against a thermometer.

## Hardware

The replacement Tesla Model 3 Drive Unit board (V3.2) can be bought from the [EV BMW](https://evbmw.com/index.php/evbmw-webshop/tesla-boards/tesla-model-3-du-32) web shop.

## Further reading

* Development of the Tesla board: <https://openinverter.org/forum/viewtopic.php?t=575>
* Damien Maguire's YouTube channel: <https://www.youtube.com/@Evbmw>
* The openinverter documentation: <https://openinverter.org/docs>

## Building the firmware

You need Linux, `git`, `make` and the `arm-none-eabi-gcc` compiler.

On Debian or Ubuntu, install them with:

```terminal
sudo apt-get install build-essential git gcc-arm-none-eabi
```

Get the code and switch to the BMW branch:

```terminal
git clone https://github.com/damienmaguire/Universal-Inverter.git
```

```terminal
cd Universal-Inverter
```

```terminal
git checkout BMW_PHEV
```

The libraries (libopencm3 and libopeninv) are git submodules. This command downloads them and builds libopencm3:

```terminal
make get-deps
```

There are two versions of the firmware, chosen with `CONTROL=`. The Tesla Model 3 rear drive unit uses **FOC**:

```terminal
make CONTROL=FOC clean all
```

The **SINE** version (used for the Tesla front drive unit) is built with:

```terminal
make CONTROL=SINE clean all
```

Both versions use the same build folder, so run `clean` when switching between them, as above. The result is `stm32_foc.bin` / `stm32_foc.hex` (or `stm32_sine.bin` / `stm32_sine.hex`) in the top folder.

**Code::Blocks:** open `sinus.cbp`. Its **FOC** and **SlipControl** (SINE) build targets run the same `make` commands.

### Unit tests

The unit tests run on the PC, not on the board. Build them with:

```terminal
make Test
```

Then run them with:

```terminal
test/test_sine
```

```terminal
libopeninv/test/test_libopeninv
```

### Loading the firmware

The firmware can be loaded with the [OpenInverter CAN Tool](https://github.com/davefiddes/openinverter-can-tool/):

```terminal
oic upgrade stm32_foc.bin
```

or with a JTAG/SWD adapter using [openocd](http://openocd.org/):

```terminal
make CONTROL=FOC flash
```

## Safety

This firmware drives high-voltage equipment and a motor that can move on its own. It is experimental, and the BMW motor support is not finished.

* Only work on high-voltage systems if you are trained to, and always check they are discharged before touching anything.
* Test on the bench with the motor and gearbox secured, and keep hands clear of anything that can turn.
* **Run** mode keeps the oil pump running whenever the board is powered, and pressurising the gearbox engages a gear. Turn `pumpmode` back to **Norm** or **Off** when you have finished setting up the resolver.
* Check every setting before giving the inverter high voltage or a torque request.

## Licence

This project is free software under the GNU General Public License version 3 or later. See [LICENSE](LICENSE).
