# Blocker: simulink_DEVKIT-MPC5744P library (`third-party/simulink_DEVKIT-MPC5744P`)

Run and counts: see `blocker/qemu-system-e200.md`. Details: `BLOCKERS.md` section 2.

| Symptom | Tests | Status |
|---|---|---|
| `dk_xcp_can_tx` sends the packet length as the DLC, so frames are not padded to 8 | SIL-14 connect/status (2) | Confirmed (BLOCKERS 2.1) |
| `XCP_READ_ALLOWED`/`XCP_WRITE_ALLOWED` are `1`, so arbitrary addresses are accepted | SIL-17 invalid address (2), SIL-16 reject writes | Confirmed (BLOCKERS 2.2) |
| `GET_STATUS` answered `ERR_CMD_UNKNOWN` after the malformed-frame step; pyxcp gets `ERR_OUT_OF_RANGE` on reads and boundary downloads | SIL-14 malformed (2), SIL-16/17 pyxcp (3) | Observed (BLOCKERS 2.3) |
| `DOWNLOAD` of a float NaN is accepted by `dk_xcp_limits` | SIL-17 calibration boundaries | Observed |
| The linker flags have no `-Wl,-Map`, so no `.map` file is produced | `SIL_MAP_HASH` strict mode and map checks skip | Confirmed: `LDFLAGS_DK_RUNTIME` in the generated `AgenticMBD.mk` |
| Struct-member A2L objects (`dk_rt_prof[n].field`) come from the library's A2L generator and have no ELF symbol of the same name | SIL-33 A2L vs ELF (70 objects) | Confirmed. Fix is here or in the test (see the tests blocker) |
