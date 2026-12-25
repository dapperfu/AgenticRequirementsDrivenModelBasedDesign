# SIL test failure fixes

Source: `RequirementsDrivenModelBasedDesign_tests` report (157 failed, 89 skipped, 19 passed)
against `AgenticMBD.elf`, design in `docs/design/`.

## Findings (lldb on qemu-system-e200)

- Firmware hangs in `vListInsert` after the first 100 ms job. `AgenticMBD_step4` has a 2176-byte
  frame (FFT locals `y[128]`, `x[128]`, `x_0[128]`) and the library task stack is 512 words
  (2048 bytes, `DK_RT_STACK_WORDS`). The overflow zeroes the `rate3` TCB. XCP, PWM, traces and
  heartbeats all stop after that.
- `HeartbeatCounter` uses `c = c + uint8(1)`. MATLAB integer arithmetic saturates, so the counter
  stays at 0xFF (SRS010 asks for modulo 256).

## TODO

- [x] Save this plan to `plans/`
- [x] Heartbeat counter wraps modulo 256 in `buildAgenticMbd.m` (SRS010)
- [x] Cap model stack use with `MaxStackSize` in `buildAgenticMbd.m` (SRS001, SSS008)
- [x] Rebuild the model and commit the generated artifacts
- [x] Re-run the SIL suite against the new ELF
- [x] Write `BLOCKERS.md` for third-party tool changes the tests still need

## Signal names (follow-up prompt: "Fix signal names")

`tests/data/signals.toml` named 56 objects the A2L does not have. Existing objects are mapped by
name or array element. Observables the design needs and the model lacked are added under the
design's names. `cal_trace_mode` stays a build constant (SSS013), and `rt_pit_count` and the
overflow counters have no library source, so those stay unmapped.

- [x] Add SIL observables and stimulus calibrations to `agenticMbdData.m`
- [x] Wire them in `buildAgenticMbd.m` and `amFastModel.m`
- [x] Rebuild the model and commit the generated artifacts
- [x] Map `signals.toml` and add element addressing in the test harness
- [ ] Re-run the suite
