#!/bin/sh
# Stronkie's Opoly build: C (gcc -m68000) + vasm, linked into an Amiga hunk exe,
# packed floppy, demo, hard drive zip, WHDLoad.   Needs: . amiga-toolkit/setup.sh
set -e
cd "$(dirname "$0")/.."
TK=${AMIGA_TK:?run . amiga-toolkit/setup.sh first}
VER=${VER:-0.1}
NAME=StronkieOpoly
EXE=SOpoly
VOL="Stronkie's Opoly"
CC=m68k-linux-gnu-gcc
LD=m68k-linux-gnu-ld
CFLAGS="-m68000 -mstrict-align -fno-store-merging -Os -ffreestanding -fomit-frame-pointer -fno-common -fno-pic -fno-asynchronous-unwind-tables -fno-tree-loop-distribute-patterns -fno-builtin -Wall -Wno-unused-function -Isrc"
mkdir -p build/obj build/demo
SRCS="hw gfx sound board ui game ai main assets boardgfx v3gfx"

build() {   # $1 = out dir, $2 = extra flags
  OD=$1; shift
  mkdir -p $OD
  vasmm68k_mot -quiet -m68000 -Felf -o $OD/crt0.o src/crt0.s
  vasmm68k_mot -quiet -m68000 -Felf -o $OD/fast.o src/fast.s
  OBJS="$OD/crt0.o $OD/fast.o"
  for s in $SRCS; do
    $CC $CFLAGS "$@" -c src/$s.c -o $OD/$s.o
    OBJS="$OBJS $OD/$s.o"
  done
  $LD -T src/link.ld -q --no-warn-execstack -o $OD/game.elf $OBJS
}
build build/obj
build build/demo -DDEMO=1
# 68000 check: disassemble as plain 68000 and look for anything else
for d in build/obj build/demo; do
  if m68k-linux-gnu-objdump -d -m m68k:68000 $d/game.elf | grep -E '\.l +#?[^,]*,%d[0-7]$' | grep -E 'muls|mulu|divs|divu' ; then echo "68020 maths found"; exit 1; fi
  if m68k-linux-gnu-objdump -d -m m68k:68000 $d/game.elf | grep -E 'extbl|bfext|bfins|bfset|bfclr|bftst|chk2|cas |rtd|movec|pack|unpk|\*[248]\]' ; then echo "non-68000 code found"; exit 1; fi
done
python3 tools/elf2hunk.py build/obj/game.elf build/$EXE
python3 tools/elf2hunk.py build/obj/game.elf build/$EXE.test -sym >/dev/null
python3 tools/elf2hunk.py build/demo/game.elf build/${EXE}Demo
python3 tools/elf2hunk.py build/demo/game.elf build/${EXE}Demo.test -sym >/dev/null
echo "built build/$EXE (V$VER)"
