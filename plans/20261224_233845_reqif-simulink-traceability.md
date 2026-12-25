# ReqIF export and DevkitBench requirements links

## Decisions already taken

- Export [reqs/](reqs/) and Path A library [third-party/simulink_DEVKIT-MPC5744P/reqs/](third-party/simulink_DEVKIT-MPC5744P/reqs/). Leave trampoline `.sdoc` files out.
- Write one `.reqif` per StrictDoc document under [reqif/](reqif/).
- Import with Requirements Toolbox as referenced requirements so later ReqIF updates can refresh the sets.
- Link every named block and subsystem in [models/DevkitBench/DevkitBench.slx](models/DevkitBench/DevkitBench.slx), including Path A I/O blocks. Skip Terminators, Constants, Unit Delays, and hidden MATLAB Function `SFunction` children.
- Use Implement links. If a named block has no mapping, stop.
- Export TP/TD into ReqIF. Do not create Implement links from blocks to TP/TD.
- Commit `.reqif`, imported `.slreqx`, and the DevkitBench link set. Generate an HTML traceability report.
- Do this work now. Resume Path A firmware `slbuild` after it.
- Leave [reqs/](reqs/) and the library submodule `.sdoc` files unchanged. Export through StrictDoc MCP. All MATLAB work goes through MATLAB MCP.
- Follow [MathWorks requirements traceability](https://www.mathworks.com/discovery/requirements-traceability.html) and the Requirements Toolbox ReqIF import and Simulink linking workflow.

## Architecture

```mermaid
flowchart LR
  sdocProject[reqs sdoc]
  sdocLib[library reqs sdoc]
  exportMcp[StrictDoc MCP reqif-sdoc]
  reqifDir[reqif per document]
  importMatlab[slreq.import referenced]
  slreqx[reqif slreqx sets]
  model[DevkitBench.slx named blocks]
  links[Implement links slmx]
  report[traceability HTML]
  sdocProject --> exportMcp
  sdocLib --> exportMcp
  exportMcp --> reqifDir
  reqifDir --> importMatlab
  importMatlab --> slreqx
  slreqx --> links
  model --> links
  links --> report
```

## Export

Use `strictdoc_export` with `formats=reqif-sdoc`, profile `p01_sdoc`. StrictDoc writes `output.reqif` into the chosen output folder, so export one document at a time into a temp folder, then move and rename to `reqif/<document-stem>.reqif`.

Project documents:

- `OCD001.sdoc`, `SRS001.sdoc`, `IRS001.sdoc`, `SSS001.sdoc`, `SDD001.sdoc`, `TP001.sdoc`, `TD001.sdoc`, `TD002.sdoc`, `TD003.sdoc`, `TD004.sdoc`

Library documents:

- `SRS-001_dual_path_system.sdoc`, `SRS-002_hardware_capability.sdoc`, `SRS-003_hellotick_examples.sdoc`, `SSS-001_libraries_packaging_sil.sdoc`, `SSS-003_xcp_calibration_measurement.sdoc`, `TP-001_verification_plan.sdoc`

Keep UID as `ReqIF.ForeignID`. After export, confirm each file contains the source UIDs.

## Import and link

Add [models/DevkitBench/importDevkitBenchReqif.m](models/DevkitBench/importDevkitBenchReqif.m) and [models/DevkitBench/linkDevkitBenchRequirements.m](models/DevkitBench/linkDevkitBenchRequirements.m). One public function per file. Smart-indent and `codeIssues` through MATLAB MCP.

Import each `.reqif` with `slreq.import(..., asReference=true)` into `reqif/`. Store sets as referenced requirements.

Create Implement links with `slreq.createLink` from each named Simulink object to the mapped requirement. Save the model link set next to [models/DevkitBench/DevkitBench.slx](models/DevkitBench/DevkitBench.slx).

Named-block mapping, primary UID first:

- Config: `ClockConfig` HW-12-2, `Adc0Config`/`Adc1Config` HW-03, `Can0Config`/`Can1Config` HW-06-1, `UartConfig` HW-07-1, `Etimer0Config`/`Etimer2Config` HW-05, `XcpCan` IRS003
- 1 ms: `Adc1ms` SDD004, `Pot` SDD001, `AdcExt0`/`AdcExt1` SDD001, `PackAdc` IRS011
- 5 ms: `Fast5ms`/`IirPid` SSS008
- 10 ms: `Control10ms` SDD004, `Clamp` IRS012, `RgbGpio` SSS009, `Kalman` SSS008, `Healthy`/`Watchdog` SSS012, `Duty0`–`Duty3`/`Pwm0`–`Pwm3` IRS012, `GpioIn*`/`GpioOut*` SDD001, `LedR`/`LedG`/`LedB` SSS009, `Sw1`/`Sw2` SSS009
- 20 ms: `Periph20ms` SDD004, `Cap0`/`Cap1`/`CaptureHz` SDD001, `Compare0`/`Compare1` SDD002, `Can1Tx`/`Can1Rx`/`Can1Pack`/`Can1Count` IRS005, `UartTx`/`UartRx`/`UartPack`/`UartCount` IRS006
- 100 ms: `Slow100ms`/`SlowAlg` SSS008, `Heartbeat`/`HbTx` IRS004
- 1000 ms: `Diag1000ms` SDD004, `Stm`/`Pit`/`ResetCause` SDD001, `Timing` IRS011
- Trace: `TraceAdc`/`TraceControl`/`TraceSlow`/`TraceXcp` SDD003
- Model root `DevkitBench` SDD006

Also link Path A I/O blocks to the matching library hardware UID (`HW-01` GPIO, `HW-02` RGB/switch/POT, `HW-03` ADC, `HW-04` FlexPWM, `HW-05` eTimer/PIT/STM, `HW-06` CAN, `HW-07` UART, `HW-13` watchdog, `XCP-012` XCP CAN).

If any named block in that inventory has no mapping, stop before saving links.

## Report and ignore rules

Generate `reqif/devkitbench-traceability.html` with `slreq.generateReport`, including links. Root [.gitignore](.gitignore) currently ignores `**/html/`. Keep the report outside any `html/` folder so it stays tracked.

Do not add `plans/` or `reqif/` to `.gitignore`.

## Build sequence

1. Save this plan to `plans/<YYYYMMDD_HHMMSS>_reqif-simulink-traceability.md` and commit that file alone.
2. Export each project and library `.sdoc` to `reqif/<stem>.reqif` through StrictDoc MCP.
3. Import the ReqIF files as referenced `.slreqx` sets.
4. Create Implement links for every named DevkitBench block. Fail on an unmapped named block.
5. Generate the HTML traceability report and confirm every named block has at least one Implement link.
6. Commit each edit on its own and push to `origin`.

## Questions recorded for this plan

1. Requirement scope: project `reqs/` plus Path A library `reqs/`.
2. Link scope: every named DevkitBench block and subsystem, including library I/O blocks.
3. ReqIF layout: one file per StrictDoc document.
4. Import mode: referenced requirements.
5. Link type: Implement.
6. Unmapped named block: stop.
7. TP/TD: export only, no Implement links from blocks.
8. Artifacts: commit ReqIF, slreqx, and the link set.
9. Report: HTML traceability report.
10. Firmware: do this work now, resume `slbuild` after.

## Out of scope

- Editing StrictDoc sources.
- Linking trampoline requirements or the Path A library model itself.
- Linking Terminators, Constants, and hidden MATLAB Function children.
- Finishing the unfinished Path A `slbuild` in this plan.

## TODOs

- [ ] Export each project and Path A library `.sdoc` to `reqif/<stem>.reqif` through StrictDoc MCP
- [ ] Import the ReqIF files into referenced Requirements Toolbox `.slreqx` sets
- [ ] Create Implement links from every named DevkitBench block to a mapped requirement; fail if any named block is unmapped
- [ ] Generate `reqif/devkitbench-traceability.html` and confirm every named block has an Implement link
