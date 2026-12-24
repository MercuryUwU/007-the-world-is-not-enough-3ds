#!/bin/bash
# Run after N64Recomp: renames the generated body of the game's ROM read
# (8000B9A0) so overlays_3ds.cpp's wrapper of the same name takes the calls.
set -e
dir=${1:?usage: fix_generated.sh <RecompiledFuncs dir>}
f=$(grep -l "^RECOMP_FUNC void func_8000B9A0(" "$dir"/funcs_*.c)
sed -i 's/^RECOMP_FUNC void func_8000B9A0(/RECOMP_FUNC void twine_original_rom_read(/' "$f"
sed -i "s/^void func_8000B9A0(uint8_t\\* rdram, recomp_context\\* ctx);/&\\nvoid twine_original_rom_read(uint8_t* rdram, recomp_context* ctx);/" "$dir/funcs.h"
