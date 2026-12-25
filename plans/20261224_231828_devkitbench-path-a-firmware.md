# DEVKIT Path A firmware and four build artifacts

## Decisions already taken

- Follow [reqs/docs/design/index.html](reqs/docs/design/index.html) Rev 0.2 and the StrictDoc set under [reqs/](reqs/).
- Hardware and board blocks come only from Path A [`devkit_MPC5744P_tlc`](third-party/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc). Path B, BareMetal, and Trampoline stay unused.
- System target `devkit_MPC5744P_tlc.tlc`, runtime FreeRTOS, flash map. GRT is accepted (SRS002).
- Keep [third-party/simulink_DEVKIT-MPC5744P](third-party/simulink_DEVKIT-MPC5744P) read-only. Close library gaps in the application and record each gap.
- Pass artifacts: `DevkitBench.elf`, `DevkitBench.hex`, `DevkitBench.a2l`, `DevkitBench.dbc` with the same model base name (SRS004, OCD006).
- Track the generated `DevkitBench_dk5744p_tlc_rtw/` source tree. Commit non-compiled files. Ignore compiled outputs.
- Do not flash the board or run wiring tests in this Build. Pin review (IRS002) stays open.
- All MATLAB and Simulink work goes through the MATLAB MCP servers. One MATLAB session per worker if work is split.
- Do not edit [reqs/](reqs/) in this Build. Requirement IDs still go on every commit `Requirements:` line.

## Defaults used after the cancelled questionnaire

- Layout: [models/DevkitBench/](models/DevkitBench/) with generator `buildDevkitBench.m`, init `devkitBenchInit.m`, model `DevkitBench.slx`.
- Watchdog timeout: library default 100 ms, recorded as provisional (SRS017).
- Include the optional 10 ms Kalman estimator (SSS008).
- FlexCAN1 frames: TX `0x200` DLC 8, RX `0x201`, 500 kbit/s, 11-bit.
- UART: library default 115200 8N1.
- Trace: application-mode GPIO toggles on PF4–PF7 through `digital_output`. Scheduler mode stays unimplemented (library `configUSE_TRACE_FACILITY` is 0).
- COMPARE0/COMPARE1: `etimer_pwm` at 100 Hz and 200 Hz. `compare_hz` remains an XCP object and does not retune the timer at runtime.
- XCP range: model clamps or restores the last valid IRS012 snapshot at the next rate release. The library write itself is not rejected on the bus.
- Record toolchain versions in `baseline/toolchain-versions.txt` before model generation (SSS011).
- Commit generator scripts, `.slx`, `_rtw` source, `.a2l`, and `.dbc`. Do not commit `.elf`, `.hex`, objects, or `build/`.

## Architecture

```mermaid
flowchart LR
  gen[buildDevkitBench.m]
  mdl[DevkitBench.slx]
  lib[devkit_MPC5744P_tlc]
  slbuild[slbuild via MATLAB MCP]
  rtw[DevkitBench_dk5744p_tlc_rtw]
  arts[elf hex a2l dbc]
  gen --> mdl
  lib --> mdl
  mdl --> slbuild
  slbuild --> rtw
  rtw --> arts
```

Model configuration:

- Fixed-step discrete, base step 1 ms, multitasking on, automatic rate transitions on.
- Rates: 1 ms ADC/POT, 5 ms fast model, 10 ms control/RGB/GPIO/PWM/Kalman, 20 ms capture/compare/CAN1/UART, 100 ms heartbeat and slow model, 1000 ms diagnostics and watchdog health.
- `xcp_can` on FlexCAN_0, 500 kbit/s, CRO `0x555`, DTO `0x556`.
- Heartbeat `can_transmit` on FlexCAN_0 ID `0x100` DLC 1.
- Enable `DkGenerateDbc`. After the library writes the DBC from CAN Transmit blocks, append XCP CRO `0x555` and CRM/DTO `0x556` so IRS009 is present. The library generator does not emit XCP IDs.

