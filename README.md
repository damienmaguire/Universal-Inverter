# Universal-Inverter

[![Build status](../../actions/workflows/CI-build.yml/badge.svg)](../../actions/workflows/CI-build.yml)

Firmware for running the **Tesla Model 3 drive unit inverter**, fitted with Damien Maguire's replacement openinverter control board, on **motors other than the Tesla one**.

The first target is the **BMW 330e hybrid motor**, the electric motor built into the ZF 8HP hybrid gearbox. It has 8 pole pairs and a resolver for rotor position.

The firmware is based on David Fiddes's [stm32-sine M3_DU](https://github.com/davefiddes/stm32-sine/tree/M3_DU) firmware for Damien's [Tesla Model 3 inverter replacement project](https://github.com/damienmaguire/Tesla-Model-3-Drive-Unit). That firmware is itself a fork of Johannes Huebner's [stm32-sine](https://github.com/jsphuebner/stm32-sine).

## Where things stand

**Done on the bench:** the BMW (ZF IEP85) electric oil pump in the 8HP runs from this firmware over LIN. It reached 832 rpm with no faults. This pressurises the gearbox so it holds 6th gear. The motor can then be turned by hand through the output shaft, which is needed to set up the resolver.

**Next:** a starting set of 330e motor settings is in [`misc/bmw-330e-foc-bench-params.json`](misc/bmw-330e-foc-bench-params.json) (see [330e motor settings](#330e-motor-settings)). Several values are inferred from the BMW inverter software and must be checked on the bench. The motor has not been run from this firmware yet.

## Credits

* **David Fiddes**: the [M3_DU](https://github.com/davefiddes/stm32-sine/tree/M3_DU) firmware this is built on. It adds the Tesla Model 3 board, gate driver set-up and monitoring, and Tesla oil pump control.
* **Johannes Huebner**: the original [stm32-sine](https://github.com/jsphuebner/stm32-sine) inverter firmware and the [libopeninv](https://github.com/jsphuebner/libopeninv) library.
* **Ian**: the decode of the BMW 330e / 8HP LIN oil pump. His pump protocol code is reused from the open-source [8HP-TCU](https://github.com/damienmaguire/8HP-TCU) project (`src/linpump.cpp` and `include/linpump.h`). He also worked out the 330e motor values from the BMW inverter software.
* **Damien Maguire**: the hardware, this project and the working pump start-up sequence found on the bench.

## Branches

| Branch | What it is |
|---|---|
| `main` | The starting point of the repository. |
| `M3_DU` | An exact copy of David Fiddes's M3_DU branch, kept unchanged as a reference. |
| `BMW_PHEV` | Work for the BMW 330e motor and its 8HP gearbox: the BMW oil pump support and the 330e motor settings described below. |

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

## 330e motor settings

The motor settings for the BMW 330e motor are in [`misc/bmw-330e-foc-bench-params.json`](misc/bmw-330e-foc-bench-params.json). Load the file with the OpenInverter CAN Tool or the web interface. It starts from the Tesla rear drive unit bench file, so the Tesla board settings (current sensor gains, dead time, voltage measurement and so on) are kept, and only the motor settings are changed. The firmware's built-in defaults are not changed.

These are **bench settings only**. They limit the motor to 10 A and 3000 rpm. The motor is not to be run in the car until every value below has been checked on the bench.

### Where the numbers come from

The motor values come from Ian's study of the BMW EME inverter software for the F30 330e and the G30 530e / G20 330e. Both use the same motor and the same motor constants. In the table:

* **Confirmed** means the value was read directly from the BMW calibration.
* **Inferred** means it was worked out from the calibration and is probably right, but it is a starting point to check on the bench.
* **Unconfirmed** means it is a best guess only.

| What | BMW value | Label |
|---|---|---|
| Pole pairs | 8 | Inferred (from the torque constant) |
| Resolver pole pairs | 8 (gives the electrical angle directly) | Inferred |
| Stator resistance Rs | 14.4 mΩ | Inferred |
| Magnet flux linkage | 0.0457 V·s | Inferred |
| Ld / Lq, no load | 0.45 / 0.61 mH | Inferred |
| Ld / Lq, full current | 0.34 / 0.40 mH | Inferred |
| Phase current setting | 460 A | Confirmed |
| Phase current limit | 480 A (G30/G20), 450 A (F30), reduced above 100 °C motor temperature | Confirmed |
| Power limit | ±83 kW (G30/G20), ±80 kW (F30) | Confirmed |
| Maximum torque / speed | 270 Nm / 15000 rpm (BMW quotes 250-265 Nm) | Confirmed |
| Switching frequency | about 10 kHz | Unconfirmed |
| Resolver offset | about 2.9° electrical | Unconfirmed: measure it, do not use this number |

### Settings in the bench file

| Parameter | ID | Tesla bench file | 330e bench file | Notes |
|---|---|---|---|---|
| `polepairs` | 32 | 3 | 8 | Inferred. |
| `respolepairs` | 93 | 3 | 8 | Inferred. With both at 8 the resolver angle is used as the electrical angle directly. |
| `encmode` | 75 | 6 (HFResolver) | 6 (HFResolver) | The Tesla board's resolver input. Check the BMW resolver signals with a scope before trusting it. |
| `syncofs` | 70 | 2200 | 0 | Must be measured on the bench (see below). The Tesla value does not apply. |
| `fluxlinkage` | 140 | 90 | 45.7 | mWb. Inferred. Only used when `lqminusld` is above 0. |
| `lqminusld` | 139 | 0 | 0 | Kept at 0 (no reluctance torque) for bring-up. See below for the value to try later. |
| `iqkp`, `idkp` | 107, 149 | 32 | 32 | Kept low on purpose. See the current loop gains below. |
| `curki` | 108 | 200 | 1350 | Set so that `curki` / `iqkp` = Rs / L, which matches the controller to the motor. |
| `cogkp` | 159 | 70 | 0 | The Tesla anti-cogging setting does not apply to this motor. |
| `fmax` | 9 | 200 Hz | 400 Hz | Electrical frequency. 400 Hz is 3000 rpm with 8 pole pairs. |
| `throtcur` | 105 | 1 A/% | 1 A/% | Phase current per % of throttle. |
| `throtmax` / `throtmin` | 97 / 119 | 30 / -30 % | 10 / -10 % | With `throtcur` at 1 this limits the current to 10 A. |
| `ocurlim` | 22 | -3000 A | -600 A | Hardware over-current trip. Above the motor's 480 A limit, far below what the Tesla power stage can handle. The sign follows the negative current sensor gain. |
| `fwcurmax` | 144 | 0 A | 0 A | No field weakening during bring-up. |
| `pwmfrq` | 13 | 1 (8.8 kHz) | 1 (8.8 kHz) | The nearest choice to BMW's (unconfirmed) 10 kHz. |
| `oilpump` | 170 | not set | 2 (BMW) | The BMW LIN oil pump. |
| `pumpmode` | 172 | not set | 1 (Norm) | Use Run only while setting up the resolver. |

Everything else in the file is the same as the Tesla bench file. `bmwpumprpm`, `bmwpumpop` and `bmwpumptmp` are at their defaults.

### Current limit

The motor, not the Tesla inverter, sets the current limit. The phase current limit is `throtcur` × `throtmax`.

* Bench start: 1 A/% × 10 % = **10 A**.
* Highest value to use later: 4.5 A/% × 100 % = **450 A**. That is the F30 limit and is below the G30/G20 limit of 480 A, so it is safe for both motors.

BMW reduces the current above 100 °C motor temperature. This firmware can only do that with a working motor temperature sensor. There is no entry for the BMW sensor yet (`snsm` is still the Tesla setting and `tmpmmax` is 300 °C, so it is effectively off). Keep the current well below 450 A until the sensor is sorted out.

`idcmax` and `idcmin` are left at ±5000 A. For the car, set them to match the 83 kW power limit: 83000 ÷ battery voltage, for example about 237 A at 350 V.

### Speed limit

`fmax` is the electrical frequency: rpm = 60 × `fmax` ÷ 8. The bench file uses 400 Hz (3000 rpm). The highest value the parameter accepts is 1000 Hz, which is 7500 rpm. That is below BMW's 15000 rpm but enough for the gearbox input.

### Current loop gains

The usual way to set the gains of a current controller is:

* `iqkp` = `idkp` = L × ωc × 65536 ÷ Udc
* `curki` = Rs × ωc × 65536 ÷ Udc

where ωc is the controller speed in rad/s and Udc is the battery voltage. Using the lower, full-current inductance of 0.34 mH, Rs = 14.4 mΩ, ωc = 2π × 200 Hz and Udc = 360 V gives about `iqkp` = 78 and `curki` = 3300. At lower voltages both numbers go up.

The bench file uses `iqkp` = 32 and `curki` = 1350, the same ratio but less than half the calculated values. This gives a slower but stable current loop to start with. Raise both together, keeping the ratio, once the motor runs smoothly.

### Reluctance torque and field weakening (later)

Leave these at 0 until the motor runs well on the bench.

* `lqminusld`: try **0.06** mH (the full-current value) first. The no-load value is 0.16 mH. The parameter is stored in steps of 1/32, so these become 0.0625 and 0.156.
* `fwcurmax`: no more negative than about **-100 A**. That is roughly the flux linkage divided by Ld, the current that would cancel the magnet's flux.

### Bench bring-up order

Always on the bench, with the motor and gearbox secured. Never on the car.

1. **Load the bench file** and check that `polepairs`, `respolepairs`, `throtmax` and `fmax` read back as above.
2. **Resolver check by hand, high voltage off.** The firmware only reads the resolver in Run mode, so start the inverter in Run mode with zero throttle (with no high voltage the power stage can do nothing). Set `pumpmode` to Run so the gearbox holds a gear, then turn the motor slowly by hand through the output shaft. `angle` should rise smoothly from 0 to 360 and wrap around, 8 times per motor turn, with no jumps, and `speed` should read a sensible rpm. Check `angle` rises when turning in the forward direction. If it falls, set the resolver swap in `pinswap`. Then set `pumpmode` back to Norm.
3. **Current sensors.** With a current-limited low-voltage supply and zero throttle, `il1` and `il2` should read close to 0.
4. **Find `syncofs`**, on a current-limited low-voltage supply. With `pumpmode` Off there is no oil pressure, so no clutch is applied and the motor should turn freely. Check that by hand first. Follow the openinverter FOC procedure: apply a small `manualid` (about 10 A) and adjust `syncofs` until it makes the motor hold still rather than turn. Then check that a small `manualiq` turns it at the same speed in both directions. Do not use BMW's 2.9° value. Set `manualid` and `manualiq` back to 0 afterwards.
5. **Low current first.** Run with the 10 A limit. Then raise `throtmax` a step at a time, watching the motor and inverter temperatures and the `id` / `iq` readings.
6. **Only then** tune the current loop gains, raise `fmax`, and try `lqminusld` and `fwcurmax`.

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
