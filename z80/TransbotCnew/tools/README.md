# Porting `original_game_z80.s` to C

`dev/source/original_game_z80.s` is the generated Z80 translation of the original game. The aim is to
replace it routine by routine with C, keeping the ROM bootable and **provably identical** at every step.

## Layout

| C module | Original source | Ported so far |
|---|---|---|
| `dev/engine/stage_manager.c` | `engine/stage_manager.inc` ($050A-$0816) | all (`orig_stage_sequencer`, `orig_stage_start`) |
| `dev/engine/map_manager.c` | `engine/map_manager.inc` | `$0934` (`orig_stage_timer`), `$094A` |
| `dev/engine/pool_manager.c` | `engine/pool_manager.inc` | `$0F99` |
| `dev/object/sprite_object.c` | `object/sprite_object.inc` | `$0A40` |
| `dev/object/original_ram.h` | `devkit/enum_manager.inc` | named RAM variables, host RAM mapping |

Names are inferred from behaviour (the disassembly only has `$Cxxx` addresses). Anything that is a
best guess says so in a comment; the Z80 address is always in a comment next to the C function.

## How a routine is ported

1. Find a **closed section**: routines nothing else jumps into. Check *every* reference (`call`, `jp`, `jr`,
   `djnz`, `.dw` tables, `ld hl,#label`) and every **fall-through** (a routine that ends without
   `ret`/`jp` runs on into the next label; `$0934` fell into `$094A`, found only by the linker).
   `tools/callgraph.py` lists the call graph; about 40 routines in the file fall through.
2. Write the C. Registers become parameters/return values, RAM goes through `ORIG_BYTE/ORIG_WORD`
   (absolute addresses on the SMS, `orig_host_ram[]` on the `_CONSOLE` build).
3. Delete the asm. If *other asm* still calls the routine, leave a small exported shim under the
   old label (see `_LABEL_A40_` / `_LABEL_F99_`): it must preserve every register the original
   preserved, and reproduce any result the callers read (flags).
4. Replace the C-callable wrapper (`_orig_xxx::`) by the C function of the same name.
5. Add the files to `dev/build.bat`, `tools/build_check.sh`, `Game.vcxproj(.filters)` and `PROD_C` in
   `tools/verify/run_verify.py`, then add a test (below).

## Verification

The pristine original is kept in `tools/verify/baseline/` (there is no git history, so do not edit it).
`python tools/verify/run_verify.py [tests] [--trials N]` builds the same
test driver (`harness.c`) twice and runs both in SDCC's Z80 simulator (`sz80`):

* **oracle**: the pristine original asm
* **prod**: current `dev/` (C ports + remaining asm)

Both run identical seeded random RAM states through the routine under test and checksum the
outcome; any difference is reported with the first differing addresses. For the oracle and prod
asm to be comparable the script pads both with `.ds` so every shared label sits at the same
address (RAM holds pointers into ROM tables, so a shifted table would otherwise look like a bug).

| Test | What it covers |
|---|---|
| 1-3 | `orig_stage_sequencer`, `orig_stage_start`, `orig_stage_timer` with biased random state |
| 4-5 | the asm shims for `$0A40` / `$0F99` (registers and flags, not just RAM) |
| 6 | whole-game soak: boot like `screen_game_screen_load()`, then N gameplay frames, RAM compared each frame |

Trust checks for the harness itself:

* `python tools/verify/coverage.py 1 _LABEL_50A_ _LABEL_817_` - which original instructions the trials
  executed (test 1 reaches 326/326 of the stage section). The soak only reaches ~75 of them, so it is
  a regression net for integration, not a substitute for the unit tests.
* `python tools/verify/run_verify.py 1 --mutate 'engine/stage_manager.c|OLD|NEW'` injects a bug into the copied
  sources; eleven injected bugs were all caught.

Limits: the simulator does not model the undocumented flag bits 3/5, so those are masked; VDP/PSG port
traffic is not compared (the sim has no hardware); the soak runs without pad input.

## ROM budget

The ROM is 32 KB and was 31,289 bytes used before this work (31,496 after the first slice: **+207 bytes**).
C costs more than hand-written Z80, so the remaining ~1.3 KB will not last for the whole file;
expect to need a banked ROM (the crt0 already sets up the mapper) before the port is finished.
`tools/build_check.sh` builds a scratch copy and prints the size.
