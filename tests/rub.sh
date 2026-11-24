#!/bin/sh
# R3: semitone rubs between the tracks, each style (with "form": the form on): see tests/rub.c
cd "$(dirname "$0")/.." || exit 1
mkdir -p build
cc -O2 -std=c99 -w -DPLAT_HOST -Iapp/jungle -Ibase/include -include stdlib.h -include math.h tests/rub.c -o build/rub -lm || exit 1
for s in 0 1 2 3 4; do build/rub $s ${2:-240} ${1:-plain} ${3:-170}; done
