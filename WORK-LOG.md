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
| `REL/d/t/d_t_at0` (ATT_TAG: camera "attention" tag, overrides the game camera after the stick is held still in its area) | Matching | 28.03 -> 28.03 | Named `dCameraGame_c::fn_800822C0(f32 yawDeg)` (sets a forced yaw). |
| `d/a/d_a_door_base` (DOL; `dAcObjDoor_c`, base class of every door/shutter, keeps a list of all doors) | Matching | 28.03 -> 28.04 | Had no source. The door node at 0x330 is a plain `fLiNdBa_c` (a `dAcRef_c` would unlink in the dtor). |
| `REL/d/t/d_t_shutter_fence_forbiddance` | Matching | (with above) | Its execute walks the door list calling vt 0x8C. |
| `REL/d/t/d_t_minigame_insect_capture` (bug-catching minigame counter) | Matching | 28.04 -> 28.04 | `getBugIndex` lives in the DOL (`toBeSorted/misc_actor`); renamed its symbol. |
| `REL/d/t/d_t_musasabi` (spawns flying squirrels near a skydiving / Loftwing player) | Matching | 28.04 -> 28.05 | Gave `dAcOmusasabi_c` a partial layout (field 0x9AC) and named its cross-REL static `sCount`. |
| `REL/d/t/d_t_megami_diving` (Goddess Statue dive: success flag vs. void-out) | Matching | 28.05 -> 28.06 | Uses the vt 0x1B8 player call again with (1, 0, false). |
| `toBeSorted/unk_sorajima_list` (DOL 0x80006CC0; `findSMA2/3` look up two Skyloft NPCs) | Matching | 28.06 -> 28.06 | Branch `low-addr` starts here. `dAcNpc_c::NPC_ACTOR_LIST` moved to public. |
| `revolution/os/__ppc_eabi_init` (SDK: `__init_hardware`, `__flush_cache`, ctor/dtor runners, `exit`) | Matching | 28.06 -> 28.06 | First RVL SDK object with source. `__init_user` had to be an `asm` function (see patterns). |
| `revolution/os/__start` (SDK entry point, register/data/bss init, debug-BBA check) | Matching | 28.06 -> 28.07 | `__start`, `__my_flush_cache`, `__init_registers` are hand-written asm; `__check_pad3`, `__init_data` (+ inline copy/zero helpers) are C. |
| `PowerPC_EABI_Support/Runtime/Src/__mem` (`memcpy`, `memset`, `strlen`) | Matching | 28.07 -> 28.07 | `memcpy` on disc is the hand-optimised asm version (lfd/stfd 32-byte blocks), not the C loop the repo had; added weak `strlen`. |
| `TRK_MINNOW_DOLPHIN/.../exception.s` | **Skipped** | - | Pure asm exception-vector table (8 KB, mostly `.4byte` data). Nothing to decompile; dumping disassembly into `src/` is not progress. |
| `toBeSorted/d_jstudio` | **Skipped (multi-day)** | - | ~70 unnamed JStudio cutscene adaptor functions with no class layouts or source. |
| `toBeSorted/file_manager` | **Skipped (multi-day)** | - | 30 KB / 189 functions, 8% done. |
| `toBeSorted/save_related` (boot save check: `SaveMgr` checkForSave -> loadSave / checkForFreeSpace -> createFiles) | Matching | 28.07 -> 28.08 | Gave `SaveRelated` its state/step fields, ctor/dtor and a ptmf state table `sStateFuncs`. |
| `toBeSorted/d_d2d` (`d2d::defaultSet/draw/drawBefore/create`, plus `d2d::ColorRect_c`, the flat colour quad Link keeps at 0x40B0) | Matching | 28.08 -> 28.09 | Added `.data` (vtable) and `.sdata2` split ranges from auto-split gaps; declared `m2d::defaultSet/draw/drawBefore`; `dGfx_c::isLetterboxEnabled()`. |

## Compiler patterns worth remembering

