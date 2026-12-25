# Blocker: RequirementsDrivenModelBasedDesign_tests (`tests/` submodule)

Run and counts: see `blocker/qemu-system-e200.md`. These failures come from the suite itself.
The firmware matches the model and design in each case.

| Symptom | Tests | Evidence |
|---|---|---|
| The `pins.csv` fallback is `CFG.reqs / "docs/design/pins.csv"`, but this repository has no `reqs/` submodule, so it resolves to `tests/reqs/...` | 40 failures and 10 collection errors when `build/pins.csv` is missing | `tests/sil/catalog.py:133`. AgenticMBD now stages the file with `stage-build.sh` |
| SIL-31 gives the healthy run 0.5 s, but the watchdog is serviced by the 1000 ms diagnostics task (SSS012) | SIL-31 (4) | lldb on a live run: `dk_rt_prof[5].steps = 3`, `wdg_service_count = 2` |
| SIL-33 requires names that `signals.toml` lines 8-11 already list as having no source in the model (`alg_fft_mag`, `alg_solver_iter/status`, `cal_trace_mode`, `rt_pit_count`, `*_overflow`, `cal_can1_tx_request`) | SIL-33 required symbols | Other tests skip these names; this one does not |
| SIL-33 looks up `dk_rt_prof[n].field` as an `llvm-nm` symbol. Members of a struct array have no symbol of their own | SIL-33 A2L vs ELF (70) | Compare each object against the base symbol plus its offset instead |
| SIL-01 looks for `hal_*(` calls. The library HAL prefix is `dk_` | SIL-01 | `build/src/AgenticMBD.c` calls the `dk_*` HAL |
| SIL-06 expects an out-of-range calibration write to be accepted and then ignored. `dk_xcp_limits` refuses it with `ERR_OUT_OF_RANGE`, which also keeps the old value | SIL-06 (4) | The test and the design disagree. Accept either behaviour, or ask for a decision in `reqs` |
| The GUI evidence directory already exists from an earlier run | `test_gui_periscope_tab_screenshots` `FileExistsError` | `mkdir` needs `exist_ok=True`, or the report needs cleaning |

## SIL-10, SIL-12, SIL-30, SIL-34 (debugged 2026-12-25 with lldb on live qemu-system-e200)

| Symptom | Tests | Evidence |
|---|---|---|
| Fixed in tests `5235f9c` and `953db5b` (local, not pushed): the harness now bridges canbus1, and SIL-12 sends 0x301 frames 100 ms apart. The receive check passes 3 of 3. The test then skips at `cal_can1_tx_request`, which has no source in the model (signals.toml lines 8-11). The TX and overflow checks need a change in the test or in the model | SIL-12 | Run alone: RX assertion passes, then skip |
| `reset_cause` reports power-on reset on a cold boot: DES F_POR, packed into the high half as 0x00010000. The test expects 0 | SIL-34 "unexpected reset" | lldb at boot: `reset_cause = 0x00010000`; after QMP `system_reset`: `0x00000001` (FES). Check that the cause did not change after boot, or check the watchdog bit. SIL-31's `!= 0` check is always true for the same reason |
| After QMP `system_reset` the firmware's XCP slave starts disconnected. The `sig` fixture does not send `CONNECT` again | SIL-30: `XcpTimeout` on `SHORT_UPLOAD` when run alone, a stale 5000 under `-n 10` | lldb: `pwm_hz[0]` set to 5000, then `system_reset`, then `pwm_hz = {1000, 2000, 3000, 4000}`. The firmware restores the defaults |
| The test waits 1 s of wall-clock time for a 100 ms virtual-time timeout (5 jobs x 20 ms). Under `-n 10` virtual time can fall behind wall time | SIL-10[1] fails only in the parallel run | Run alone: 2 passed. `dk_etimer_capture_read_duty` sets `fresh` only on ICF1. Fix: wait in virtual time (`capture --duration`) instead of `time.sleep` |
