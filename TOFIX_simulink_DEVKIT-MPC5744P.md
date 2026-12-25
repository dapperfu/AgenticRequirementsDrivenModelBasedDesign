# TOFIX: simulink_DEVKIT-MPC5744P

Library: `third-party/simulink_DEVKIT-MPC5744P`, Path A (`devkit_MPC5744P_tlc`), branch `dev/claude`.

AgenticMBD builds. `slbuild('AgenticMBD')` writes `AgenticMBD.elf`, `AgenticMBD.hex`,
`AgenticMBD.a2l` and `AgenticMBD_dk5744p_tlc_rtw/AgenticMBD.dbc`. `checkA2lAddresses` finds all
A2L objects at their ELF symbol addresses.

The library gaps below are closed on the submodule branch, except TD003, which stays blocked
until a DEVKIT-MPC5744P is on USB.

## Closed items

### 1. DBC leaves out received frames and the XCP frames (IRS009) (closed)

`dbcGenerator` now emits receive frames and the XCP CRO/DTO pair. The rebuilt AgenticMBD DBC
contains 0x100, 0x300, 0x301, 0x555 and 0x556. The Can1Rx data line is named `Can1RxApp`.

### 2. Every measurement is on one XCP event (SRS012) (closed)

Each measurement is bound to `rate_<ms>ms` of its rate subsystem. `XCP_MAX_EVENT` is 8. Each
rate task fires that event after its step. The rebuilt A2L declares `rate_1ms`, `rate_5ms`,
`rate_10ms`, `rate_20ms`, `rate_100ms` and `rate_1000ms`, and each MEASUREMENT uses its own
`FIXED_EVENT_LIST`. 1000 ms uses TIME_UNIT 7 (10 ms) with cycle 100.

### 3. A2L calibration limits are the data type range (SRS011, IRS012) (closed)

`xcp-a2l` reads `dk_xcp_limits` from the ELF. The rebuilt A2L has `gain` `0 10`, `compare_hz`
`1 20000` and `pwm_hz` `1 20000`.

### 4. eTimer compare output cannot go below 20 Hz (IRS012) (closed)

Below 20 Hz the driver takes a spare eTimer channel as the 32-bit low word and keeps COMPARE0
and COMPARE1 on PA7/PA8. `DK_ETM_PWM_MIN_HZ` is 1. AgenticMBD clamps `compare_hz` to 1..20000.
Host HAL tests accept 1 Hz and 19 Hz. Hardware confirmation of 1 Hz on PA7/PA8 stays with TD003.

### 5. Path B (coder) library not rebuilt (OCD007 consistency) (closed)

Path B `shared/` matches Path A. `generate_classes` and the coder library rebuild are committed.
Path B tests: 0 failed. Path A host verification: 49 passed, 0 failed.

### 7. `make check` and goil (closed)

`make check` now fetches goil into `build/tools/goil` from the Trampoline README URL and MD5.
Path A and Path B shared checks, including the Trampoline flash and RAM links, pass.

## Open items

### 6. Hardware behavior still unverified (TD003)

These patches build and pass the host tests. TD003 stays **blocked**: no DEVKIT-MPC5744P is on
USB (`lsusb` shows only the host hub, camera, fingerprint reader and Logitech receiver; no
`ttyACM`/`ttyUSB`). Nothing was flashed.

Still unverified on hardware:

- UART alternate pins PF14/PF15 (`DK_UART_ALT_PINS`, LINFlexD_1 alternate routing)
- eTimer capture duty from CPT2 on the opposite edge
- eTimer COMPARE0/COMPARE1 at 1 Hz on PA7/PA8
- Runtime jitter and response-time stamps in `dk_rt_prof_t`
- Scheduler trace pads 84/85/86/87 (`DK_TRACE_SCHEDULER`)
- XCP write rejection through `xcp_write_check`

**Fix.** Connect a DEVKIT-MPC5744P, then run TD003. Check the pin, capture and trace signals with a
scope or logic analyzer, and the XCP rejects with a calibration tool.

## Patches made on `dev/claude`

| Patch | Library change | Requirement |
| --- | --- | --- |
| P1 | UART Config `pins`: PD9/PD12 or PF14/PF15 (alternate LINFlexD_1 route) | IRS001, IRS006 |
| P2 | eTimer Capture outputs period, high time, fresh and status (duty) | SRS007, IRS011 |
| P3 | eTimer PWM takes a run-time frequency input | IRS012, SDD002 |
| P4 | Jitter and response time in the runtime profile; new block Runtime Task Profile | SRS013 |
| P5 | `DK_TRACE_SCHEDULER` FreeRTOS switch hooks drive trace pads | SSS013, SRS014 |
| P6 | XCP write range check (`xcp_write_check`, `dk_xcp_limits.c` from Parameter Min/Max) | IRS007, SRS011 |
| — | STM counter resource marked shared-read | SSS004 |
| — | DBC: Constant-fed Mux input counts as padding, so DLC < 8 frames are accepted | IRS004, IRS009 |
| — | DBC writer looped once over a column of frames | IRS009 |
| — | XCP limit table wrote invalid C float literals (`1f`) | IRS007 |
| — | DBC receive frames and XCP CRO/DTO | IRS009 |
| — | Per-rate XCP events `rate_<ms>ms` | SRS012 |
| — | A2L CHARACTERISTIC limits from `dk_xcp_limits` | SRS011, IRS012 |
| — | eTimer PWM down to 1 Hz with a spare-channel 32-bit period | IRS012 |
