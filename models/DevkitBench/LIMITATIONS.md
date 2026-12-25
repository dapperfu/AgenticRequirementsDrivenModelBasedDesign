# DevkitBench library gaps

The Path A library `third-party/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc` stays read-only. Each gap below is closed in the application or recorded as open. Pins in `reqs/docs/design/pins.csv` remain provisional until IRS002.

## UART pins (IRS001, IRS006)

The library UART Config and UART Transmit/Receive blocks use LINFlexD_1 on the OpenSDA pads PD9 TX and PD12 RX. IRS001 names PF14/PF15 on J3-14/J3-16. DevkitBench uses the library OpenSDA UART at 115200 8N1.

## Capture duty (IRS011)

`etimer_capture` reports period ticks and a fresh flag. It does not report duty. `capture_hz` is `timerClockHz / period` when the period is nonzero. `capture_permille` stays 0.

## Compare frequency (IRS012, SDD002)

`etimer_pwm` frequency is a compile-time discrete list. COMPARE0 and COMPARE1 run at 100 Hz and 200 Hz. The XCP object `compare_hz` is stored and range-clamped. It does not retune the timer at runtime.

## RGB intensity (SSS009)

`rgb_led` is a boolean on/off input. Intensity uses software PWM in the 10 ms control rate: a 16-step counter maps 0–255 onto that boolean. Timing overhead of that software PWM is not measured in this Build.

## XCP write range (IRS007, IRS012)

Library `XCP_WRITE_ALLOWED` is always true. Out-of-range, nonfinite, or partial writes are not rejected on the bus. The model snapshots IRS012 objects at each rate release and restores the last valid snapshot when a value is out of range.

## Trace modes (SSS013, SDD003)

FreeRTOS `configUSE_TRACE_FACILITY` is 0, so scheduler-mode task-switch hooks are compiled out. Application-mode GPIO toggles on PF4–PF7 use `digital_output`. Disabled mode is not a compile-time switch in this model.

## XCP task priority (SDD004)

The library XCP service runs in the background task below the rate tasks. Design priority 7 above the ADC rate is not available from the library runtime.

## Timing measurements (IRS011)

`dk_rt_prof` in the library runtime records step time, max time, overruns, and stack high-water for each rate. The model publishes IRS011 `task_*` objects from STM samples taken at each rate and from those counters when the generated code can read them. Jitter and CPU percent are computed in the 1000 ms rate.

## Watchdog timeout (SRS017, SSS012)

The watchdog timeout stays at the library default 100 ms until SRS017 is confirmed. The 1000 ms rate publishes health. The watchdog block is kicked at 10 ms while the supervised-rate flags stay fresh.

## Pin map (IRS001, IRS002)

`reqs/docs/design/pins.csv` is provisional. Board flash, logic analyzer, and wiring tests are out of scope for this Build.

## DBC generation (SRS004, IRS004, IRS009)

Path A `FlexCAN Transmit` takes an 8-byte `uint8` vector. IRS004 requires heartbeat DLC 1. Library `dbcGenerator` counts that 8-byte input against DLC and stops `slbuild`. `DkGenerateDbc` stays off. The application writes `DevkitBench.dbc` with heartbeat `0x100` DLC 1, FlexCAN1 `0x200`/`0x201`, and XCP CRO `0x555` / DTO `0x556`.
