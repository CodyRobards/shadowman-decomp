#!/usr/bin/env bash
set -e
OUT=/home/d00mnukem/Decomp/shadowman-decomp/pc-port/generated
SRC=/home/d00mnukem/Decomp-RetroReversing/shadowman/port/src
mkdir -p "$OUT/fixed" "$OUT/obj"
cp "$SRC/boot_globals.c" "$SRC/rom_offsets.S" "$SRC/rsp_placeholders.S" "$OUT/fixed/"
gcc -c -O0 "$OUT/fixed/boot_globals.c" -o "$OUT/obj/fixed_boot_globals.o"
gcc -c "$OUT/fixed/rom_offsets.S" -o "$OUT/obj/fixed_rom_offsets.o"
gcc -c "$OUT/fixed/rsp_placeholders.S" -o "$OUT/obj/fixed_rsp_placeholders.o"
ls -la "$OUT/obj"/fixed_*.o
