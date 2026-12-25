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