- `mRotation.z = 0;` on an `mAng` compiles to a load from a compiler-made `.data` word
  (shows up as `lbl_NNN_data_XX`, mark it `scope:local` in the REL's symbols.txt).
- Passing `mAng` by value: caller copies to a stack temp and passes its address (`lha`/`sth`/`addi rX, r1`).
- Flag word checks: plain `mFlags & X` got CSE'd into one load; small inline member helpers
  (`checkFlag/onFlag/offFlag`) reproduce the original's reload-per-check.
- `u8` member passed as `s16` param emits an `extsh`; if the target has none, the param is likely `s32`/`int`.
- `x != 0xFF ? x : -1` into an `s16`: the original used `s32 v = -1; if (get() != 0xFF) v = get(); field = v;`
  (the ternary allocates the registers the other way round).
- Clamping `v == 0x7FFF || v < 1 ? 1 : v` matched only with `v` in a named local first.
- `checkBoolFlag(room, s16Field)` loading via `lha`+`clrlwi` (not `lhz`) needs `(s32)s16Field`;
  `overrideCam(..., (u16)player->mRoomID, ...)` gives the `lbz r0`/`extsb r6, r0` pair.
- Param getters as small inline methods returning `int` (not `u32`) give `cmpwi` instead of `cmplwi`.
- A `.ctors` entry that only zeroes a global list is `__sinit_\<file>_cpp` for a global `fLiMgBa_c`
  (no dtor registration is emitted for it).
- A run of `li rX, const` / `sth` pairs reusing one register (no hoisting) came from an unrolled
  `for` loop with a separate incrementing `u16 id = 0x8D; ... = id++;`, not from 12 statements.
- `(cond) ? 1 : 2` as `subf/subf/nor/srawi/addi 2` is `if (this == x) return SUCCEEDED; return FAILED;`.
- A range check kept as two signed compares plus a materialised bool (not one `cmplwi`) came from an
  inline `return 0 <= idx && idx <= N - 1;`.
- An unreferenced-looking `.rodata` block in front of the literal pool (code uses only literals) is a
  const struct of tuning values whose fields the code never reads; force it out with
  `extern const T x; const T x = {...};` (a plain `static const` is dropped).
- `mVec3_c scale = mScale; scale.x = mScale.x * 1.0f; ...` reproduces a "copied twice" vector
  (the `* 1.0f` folds away).
- `mVec3_c p = mPosition; p.y += K;` vs. `mVec3_c p(x, y + K, z)` changes load/store order.
- Stack slot order follows declaration order; unnamed temporaries get the lowest slots.
- Reading a param into a local *before* an unrelated constant store flips the register choice.
- Two bool locals swapped between r30/r31 regardless of declaration order; what decided it was the
  order of the `= false` assignments (`bool a; bool b; b = false; a = false;`).
- REL placeholder names like `TgFoo__init` / `TgFoo__update` / `TgFoo__vtable` must be renamed in
  `config/SOUE01/rels/<rel>/symbols.txt` to `create__..`, `actorExecute__..`, `__vt__..`.

- (SDK, Wii/1.0) A C function whose body is a single call either gets inlined (`-ipa file`) or, with
  `#pragma dont_inline`, becomes a tail call `b f`; no pragma or compiler version reproduced the framed
  `bl f` form, so `__init_user` is an `asm` function.
- `.init` code: `__declspec(section ".init")` on every function; the 16-byte gaps between them come out
  on their own. Hand-written runtime routines go in `asm` bodies with `nofralloc` (labels need no `.L_`).
- `if (p != nullptr) delete p;` keeps the caller-side null check that `delete p;` alone drops.
- A ptmf state table: `void (C::*fn)() = sTable[mState]; if (fn) (this->*fn)();` gives the
  copy-to-stack + `__ptmf_test` + `__ptmf_scall` sequence.
- A unit whose vtable/literals sit in an `auto_..` gap needs its `.data`/`.sdata2` range added in
  `splits.txt`; the SHA check confirms the range.

## Where I stopped (2026-12-03)

All matched work is committed; the build is clean and SHA-verified. Progress: **All 28.02% -> 28.06%**
(1753 -> 1760 files), 7 units / 8 files.

Next up:
- `REL/d/t/d_t_auto_message` (read, not started): needs `dFlowMgr_c` member at 0x100, and names for
  `fn_800C3D00` (triggers a flow entry point: label `id / 100`, `id % 100` style split with 10000/1000
  constants), `fn_800C3D80` / `fn_800C3D90` (read/set `dLytMsgWindow_c` bytes 0x80D/0x80F). The range
  check `isLinkWithinRangeForMessageMaybe` is float-heavy (`mVec3_c::Ey * mScale.y * 0.5f` offset, XZ
  distance via `EGG::Math<f>::sqrt`, then `labs(angle diff) <= 0x4000`).
- Other small tags: `d_t_dungeon_start`, `d_t_D3_scene_change`, `d_t_clef_game`, `d_a_message`,
  `d_a_obj_siren_barrier`, `d_a_obj_col`, `d_a_obj_rock_sky`; `d_t_shutter_fence_permission` (state machine).
- VR-relevant: `toBeSorted/d_camera_math` has 2 functions left (`camEaseIn` regswap,
  `camGetPointOnLine` stack swap).
