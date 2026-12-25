# AgenticMBD Path A model and library patches

Build the `AgenticMBD` Simulink model that meets reqs/ (OCD, SRS, SSS, IRS, SDD) and
reqs/docs/design Rev 0.2, using the Path A library `devkit_MPC5744P_tlc`, and produce
`AgenticMBD.elf`, `.hex`, `.a2l`, `.dbc`. Patch the library where it cannot meet a requirement.

## Decisions (user answers)

1. Start from scratch; the earlier DevkitBench plan is dropped (its file stays deleted).
2. Library gaps: patch the library submodule. Push the submodule over the SSH remote, but keep the
   `.gitmodules` URL as HTTPS.
3. Artifacts: ELF, HEX, A2L, DBC, same base name (SRS004, OCD006).
4. No flashing or hardware tests (TD003 stays open).
5. Model `AgenticMBD` at the repo root.
6. Model made by a generator script; the `.slx` is an output.
7. FlexCAN1 application frames: TX 0x300, RX 0x301, DLC 8, 20 ms, 500 kbit/s, 11-bit.
8. Watchdog timeout 2000 ms (provisional, SRS017).
9. XCP: patch the server to reject out-of-range / nonfinite DOWNLOADs per object (IRS007, SRS011).
10. Algorithms: IIR+PID 5 ms, Kalman 10 ms, FFT128 + 8x8 matmul + Newton solver 100 ms (SSS008).
11. Trace: disabled, application and scheduler modes, scheduler via FreeRTOS hooks (SSS013).
12. Verification: A2L-vs-ELF address check script (IRS008).

## Library patches (third-party/simulink_DEVKIT-MPC5744P)

Mirror every `shared/` change into `devkit_MPC5744P_coder/shared`.

- P1 UART Config: option LINFlexD_1 on PF14 TX / PF15 RX (IRS001, IRS006).
- P2 eTimer Capture: add a high-time output for duty (IRS011 capture_permille).
- P3 eTimer PWM: runtime frequency input (IRS012 compare_hz).
- P4 Runtime profile: per-task release jitter, response time, CPU load; new block exposing
  dk_rt_prof (IRS011, SRS013).
- P5 FreeRTOS scheduler trace hooks to PF4..PF7 behind a define (SSS013).
- P6 XCP DOWNLOAD range check table from Simulink.Parameter Min/Max (IRS007, SRS011).
- P7 DBC: add XCP CRO/DTO and CAN Receive frames (IRS009).
- P8 XCP event channels at 1, 10, 100 and 1000 ms (SRS012); the library raises one event only.

Design notes: trace application mode uses Simulink Coder custom-code entry/exit hooks calling the
library GPIO HAL (SDD003 "documented HAL hook"); RGB intensity is software PWM (SSS009) with the
rgb_led blocks at 1 ms driven by a duty computed in the 10 ms control rate.

Anything that cannot be fixed goes in `TOFIX_<tool>.md` at the repo root.

## TODOs

- [x] Save this plan to `plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md` and commit
- [x] Record toolchain versions in `baseline/toolchain-versions.txt` (SSS011)
- [ ] Library patches P1..P7, each its own commit in the submodule
- [x] Data script `agenticMbdData.m` (IRS011/IRS012 objects, pins, rates)
- [x] Generator `buildAgenticMbd.m` producing `AgenticMBD.slx`
- [x] slbuild to ELF/HEX/A2L/DBC
- [ ] `checkA2lAddresses.m` comparing A2L addresses with ELF symbols
- [ ] Export StrictDoc requirements to ReqIF in `reqif/` (strictdoc export --formats reqif-sdoc)
- [ ] Import ReqIF with Requirements Toolbox (slreq.import) and link every AgenticMBD subsystem/block to its requirement; save `.slreqx`/`.slmx`
- [ ] TOFIX files for any remaining tool stoppers