Block allocation follows [reqs/sdd/SDD001.sdoc](reqs/sdd/SDD001.sdoc): `digital_input`, `digital_output`, `adc_read` (ADC0 ch 1 on PB8, ADC0 ch 14 on PB12), `potentiometer`, `flexpwm_output` on PD10/PC7/PG3/PG6, `etimer_capture` on eTimer0 ch 0/1, `etimer_pwm` on PA7/PA8, `uart_transmit`/`uart_receive`, `can_transmit`/`can_receive` on FlexCAN1, `rgb_led`, `user_switch`, `xcp_can`, `watchdog`, `reset_cause`, `stm_counter`, `pit_counter`, plus the needed config blocks (`clock_config`, `flexcan_config`, `uart_config`, `adc_config`, `etimer0_config`, `etimer2_config`).

XCP objects use `Simulink.Parameter` / `Simulink.Signal` with `ExportedGlobal` storage, names from IRS011 and IRS012. Test-point lines are named and shown.

Application logic lives in atomic subsystems: ADC pack, IIR/PID, Kalman, FFT/matrix/solver, RGB modes and switch debounce, calibration snapshot/clamp, capture Hz conversion, heartbeat, UART echo-off loopback pattern, CAN1 TX/RX counters, timing publish from `dk_rt_prof`, application trace, watchdog kick from healthy flags.

Host simulation uses the library S-Function host drivers (mock/loopback, no MCU registers).

## Recorded library gaps

These stay documented in `models/DevkitBench/LIMITATIONS.md`. The library is not patched.

- UART is LINFlexD_1 on OpenSDA PD9/PD12, not IRS001 PF14/PF15 (J3-14/J3-16).
- `etimer_capture` reports period only. `capture_hz` is derived from period. `capture_permille` stays 0.
- `etimer_pwm` frequency is a compile-time discrete list. Runtime `compare_hz` does not retune.
- `rgb_led` is on/off. Intensity uses software PWM in the 10 ms control rate, with the library boolean input.
- XCP `XCP_WRITE_ALLOWED` is always true. Range handling is post-write clamp in the model.
- FreeRTOS scheduler trace hooks are compiled out. Application-mode trace only.
- Library XCP service runs in the background task below the rate tasks, not at design priority 7.
- `dk_rt_prof` supplies step time, max time, overruns, and stack high-water. IRS011 jitter and CPU percent are computed in the 1000 ms rate from those counters and STM.
- Pin map in [reqs/docs/design/pins.csv](reqs/docs/design/pins.csv) remains provisional.

## Git and ignore rules

Add a root [.gitignore](.gitignore) modeled on the library example ignore files:

- Ignore Simulink cache: `*.slxc`, `slprj/` except any shared utils the generated makefile needs.
- Ignore compiled and MATLAB-only products: `*.o`, `*.obj`, `*.a`, `*.d`, `*.map`, `*.lst`, `*.elf`, `*.hex`, `*.mex*`, `build/`, `*.mat`, `*.tmw`, `*.dmr`, `html/`, `tmwinternal/`.
- Track `_rtw` directories. Rely on the library-written `_rtw/.gitignore` (`!*` then re-ignore objects and `build/`).
- Do not ignore `*.a2l` or `*.dbc`. Copy `DevkitBench.a2l` and `DevkitBench.dbc` next to the model so they are committed even though `_rtw/.gitignore` ignores `*.a2l`.
- Do not add `plans/` to `.gitignore`.

`dkCommitRtw` in the library may create one commit of the whole `_rtw` tree during `slbuild`. That tree is tightly coupled generated source (atomicity Exception 1b/3). Application files still get one commit per edit. Do not rewrite history if the library already committed `_rtw`.

Each commit uses [`.cursor/rules/commit-template.mdc`](.cursor/rules/commit-template.mdc), configures git user as required, and pushes to `origin`.

