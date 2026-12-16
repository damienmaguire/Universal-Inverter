# Suggested parameters for the BMW 330e motor

These are starting points for bench tuning. They have not been run on this motor.

The motor figures come from a colleague's decode of the BMW EME3 motor-electronics calibration. The board figures (current-sensor gains, dead time, voltage gain, throttle pots, PWM, oil pump and so on) are copied from `misc/bmw-330e-foc-bench-params.json` on branch `BMW_PHEV-330e-motor-params`. Load the file with the OpenInverter web interface or CAN tool, then read the values back.

Before the first run, drop `throtmax` and `throtmin`. See [Bench bring-up](#bench-bring-up).

## Values set from the EME3 calibration

| Parameter | Value | Where it came from |
|---|---|---|
| `polepairs` | 8 | EME3 calibration. |
| `respolepairs` | 8 | EME3 calibration. The electrical angle should wrap 8 times per motor turn. Confirm that on the bench before trusting `angle`. |
| `fluxlinkage` | 45 mWb | EME3 calibration. Amplitude-invariant peak, the same convention as `id` and `iq` in this firmware. An earlier bench file used 45.7 mWb from an older inference. This file uses 45. |
| `lqminusld` | 0.03 mH | Lq 0.353 mH minus Ld 0.311 mH is about 0.042 mH. The parameter steps in 1/32 mH, and 0.03 is the step it keeps (0.03125 mH). |
| `fwcurmax` | -140 A | EME3 field-weakening current, no more negative than about -140 A. |
| `throtcur` | 4.5 A/% | Phase-current cap of 450 A peak. At 100% throttle the current command is 4.5 × 100 = 450 A. That current is the magnitude `sqrt(id² + iq²)`. |
| `throtmax` / `throtmin` | 100% / -100% | With `throtcur` at 4.5 this is the 450 A cap in both directions. Lower both before the first run. |
| `iqkp` / `idkp` | 31 / 23 | Colleague's arithmetic for a 350 V battery, in this firmware's gain units. See below. |
| `curki` | 2000 | Same arithmetic, same 350 V. One integral gain is shared by both current controllers. |
| `snsm` | 25 (BMW-330e) | Owner's measured stator NTC: R25 2398 Ω, Beta 3868 K. The table is already in this firmware. The bench file on the other branch still has 24 (the Tesla table). |

`syncofs` is 0. It has to be measured on the bench. The bench file on `BMW_PHEV-330e-motor-params` also has 0, so no measured offset was copied.

For the first runs, `lqminusld` = 0 is a good alternative. The EME3 runs Id = 0 below about 175 Nm. With 0.03 mH the firmware's MTPA routine starts asking for a negative `id` well below that torque (on the order of -70 A by 175 Nm). 0 turns that off. Field weakening can still pull `id` negative, down to `fwcurmax`.

## Torque, current and speed

With 8 pole pairs and 45 mWb, and with `id` at 0:

T ≈ 1.5 × 8 × 0.045 × iq ≈ 0.54 Nm per amp of `iq`

249 Nm is about 460 A, so the cap is set at 450 A, about 243 Nm when `id` is 0. The regen torque in the calibration is about -246 Nm, which is the same 450 A cap.

The firmware already publishes this estimate as the spot value `tqest` (ID 2073, Nm). It uses the same sum as the README, including the reluctance term from `lqminusld`. It is an estimate from `id` and `iq`, not a torque sensor, and it does not limit anything. Map it to the 8HP controller if you want the gearbox to see shaft torque.

There is no torque-limit parameter and no power-limit parameter. `manualiq` and `manualid` also stop at ±400 A in this firmware, so Manual Run cannot reach the 450 A cap.

OEM torque against speed, at a DC voltage of at least 300 V. Up to about 2500–3000 rpm the torque is flat. Above that it follows 80 kW:

T = min(249, 80000 / (rpm × 2 × π / 60))

| rpm | Nm |
|---|---|
| 2500 | 249 |
| 3000 | 249 |
| 3500 | 218 |
| 4000 | 191 |
| 5000 | 153 |
| 6000 | 127 |
| 8000 | 96 |
| 10000 | 76 |
| 12000 | 64 |

At 250 V the calibration is lower: 236, 202, 173, 134, 109, 79, 62 and 51 Nm at 3000, 3500, 4000, 5000, 6000, 8000, 10000 and 12000 rpm.

Whether that 80 kW is shaft power or electrical power is uncertain. The table above 300 V matches 80 kW of shaft power within about 1 Nm. `idcmax` and `idcmin` are left at ±5000 A, as in the bench file. A single DC current cannot follow this table at every battery voltage. At 350 V, 80 kW electrical is about 230 A DC. That is a rough later cap, and it would need to be higher at a lower battery voltage if the torque table is to be reached.

`fmax` is left at 400 Hz from the bench file. With 8 pole pairs that is 3000 rpm. The OEM maximum speed is 15000 rpm, which is 2000 Hz electrical. This parameter only goes up to 1000 Hz, which is 7500 rpm, so 15000 rpm cannot be entered. 400 Hz is kept because it is the lower bench limit.

`ocurlim` is left at -600 A from the bench file. That is the hardware over-current trip. The sign follows the negative current-sensor gain. The 450 A operating cap is `throtcur` × `throtmax`, not this trip.

Regen blend (`brakeregen`, `offthrotregen`, `cruiseregen`, `regentravel`) is still 0, copied from the bench file. `throtmin` allows -450 A once a negative throttle command exists. Those regen settings are what turn regen on.

## Current-loop gains

This fork has a separate proportional gain for each axis, `iqkp` and `idkp`, and one shared `curki`. The firmware hands them to the controllers as whole numbers.

One amp of current error adds that many counts to the voltage demand. `curki` is how many extra counts build up per amp over one second. A count is Udc/65536 volts of phase-to-neutral peak: 32768 counts is half the battery voltage, which is full sine-PWM. At 350 V that is about 5.3 mV per count, so:

* `iqkp` 31 is about 0.17 V per amp
* `idkp` 23 is about 0.12 V per amp
* `curki` 2000 is about 11 V per amp per second

All three scale as 1/Udc. At another battery voltage, multiply them by 350/Udc.

The usual openinverter sum is gain = (inductance or resistance) × bandwidth × 65536 / Udc. Checked against Lq 0.353 mH and Ld 0.311 mH, 31 is a bandwidth of about 75 Hz and 23 is about 63 Hz. They are not one shared bandwidth. Treat the pair as a starting point from the colleague's arithmetic.

`curki` / `iqkp` is about 65 per second. Stator resistance is 14.4 mΩ per phase (reference temperature unknown; there is no resistance parameter to store it in). Resistance/Lq is about 41 per second, so a pole-cancelling integral would be nearer 1300 on the q axis and 1100 on the d axis. One `curki` cannot match both. 2000 is a bit stronger than that and is still a fair start.

If the OEM volts were phase peak rather than line-line RMS, the colleague's other pair is `iqkp` 37 and `idkp` 28. That is about 1.2 times higher, which is the gap between those two voltage units. `curki` would move by the same factor, to about 2400. This firmware wants phase-to-neutral peak. Start with 31 and 23. If the current loop is stable but sluggish once the motor is turning, try 37 and 28.

## Temperature

`snsm` 25 is the owner's measured motor NTC (R25 2398 Ω, Beta 3868 K), measured at 6–50 °C. Values outside that range are extrapolated. The ADC front end is the Tesla one (1 kΩ / 47 kΩ), which barely moves above about 60 °C. See the README.

`tmpmmax` is left at 300 °C, so motor-temperature derating stays off. The EME3 derate looks as if it ramps current to 0 somewhere around 160–200 °C, and that is unconfirmed. This firmware's derate is 10% per °C, reaching 0 at `tmpmmax`, and the 330e sensor table only runs to 150 °C, so that OEM ramp cannot be entered as a checked value. Leave derating off until `tmpm` has been checked against a thermometer.

## What else was kept from the bench file

`encmode` is 6 (HF resolver), the Tesla board's resolver input. It came from the bench file, not from the EME3 calibration. Check the resolver signals before trusting it. `pwmfrq` is 1 (8.8 kHz). `cogkp` is 0. Oil pump settings are the bench ones: `oilpump` 2 (BMW), `pumpmode` 1 (Norm).

## Bench bring-up

On the bench, with the motor and gearbox secured.

1. Load the file. Set `throtmax` to 10 and `throtmin` to -10 before applying any throttle. With `throtcur` at 4.5 that is ±45 A. The bench file used ±10 A (`throtcur` 1 and the same ±10%). Either limit is a sane first step. `ocurlim` at -600 A remains the hardware trip.
2. High voltage off, inverter in Run, `pumpmode` Run so the gearbox holds a gear. Turn the motor by hand through the output shaft. `angle` should rise smoothly and wrap 8 times per motor turn. Then set `pumpmode` back to Norm.
3. Measure `syncofs` on a current-limited supply, with the motor free to turn (`pumpmode` Off). A small `manualid` (about 10 A) should hold the rotor still once the offset is right. A small `manualiq` should then turn it both ways at the same speed. Put `manualid` and `manualiq` back to 0. The file's 0 is not an offset.
4. Run at the low current limit and watch `id`, `iq`, `tqest` and the temperatures. Then raise `throtmax` / `throtmin` in steps toward ±100% (450 A).
5. If the battery is not near 350 V, scale `iqkp`, `idkp` and `curki` by 350/Udc before raising the current. Try `lqminusld` 0 for the first runs if you want Id held at 0.
