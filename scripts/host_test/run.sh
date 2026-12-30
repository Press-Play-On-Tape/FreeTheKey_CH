#!/bin/sh
# Plays Free The Key on this computer (not the board): an autopilot presses the
# buttons, and frames are saved to scripts/host_test/shots/*.png.
#
#     sh scripts/host_test/run.sh          (from anywhere)
#
# Four parts, side by side:
#     screens        the splash, every menu, the buttons, undo, reset, the save
#     first, second  levels 1 to 20 and 21 to 40, each played in the fewest moves
#     rules          the board against the Arduboy game's own rules, at random
#
# It uses the board package's own CHGame and CHGfx libraries, in their
# simulator build (CHSIM): only the panel, the clock and the buttons are
# stand-ins. Undefined behaviour (an overflow, a read outside an array) or a
# failed check stops it. The libraries' objects are kept in work/ for next time.
cd "$(dirname "$0")" || exit 1
LIB=${CHGAME_PKG:-$HOME/Library/Arduino15/packages/CHGame}/hardware/ch32v/0.4.1/libraries
[ -d "$LIB" ] || { echo "no CHGame board package at $LIB"; exit 1; }
JOBS=$(sysctl -n hw.ncpu 2>/dev/null || nproc)
B=work; rm -rf shots $B/game; mkdir -p $B/lib $B/game shots
export INC="-Iinc -I../.. -I$LIB/CHGame/src -I$LIB/CHGfx/src"
export FLAGS="-std=c++17 -O2 -g -DCHSIM -DCH32X035 -Wno-everything"
export SAN="-fsanitize=undefined,bounds -fno-sanitize-recover=undefined"

ls "$LIB"/CHGfx/src/CHGfx_*.cpp "$LIB"/CHGame/src/chgame/*.cpp | grep -v /Debug.cpp |
  xargs -P "$JOBS" -n 1 sh -c 'o=work/lib/$(basename "$0").o; [ -f "$o" ] || clang++ $FLAGS $INC -c "$0" -o "$o"' || exit 1
{ echo main.cpp; echo framebuffer.cpp; find ../../src -name '*.cpp'; } |
  xargs -P "$JOBS" -n 1 sh -c 'clang++ $FLAGS $SAN $INC -c "$0" -o work/game/$(basename "$0").o' || exit 1
clang++ $SAN $B/lib/*.o $B/game/*.o -o $B/freethekey_host || exit 1

bad=0
for part in screens first second rules; do
  ( perl -e 'alarm 90; exec @ARGV' ./$B/freethekey_host $part > "$B/$part.txt" 2>&1 ) 2>/dev/null &
done
wait
for part in screens first second rules; do
  cat $B/$part.txt
  grep -q '^passed$' $B/$part.txt || { echo "$part FAILED"; bad=1; }     # it says so itself, last of all
done

python3 -c "
import glob, os
from PIL import Image
for p in glob.glob('shots/*.ppm'):
    Image.open(p).resize((256, 256), Image.NEAREST).save(p[:-4] + '.png'); os.remove(p)
" || true
[ $bad = 0 ] && echo "all passed" || echo "FAILED"
exit $bad
