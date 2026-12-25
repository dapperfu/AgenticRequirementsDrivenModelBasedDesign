# Close simulink_DEVKIT-MPC5744P TOFIX items

Work in `third-party/simulink_DEVKIT-MPC5744P` on `dev/claude`. Path A owns `devkit_MPC5744P_tlc/shared`; copy that tree to Path B after shared edits. MATLAB work goes through MATLAB MCP only. One file per commit, then push.

## Decisions already taken

- eTimer 1 Hz: keep COMPARE0/COMPARE1 on PA7/PA8; use unused eTimer2 counters as 32-bit low words.
- XCP events: one channel per distinct measured sample time, including 5 ms and 20 ms; raise `XCP_MAX_EVENT` to at least 8.
- A2L limits: `xcp-a2l` reads `dk_xcp_limits` from the ELF.
- `make check`: fetch goil as a prerequisite. TD003 stays blocked; no DEVKIT is on USB.

## 1. DBC receive and XCP frames (IRS009)

`tools/dbcGenerator/dbcGenerator.m` currently walks only FlexCAN Transmit blocks.

- Add `receiveBlocks(model)` for Path A `sfun_dk5744p_can_receive` and Path B `CanReceive`.
- Emit `BO_` with `Vector__XXX` as transmitter and `DK5744P` as receiver. Name signals from the **data** output line (port 1). DLC is 8: the receive block has no DLC parameter.
- Find XCP Server on CAN (`DK-0027` / `XcpCan`). Read `cro_id`/`dto_id`. Emit 8-byte `XCP_CRO` and `XCP_DTO`, each with one opaque 64-bit signal, plus `CM_` that the payload is XCP.
- Extend `checkIds` so a received ID that is also transmitted is an error. CRO is receive, DTO is transmit.
- After the library change, name AgenticMBD `Can1Rx` data line so DBC generation does not fail on an unnamed signal. Rebuild and confirm the DBC has 0x100, 0x300, 0x301, 0x555, 0x556.

## 2. Per-rate XCP events (SRS012)

Today `dkWrapXcpDefinitions.m` writes `XCP_MEAS(..., "xcp")`, `xcp_symbols.c` binds every name to cycle 0, and the XCP block fires `dk_xcp_event(..., 0)` at 1 ms. `XCP_MAX_EVENT` is 4. `xcp-a2l` `event_cycle()` only parses names like `10ms`, so `rate_10ms` would get cycle 0 unless the tool is updated.

- Map each MEAS to `rate_<ms>ms` from its compiled sample time.
- Raise `XCP_MAX_EVENT` to 8 in vendored `xcp-c` and both shared copies.
- In `xcp_symbols_bind`, parse `rate_<ms>ms` into `cycle` with unit 6 (1 ms).
- Teach `xcp-a2l` `event_cycle()` the same names, rebuild, and install over `/opt/xcp-tools/bin/xcp-a2l`.
- Emit a small generated table from model rates to event channels. After each FreeRTOS rate step in `dk_rt_freertos.c`, call `dk_xcp_event` for that rate. Do the same in bare-metal and Trampoline so DAQ is not FreeRTOS-only.
- Keep XCP command service in the XCP block; stop using channel 0 as the only DAQ event.
- Rebuild AgenticMBD. Expect events `rate_1ms`, `rate_5ms`, `rate_10ms`, `rate_20ms`, `rate_100ms`, `rate_1000ms`, each MEASUREMENT on its own `FIXED_EVENT_LIST`.

## 3. A2L CHARACTERISTIC limits (SRS011, IRS012)

`dkXcpLimitsEmit.m` already clamps Parameter Min/Max to the type range and writes `dk_xcp_limits`. `xcp-a2l` still uses `datatype_limits`.

- In `xcp-a2l`, read `dk_xcp_limits` / `dk_xcp_limit_count` from the ELF and match entries by address.
- Write those min/max on CHARACTERISTIC records. If the table is absent, keep the type range.
- Rebuild AgenticMBD and confirm `pwm_hz` is `1 20000`, `compare_hz` is `1 20000`, `gain` is `0 10`.

## 4. eTimer compare down to 1 Hz (IRS012)

`DK_ETM_PWM_MIN_HZ` is 20. Channel 4 cannot cascade with channel 3 while COMPARE0 uses channel 3.

- Keep 16-bit PWM at 20 Hz and above.
- Below 20 Hz, allocate a free counter on the same eTimer as the 32-bit low word, clock the PWM channel from that counter output (not CASC-with-previous, which would steal channel 3), and claim the helper channel in the resource check.
- Set `DK_ETM_PWM_MIN_HZ` to 1. Update host HAL tests that currently expect 19 Hz to fail.
- In AgenticMBD `buildAgenticMbd.m`, stop clamping `compare_hz` to 20; clamp to 1..20000.
- Confirm both COMPARE outputs can run at 1 Hz together on PA7/PA8.

## 5. Path B library rebuild (OCD007)

Path B classes exist, including `RtProfile.m`, but `devkit_MPC5744P_coder.slx` was last generated on 2026-12-23.

- Refresh Path B `shared/` from Path A.
- Run `generate_classes`, then `build_library.m`.
- Run Path B tests (`BlockInterfaceTest`, `BlockBehaviorTest`, and the rest of `devkit_MPC5744P_coder/tests`).
- Rebuild Path A library if shared JSON/HAL/runtime changed.

## 6. Hardware TD003

No board is attached. Do not flash. Record TD003 as still blocked. After a board is connected, run TD003 for UART PF14/PF15, capture duty, jitter/response stamps, scheduler pads 84/85/86/87, and XCP write rejects.

## 7. `make check` and goil

`link_runtime.sh` expects `build/tools/goil/goil`. `dkGoilFetch.m` already knows how to download it.

- Add a `make check` prerequisite that fetches goil into `build/tools/goil` when missing (same URL/MD5 as the Trampoline README, or `DK_GOIL`).
- Re-run `make -C devkit_MPC5744P_tlc/shared check` and the Path B shared check.

## Verification

- `slbuild('AgenticMBD')` still writes ELF/HEX/A2L/DBC.
- `checkA2lAddresses` still matches all A2L objects.
- DBC contains every IRS009 ID.
- A2L events and CHARACTERISTIC limits match the decisions above.
- Host HAL/XCP tests pass; Trampoline link runs with goil present.

## Out of scope unless asked later

- Flashing hardware.
- Changing IRS012 to 20 Hz.
- Editing the `dev/grt` clone of the library.

## TODOs

- [x] Save this plan under AgenticMBD-Claude/plans with a timestamped name and commit only that file
- [ ] Extend dbcGenerator for receive frames, XCP CRO/DTO, and RX/TX ID conflicts; name AgenticMBD Can1Rx data
- [ ] Bind each measurement to rate_<ms>ms, raise XCP_MAX_EVENT, fire xcp_event from each rate task, teach xcp-a2l the event names
- [ ] Make xcp-a2l read dk_xcp_limits from the ELF and write CHARACTERISTIC min/max
- [ ] Reach 1 Hz eTimer PWM with spare-channel 32-bit periods; drop AgenticMBD compare_hz clamp from 20 to 1
- [ ] Refresh Path B shared copy, generate_classes, rebuild coder library, run Path B tests
- [ ] Fetch goil as a make check prerequisite and re-run shared checks
- [ ] Rebuild AgenticMBD and verify DBC IDs, A2L events, A2L limits, and checkA2lAddresses
- [ ] Leave TD003 blocked until a DEVKIT-MPC5744P is connected
