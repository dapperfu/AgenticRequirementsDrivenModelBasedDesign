# Blocker: qemu-system-e200 (`devkit-mpc5744p` machine, SIL bridge)

Run: 2026-12-25, `./stage-build.sh`, then the suite in `tests/` with `SIL_BUILD=build`, `-n 10 -m "not benchmark"`.
Result: 44 passed, 75 failed, 50 skipped. Details of earlier findings: `BLOCKERS.md` section 1.

| Symptom | Tests | Status |
|---|---|---|
| FlexPWM_0 not modelled, PWM pads stay low | `test_pin_function[PWM0..3]`, SIL-05 (4), SIL-09 (9) | Confirmed (BLOCKERS 1.1) |
| eTimer_2 compare does not drive PA7/PA8 | `test_pin_function[COMPARE0/1]`, SIL-11 | Observed (BLOCKERS 1.2) |
| FlexCAN TXD pads carry no bits | `test_pin_function[CAN0_TX/CAN1_TX]` | Observed (BLOCKERS 1.3) |
| Analog `hold` does not reach the ADC: `adc_ext[n]` reads 0 for every code | SIL-08 (12), `test_pin_function[ADC_EXT0/1, CAP0]` | Observed |
| Lockstep leaves the machine paused; later XCP commands time out | `test_pin_function[UART_RX]`, SIL-07, SIL-29, SIL-13 capture error | Confirmed (BLOCKERS 1.4) |
| Capture without lockstep is not bit-exact: release counts off by one (peripheral 501 vs 500), RGB mode 0 cases fail on a different subset each run | SIL-03, SIL-28 (4), SIL-23, SIL-24 | Observed |
| No trace pad edges | SIL-20 | Observed, depends on PWM/GPIO pad output |
| lldb reads no STM values through the gdb stub during the test | SIL-32 | Observed. A manual `gdb-remote` attach reads RAM fine |
