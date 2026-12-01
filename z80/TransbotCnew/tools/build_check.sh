#!/bin/sh
# Non-interactive copy of dev/build.bat (no emulator launch) that builds in tools/work/check so the
# checked-in .rel/.sms artifacts are left alone. Usage: tools/build_check.sh
set -e
export PATH="/c/Program Files/SDCC/bin:$PATH"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="$ROOT/tools/work/check"
rm -rf "$OUT"; mkdir -p "$OUT"
cp -r "$ROOT/dev" "$ROOT/crt0" "$ROOT/lib" "$OUT/"
cd "$OUT/dev"
find . \( -name '*.rel' -o -name '*.adb' -o -name '*.asm' -o -name '*.lst' -o -name '*.sym' -o -name '*.ihx' -o -name '*.sms' -o -name '*.map' -o -name '*.cdb' \) -delete
CC="sdcc --debug -c -mz80 --opt-code-speed --peep-file ../peep-rules.txt --std-c99"
(cd engine && for f in content_manager rle_manager pool_manager map_manager stage_manager; do $CC $f.c; done)
(cd object && for f in original_ram sprite_object; do $CC $f.c; done)
(cd screen && for f in game_screen title_screen; do $CC $f.c; done)
(cd source && $CC original_game.c && sdasz80 -plosgffjy original_game_z80.rel original_game_z80.s)
CC2="sdcc --debug -c -mz80 --opt-code-speed --peep-file peep-rules.txt --std-c99"
$CC2 game.c; $CC2 main.c
sdasz80 -plosgffjy ../crt0/crt0_sms.rel ../crt0/src/crt0_sms.s
sdcc --debug -o output.ihx --Werror --opt-code-speed -mz80 --no-std-crt0 --data-loc 0xC620 \
  ../crt0/crt0_sms.rel main.rel game.rel ../lib/SMSlib.lib \
  engine/content_manager.rel engine/rle_manager.rel engine/pool_manager.rel engine/map_manager.rel engine/stage_manager.rel \
  object/original_ram.rel object/sprite_object.rel screen/game_screen.rel screen/title_screen.rel \
  source/original_game.rel source/original_game_z80.rel
ihx2sms output.ihx output.sms
ls -l output.sms
