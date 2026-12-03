# Decomp work log (branch `vr-decomp-work`)

Setup: zeldaret/ss cloned to `D:\ss-decomp` at upstream `96f2dd54`. `orig/SOUE01` was filled from the
user's own 1.0 disc image (`sys/main.dol` via `build/tools/dtk.exe vfs cp "<image>.rvz:sys/main.dol"`,
`files/rels.arc` via DolphinTool). Build with `python configure.py` then `ninja` (ninja from pip).

Helper scripts live outside the repo in `D:\ss-decomp-tools`:
- `near.py build/report.json [N]` lists units closest to fully matched (run
  `build/tools/objdiff-cli.exe report generate -o build/report.json` first).
- `fdiff.py <unit-name> [symbol] [verbose]` rebuilds one object and diffs it per function against the
  target using `dtk elf disasm` (compiler-local labels such as `"@1234"` vs `lbl_..._rodata_0` are
  expected to differ; objdiff ignores those).

## Baseline

`ninja` progress at the start: **All 28.02% matched** (3,510,216 / 12,527,828 code bytes,
34,040 / 76,964 functions, 1753 / 3088 files).

## Units

| Unit | Status | All % before -> after | Notes |
| --- | --- | --- | --- |
| `REL/d/t/d_t_player_restart` (PL_RESTART tag: sets Link's void-out respawn point) | Matching | 28.02 -> 28.03 | Needed real signatures for `dAcPy_c::setVoidoutRespawnPos`, `FileManager::setInfo_FileB`, and vt 0x1B8 of `daPlayerActBase_c` (symbols.txt renamed). |

## Compiler patterns worth remembering

- `mRotation.z = 0;` on an `mAng` compiles to a load from a compiler-made `.data` word
  (shows up as `lbl_NNN_data_XX`, mark it `scope:local` in the REL's symbols.txt).
- Passing `mAng` by value: caller copies to a stack temp and passes its address (`lha`/`sth`/`addi rX, r1`).
- Flag word checks: plain `mFlags & X` got CSE'd into one load; small inline member helpers
  (`checkFlag/onFlag/offFlag`) reproduce the original's reload-per-check.
- `u8` member passed as `s16` param emits an `extsh`; if the target has none, the param is likely `s32`/`int`.
- REL placeholder names like `TgFoo__init` / `TgFoo__update` / `TgFoo__vtable` must be renamed in
  `config/SOUE01/rels/<rel>/symbols.txt` to `create__..`, `actorExecute__..`, `__vt__..`.