MATLAB `.m` files: lowerCamelCase, one public function per file, MATLAB smart indent, `codeIssues` clean or justified `%#ok`. Simulink layout rules apply to the generated model.

## Build sequence

1. Save this approved plan to `plans/<YYYYMMDD_HHMMSS>_devkitbench-path-a-firmware.md` and commit that file alone.
2. Add root `.gitignore`.
3. Write `baseline/toolchain-versions.txt` from MATLAB MCP (`ver`, toolbox versions) and host tools (`/opt/e200-toolchain` clang 24.0.0git, `/opt/xcp-tools/bin/xcp-a2l`, OpenSDA under `/opt/e200-toolchain/bin/opensda`). MATLAB R2026b is installed at `/opt/MATLAB/R2026b`.
4. Add `models/DevkitBench/LIMITATIONS.md`.
5. Add `devkitBenchInit.m` with IRS012 defaults and IRS011 signals.
6. Add one generator function file per model region if the generator is split; otherwise one `buildDevkitBench.m` that builds the full model through MATLAB MCP, applies layout/name/zoom rules, and saves `DevkitBench.slx`.
7. `devkit_MPC5744P_init('tlc')`, generate the model, `slbuild('DevkitBench')`.
8. Confirm `DevkitBench_dk5744p_tlc_rtw/build/DevkitBench.elf`, `.hex`, and `.a2l` exist. Confirm `.dbc` exists. Patch DBC with XCP IDs if needed. Copy the four artifacts beside the model.
9. Inspect generated source: Path A TLC calls, FreeRTOS runtime, no Path B, no SPI/eDMA/SENT/LIN/I2C/DMAMUX blocks.
10. Commit `_rtw` non-compiled files, `.a2l`, `.dbc`, model `Makefile` forwarder, and remaining application files. Leave `.elf` and `.hex` untracked.

## Questions recorded for this plan

1. Library gaps: keep the submodule read-only and use closest library behavior. Answered: hybrid.
2. Artifact set: ELF only, or ELF/HEX/A2L/DBC? Answered later: all four.
3. Git: track `_rtw` non-compiled source and add `.gitignore`? Answered: yes.
4. Model name `DevkitBench` under `models/DevkitBench/`?
5. Watchdog timeout 100 ms until confirmed?
6. Include optional Kalman at 10 ms?
7. FlexCAN1 IDs `0x200`/`0x201`?
8. UART 115200 8N1 on the library OpenSDA pins?
9. Trace default application mode, scheduler mode deferred?
10. COMPARE frequencies fixed at 100 Hz and 200 Hz?
11. Calibration clamp after XCP write rather than bus-level reject?
12. Commit `.a2l` and `.dbc`, leave `.elf` and `.hex` untracked?

## Out of scope

- Editing the library or requirements submodules.
- Board flash, logic analyzer, CAN wiring, and other TD003 hardware tests.
- Claiming ASIL or closing open numeric tolerances (PWM, ADC, jitter, RGB polarity, watchdog).

## TODOs

- [x] Save the approved plan to `plans/20261224_231828_devkitbench-path-a-firmware.md` and commit that file alone
- [x] Add root `.gitignore` that tracks `_rtw` source and ignores compiled outputs
- [x] Record MATLAB, LLVM e200, OpenSDA, and xcp-a2l versions in `baseline/toolchain-versions.txt`
- [x] Write `models/DevkitBench/LIMITATIONS.md` for library gaps versus IRS/SSS
- [x] Add `models/DevkitBench/devkitBenchInit.m` with IRS011/IRS012 XCP objects
- [x] Generate `DevkitBench.slx` from Path A blocks, rates, pins, and application subsystems through MATLAB MCP
- [x] `slbuild` DevkitBench and produce elf, hex, a2l, and dbc with matching base names
- [ ] Commit `_rtw` non-compiled sources plus a2l and dbc; leave elf and hex untracked
