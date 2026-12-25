# BLOCKERS: third-party changes needed for the SIL suite to pass

Suite: `/projects/RequirementsDrivenModelBasedDesign_tests` (design in `docs/design/`).
Image: `AgenticMBD.elf` at commit `a9a5790`, run on `qemu-system-e200 -M devkit-mpc5744p`.

Two AgenticMBD defects caused most of the original 157 failures, and both are fixed here:
the 100 ms task overflowed its stack and hung FreeRTOS, and the heartbeat saturated at 0xFF.
The items below are in tools this project does not own. Each one lists the evidence and what it
blocks. **Confirmed** means I traced it to source or registers. **Observed** means I saw the test
symptom but did not find the root cause.

## 1. qemu-system-e200 (`devkit-mpc5744p` machine)

### 1.1 FlexPWM_0 is not modelled (Confirmed)
- Evidence: lldb `memory read 0xFFE24188` (FlexPWM_0 MCTRL) fails with "memory read failed" on
  the running machine. The pad is muxed correctly: `pin get pad:PD10` reports
  `function: A0(FlexPWM_0)`. Its level stays `low`.
- Blocks: `test_pins[PWM0..3]`, SIL-05, SIL-06 waveform checks, SIL-09 capture loopback (it has
  no PWM edges to capture), SIL-34 PWM capture.
- Change: map FlexPWM_0 submodules 0-3 and drive the A outputs on the SIL pad bridge from
  INIT/VAL registers and MCTRL RUN.

### 1.2 eTimer_2 compare outputs do not drive pads (Observed)
- Evidence: `pad:PA7` reports `ETC3(eTimer_2)` but stays `low`. `test_pins[COMPARE0/1]` and
  SIL-11 see 0 rising edges.
- Change: drive ETCn pads from the eTimer output (OFLAG) in compare/toggle mode.

### 1.3 FlexCAN TX/RX pads carry no bit stream (Observed)
- Evidence: frames reach `vcan` through `can-host-socketcan`, but `pad:PB0`
  (`TXD(CAN0)`) stays `high`. `test_pins[CAN0_TX/CAN1_TX]` report "silent (no heartbeat bits)".
- Change: mirror each transmitted frame onto the TXD pad as NRZ bits at the configured bit rate,
  or have the bridge report bus activity on that pad.

### 1.4 A lockstep session leaves the machine paused (Confirmed)
- Evidence: after `qemu-eabivle-sil capture --lockstep` or `generate ... --lockstep` returns,
  QMP `query-status` reports `paused`. QMP `cont` does not resume it, and a later non-lockstep
  `capture` hangs because virtual time no longer advances. `info` still reports `mode free`.
- Effect: firmware stops answering XCP and sending heartbeats after the first lockstep call. This
  was the cause of the 32 mid-session XCP timeouts (`SHORT_UPLOAD`/`SET_MTA`) in SIL-28 and the
  other XCP-after-capture cases.
- Worked around for captures: the harness captures without `--lockstep` (tests commit
  `97530e0`), which costs bit-exact repeatability. Not worked around for stimuli: `generate`
  without `--lockstep` fails with `late` (tool change request 5), so stimulus-then-read cases
  still stall.
- Change: release lockstep and resume the vCPU when the lockstep session ends.

### 1.5 SIL bridge limits already filed
Items 1-8 of `RequirementsDrivenModelBasedDesign_tests/docs/sil-tool-change-requests.md`
(hold levels, several sessions, timed drives, board wiring) still apply. They are not repeated here.

## 2. simulink_DEVKIT-MPC5744P library

### 2.1 XCP on CAN sends short frames (Confirmed)
- `shared/xcp/c/dk_xcp.c` `dk_xcp_can_tx` zero-fills an 8-byte buffer but passes `dlc` (the
  packet length) to `dk_can_tx`.
- Blocks: SIL-14 `responses not padded to 8`. pyxcp with `max_dlc_required` also depends on it.
- Change: send `8` as the DLC when MAX_DLC_REQUIRED is set (the A2L `CAN_PARAM` should say so).

### 2.2 No XCP memory access protection by default (Confirmed)
- `shared/xcp/c/xcp-c/xcp_config.h` defines `XCP_READ_ALLOWED` and `XCP_WRITE_ALLOWED` as `1`.
- Blocks: SIL-16 `measurements reject writes` and SIL-17 `invalid address rejected` (both
  "DID NOT RAISE"). SIL-16/17 ask for arbitrary memory access to be refused.
- Change: generate an address-range table from the A2L objects (writes only to CHARACTERISTICs,
  reads only to MEASUREMENT/CHARACTERISTIC ranges) and use it in both macros. `dk_xcp_limits.c`
  already shows the pattern for value ranges.

### 2.3 Command handling seen by SIL-14/17 (Observed, partly explained)
The timeouts listed here were the paused machine of 1.4, not the XCP stack. The
`ERR_CMD_UNKNOWN` and `ERR_OUT_OF_RANGE` answers below have not been re-checked since then.
- `GET_STATUS` (0xFD) was answered with `ERR_CMD_UNKNOWN` in
  `test_sil14_connect_status_disconnect[xcp_tools]`, and `SHORT_UPLOAD` (0xF4) timed out in
  SIL-17, although `xcp_core.c` handles both. A `DOWNLOAD` boundary write got `ERR_OUT_OF_RANGE`
  where the test expected success. This needs a debugger session on the server state (session
  flag after the malformed-frame step) before deciding who has to change.

### 2.4 Task stack size is a fixed constant
- `shared/runtime/freertos/dk_rt_freertos.c`: `#define DK_RT_STACK_WORDS 512U` for every rate
  task, with no model parameter. The 100 ms step needed 2176 bytes and corrupted the next TCB.
  AgenticMBD works around this with `MaxStackSize = 1024` (commit `a366fdc`).
- Change: a per-rate stack size target option (or `#ifndef` so `CustomDefine` can set it), and a
  build-time check of generated frame sizes against it.

## 3. XCP masters (xcp-tools-rs `xcp_tools`, `xcp-client`, pyxcp)

### 3.1 No CONNECT repetition
- None of the three masters repeats CONNECT. The fixtures connected 57 ms after QEMU start, and
  the firmware's server answers from about 178 ms on. That failed 118 tests.
- Worked around in the test harness (`tests/sil/xcp_backends.py` `boot_retry`, tests commit
  `118e49d`). A built-in `connect(retries, interval)` in the masters would remove the workaround.
