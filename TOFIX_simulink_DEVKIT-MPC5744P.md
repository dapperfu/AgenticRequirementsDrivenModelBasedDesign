# TOFIX: simulink_DEVKIT-MPC5744P

Library: `third-party/simulink_DEVKIT-MPC5744P`, Path A (`devkit_MPC5744P_tlc`), branch `dev/claude`.

AgenticMBD builds. `slbuild('AgenticMBD')` writes `AgenticMBD.elf`, `AgenticMBD.hex`,
`AgenticMBD.a2l` and `AgenticMBD_dk5744p_tlc_rtw/AgenticMBD.dbc`. `checkA2lAddresses` finds all
102 A2L objects at their ELF symbol addresses.

Several library gaps were patched on the submodule branch (listed at the end). The items below are
still open. Each one leaves a requirement only partly met. None of them stops the build.

## Open items

### 1. DBC leaves out received frames and the XCP frames (IRS009)

**Problem.** `tools/dbcGenerator/dbcGenerator.m` only looks at FlexCAN Transmit blocks. The DBC
has 0x100 Heartbeat and 0x300 Can1App. It does not have:

- 0x301, the FlexCAN1 application RX frame (FlexCAN Receive block `Rate20ms_Periph/Can1Rx`)
- 0x555 XCP CRO and 0x556 XCP DTO (XCP Server on CAN block `Rate1ms_Xcp/XcpCan`)

IRS009 asks for a DBC that describes every CAN frame the image uses.

**Fix.**
- Add `receiveBlocks(model)` next to `transmitBlocks`. Emit a `BO_` for each receive ID, with
  `Vector__XXX` as transmitter and the board node as receiver. Name signals from the output line,
  the same way the transmit side uses its input line.
- Read the `cro_id`/`dto_id` parameters of each XCP Server on CAN block. Emit two 8-byte frames,
  `XCP_CRO` and `XCP_DTO`, each with one opaque 64-bit signal, and a `CM_` saying the content is
  the XCP protocol.
- Extend `checkIds` so a received ID that is also transmitted is an error.

### 2. Every measurement is on one XCP event (SRS012)

**Problem.** The A2L declares one event (`/begin EVENT "xcp" ... 0`). All 92 measurements use
`EVENT 0`. The XCP block raises that event at 1 ms. SRS012 asks for event-synchronous DAQ at each
measurement's own rate (1, 10, 100 and 1000 ms).

**Fix.**
- In `runtime/codegen` (the code that binds MEAS records to events), give each distinct sample time
  of the measured signals its own event channel. Name it `rate_<ms>ms` and give it a period
  (`EVENT ... DAQ 0xFF <timeCycle> <timeUnit> 0`).
- Have the rate task call `xcp_event(channel)` at the end of its step. The FreeRTOS rate task
  wrapper in `dk_rt_freertos.c` is the natural place, so model blocks do not need to change.
- Write `DAQ_EVENT FIXED_EVENT_LIST EVENT <n>` per measurement from its compiled sample time.

### 3. A2L calibration limits are the data type range (SRS011, IRS012)

**Problem.** `CHARACTERISTIC` lower and upper limits are the full data type range, for example
`0 4294967295` for `pwm_hz`. The `Simulink.Parameter` Min and Max (1 and 20000) are not used.
The target still rejects out-of-range writes through the `dk_xcp_limits` table (patch P6). A
calibration tool, though, shows and allows the wrong range.

**Fix.** In the A2L writer, use `Min`/`Max` of the parameter object when they are set. Use the
same rule as `dkXcpLimitsEmit.m` so the A2L and the target table cannot differ.

### 4. eTimer compare output cannot go below 20 Hz (IRS012)

**Problem.** `DK_ETM_PWM_MIN_HZ` is 20 (160 MHz / 128 / 65535). IRS012 sets `compare_hz` to
1..20000 Hz. The library rejects a write below 20 Hz with `DK_E_PARAM` and keeps the old frequency.

**Fix (choose one).**
- Chain two eTimer channels (CASC count mode) to get a 32-bit period, giving below 1 Hz.
- Or use the eTimer secondary prescaler, or a slower IPBus clock, for low frequencies.
- If neither is acceptable, change IRS012 to state 20..20000 Hz.

### 5. Path B (coder) library not rebuilt (OCD007 consistency)

**Problem.** New block DK-0032 *Runtime Task Profile*, plus the new ports on eTimer Capture (duty
outputs) and eTimer PWM (frequency input), are generated into `devkit_MPC5744P_coder/+devkit_MPC5744P_coder`.
The Path B `.slx` library was not rebuilt or tested. Path A, the path this project uses, is
rebuilt and tested.

**Fix.** Run the Path B library build and its tests: `generate_classes`, then the coder library
build script. Commit the result.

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

### 7. `make check` and goil (closed)

`make check` now fetches goil into `build/tools/goil` from the Trampoline README URL and MD5.
Path A and Path B shared checks, including the Trampoline flash and RAM links, pass.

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
