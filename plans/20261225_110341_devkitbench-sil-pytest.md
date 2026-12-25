# Run DevkitBench SIL pytest and triage failures

## Decisions already taken

- Suite: [`tests/`](tests/) submodule (there is no `pytest/` folder).
- Artifacts: stage project-root [`build/`](build/) from [`models/DevkitBench/`](models/DevkitBench/) (`DevkitBench.elf`, `.a2l`, `.dbc`, generated `_rtw` sources, `pins.csv`). `**/build/` is gitignored.
- Point the suite with env vars: `SIL_BUILD`, `SIL_ELF`, `SIL_A2L`, `SIL_DBC`, `SIL_PINS`, `SIL_REQS` (parent [`reqs/`](reqs/)).
- Do not edit `tests/` source. The only allowed write into the submodule is copying derived `test_cases.csv` and `traceability.csv` into `tests/docs/design/` so catalog and requirement tests can load.
- Add missing design-required XCP objects to DevkitBench when a test needs them and the library can support the signal.
- Run everything: SIL, pins, XCP, catalog, requirements, GUI, and 60 s benchmarks, then the HTML report.
- Firmware/model failures: fix DevkitBench, rebuild with MATLAB MCP `slbuild`, restage `build/`, re-run.
- SIL-tool or Path A library failures: write [`build/BLOCKERS.md`](build/BLOCKERS.md) for those projects. Do not patch [`third-party/simulink_DEVKIT-MPC5744P`](third-party/simulink_DEVKIT-MPC5744P).
- Known library gaps already listed in [`models/DevkitBench/LIMITATIONS.md`](models/DevkitBench/LIMITATIONS.md) go into BLOCKERS.md when a test actually hits them.

## Current layout vs suite expectations

```mermaid
flowchart LR
  modelArts["models/DevkitBench elf a2l dbc rtw"]
  stage["project-root build/"]
  suite["tests/ pytest"]
  qemu["qemu-system-e200 plus qemu-eabivle-sil"]
  modelArts --> stage
  stage --> suite
  suite --> qemu
```

The suite defaults assume `tests/build/`, `tests/docs/design/test_cases.csv`, and `tests/reqs/`. Those paths are empty today. [`tests/tests/sil/config.py`](tests/tests/sil/config.py) can override build and reqs with `SIL_*`. Catalog CSVs cannot be overridden, so they must be copied into `tests/docs/design/`.

[`tests/tests/data/signals.toml`](tests/tests/data/signals.toml) is still mapped to AgenticMBD. Missing A2L names skip (`A2L has no …`). Design names already in [`models/DevkitBench/DevkitBench.a2l`](models/DevkitBench/DevkitBench.a2l) include `heartbeat`, `pot_raw`, `adc_ext`, `gpio_in`, `pwm`, `pwm_hz`, `algorithm_out`, `dk_rt_prof[*].steps`. Suite-only names such as `pot_norm`, `cal_pot_override`, `rgb_out`, `wdg_service_count` will skip unless they are also design-required objects we add to the model.

Host tools already present: `/opt/e200-toolchain/bin/qemu-system-e200`, `/opt/e200_toolchain/bin/qemu-eabivle-sil`, `llvm-nm`, `/opt/xcp-tools/bin/xcp-client`, `/projects/lldb-gui-rs/target/release/periscope`. `tests/.venv` is missing, so `uv sync` is required. vcan0–9 must exist or CAN tests skip/fail.

## Staging

Create `build/` and copy:

- `DevkitBench.elf`, `DevkitBench.a2l`, `DevkitBench.dbc` (and `.map` if a rebuild emits one)
- generated `.c`/`.h` from `DevkitBench_dk5744p_tlc_rtw/` (SIL-01 walks `build/**/*.c`)
- [`reqs/docs/design/pins.csv`](reqs/docs/design/pins.csv) as `build/pins.csv`

Derive CSVs from pytest `@pytest.mark.sil("SIL-NN")` markers, test titles, and requirement UIDs/tags in `reqs/**/*.sdoc`. Copy only those two CSVs into `tests/docs/design/`.

Install the suite with `uv sync` in `tests/`. Confirm SocketCAN vcan interfaces before the run.

## Run

From `tests/`, with `SIL_BUILD` pointing at project-root `build/` and `SIL_REQS` at parent `reqs/`:

1. Full pytest including `-m gui` and `-m benchmark` (user asked for everything).
2. Requirement pass: `tests/test_requirements.py` and `tests/test_catalog.py`.
3. `tools/report.py` so `build/report/index.html` exists.

Capture the full pytest log for classification. Do not treat skips for missing suite-only A2L names as DevkitBench bugs unless the missing object is named in the design or IRS011/IRS012.

## Triage rules

Classify each failure or error skip:

- **DevkitBench**: wrong rate, missing heartbeat/XCP IDs, clamp/RGB/GPIO logic, DBC DLC, A2L vs ELF, generated application code, missing design XCP object the model can publish. Fix in [`models/DevkitBench/`](models/DevkitBench/) (`buildDevkitBench.m`, `devkitBenchInit.m`, `writeDevkitBenchDbc.m`, model). Rebuild via MATLAB MCP, restage, re-run the failing tests, then the full suite.
- **Path A library**: UART on PD9/PD12 vs IRS001 PF14/PF15, capture duty always 0, compile-time `etimer_pwm` frequencies, `XCP_WRITE_ALLOWED` always true, scheduler trace compiled out, XCP task priority, DBC generator vs DLC 1. Record in `build/BLOCKERS.md` with test id, evidence, and the library limitation.
- **SIL tools**: qemu-sil hold/session limits, missing jumper wiring, GUI attach, xcp-client headless gaps, QEMU boot/CAN/XCP transport failures. Record in `build/BLOCKERS.md` with command, log excerpt, and the requested tool change. Reuse known items from [`tests/docs/sil-tool-change-requests.md`](tests/docs/sil-tool-change-requests.md) only when this run reproduces them.
- **Frozen suite mismatch**: `signals.toml` AgenticMBD names, hardcoded `tests/docs/design` paths. Do not edit suite source. List these in the analysis; put them in BLOCKERS.md only if they are actually tool/library issues.

Debugging of firmware uses a debugger (LLDB/periscope or QEMU gdb stub), not print statements.

## Git

Follow repo commit rules: save this plan under `plans/` as its own commit before any other change. Each later file edit is its own commit, then push if `origin` exists. Do not commit gitignored `build/` artifacts (`.elf`, report, `BLOCKERS.md`). The CSV copies live in the `tests/` submodule working tree; do not change any other `tests/` file.

## Out of scope

- Editing Path A library sources or SIL tool sources.
- Editing `tests/` except the two derived CSVs.
- Editing [`reqs/`](reqs/) requirement documents.
- Board flash and physical wiring (TD003).

## TODOs

- [x] Stage project-root build/ from DevkitBench artifacts, _rtw sources, and pins.csv; set SIL_* env; uv sync the tests suite; confirm vcan and SIL tools
- [ ] Derive test_cases.csv and traceability.csv and copy only those two files into tests/docs/design/
- [ ] Run the full tests/ pytest suite including GUI and benchmarks, then requirement verdicts and the HTML report
- [ ] Classify each failure as DevkitBench, Path A library, SIL tool, or frozen-suite mismatch
- [ ] Fix DevkitBench failures, add missing design XCP objects when the library can support them, MATLAB-rebuild, restage, and re-run
- [ ] Write build/BLOCKERS.md for SIL-tool and Path A library failures with test ids, evidence, and requested changes
