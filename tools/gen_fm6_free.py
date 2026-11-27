#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Amenity+ F6e: Facility's own bank of free FM6 voices (app/jungle/fm6_free.h), beside M-VAVE's factory bank.

  python3 tools/gen_fm6_free.py app/jungle/fm6_free.h

Every voice is a packed 128-byte DX7 record (OP6 first, the name in its last ten bytes). Where they come from:

- ROUND BASS: SLOOP / Felucca's factory patch (tools/gen_fm6_patches.py of github.com/isod89/sloop-fm1,
  Copyright (C) 2026 Leo Kuroshita, Hugelton Instruments), GPL-3.0-only. Its own patch, no factory ROM data.
- FLUTE TONE, DRAWBAR, STRING PAD, TREM BELL: OpenDX7's built-in bank (js/dx7-patch.js of
  github.com/keithadler/opendx7, Copyright (c) 2026 Keith Adler), MIT; "original clean-room designs (not copies
  of DX7 ROM patches)". Renamed here (Flute Tone, Drawbar Organ, String Pad, Tremolo Bell); FLUTE TONE transposed
  an octave up, the other values as they are.
- ORCH HIT: ours (Marote's stab, 27 nov 2026): an orchestra hit built from the idea (a brass blat, strings an
  octave up, a low thump with a noisy edge, the pitch falling into the note), not from any cartridge's values.

No Yamaha ROM or VRC data is here: those cartridges are commercial.
"""
import sys
from pathlib import Path

ROUND_BASS = [
     99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,   0,   2,
      0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,   0,
      2,   0,  99,  72,  50,  75,  99,  65,  40,   0,  39,   0,   0,   0,  56,  24,
     78,   4,   0,  99,  55,  40,  75,  99,  70,  50,   0,  39,   0,   0,   0,  64,
      4,  80,   2,   0,  99,  60,  40,  75,  99,  72,  55,   0,  39,   0,   0,   0,
     56,  20,  80,   2,   0,  99,  40,  30,  75,  99,  85,  70,   0,  39,   0,   0,
      0,  56,   8,  99,   2,   0,  99,  99,  99,  99,  50,  50,  50,  50,   4,   8,
     35,   0,   0,   0,   1,  24,  82,  79,  85,  78,  68,  32,  66,  65,  83,  83]

FLUTE_TONE = [
     99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,   0,   2,
      0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,   0,
      2,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,
      0,   2,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,
      0,   0,   2,   0,  75,  50,  45,  60,  99,  60,  55,   0,  43,   0,  26,   0,
     56,  16,  55,   2,   0,  70,  40,  40,  55,  99,  92,  92,   0,  39,   0,   0,
      0,  56,   8,  99,   2,   0,  99,  99,  99,  99,  50,  50,  50,  50,   0,   3,
     38,   0,   8,   0,  48,  24,  70,  76,  85,  84,  69,  32,  84,  79,  78,  69]

DRAWBAR = [
     99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,  93,   2,
      0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,  84,
      4,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,   0,
     79,   6,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,  56,
      0,  74,   8,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,
     56,   0,  69,  12,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,
      0,  56,   0,  64,  16,   0,  99,  99,  99,  99,  50,  50,  50,  50,  31,   0,
     35,   0,   0,   0,   0,  24,  68,  82,  65,  87,  66,  65,  82,  32,  32,  32]

STRING_PAD = [
     60,  40,  40,  60,  99,  70,  70,   0,  43,   0,  26,   0,  56,  12,  60,   2,
      0,  60,  40,  40,  60,  99,  70,  70,   0,  43,   0,  26,   0,  56,  12,  60,
      2,   0,  60,  40,  40,  60,  99,  70,  70,   0,  43,   0,  26,   0,  56,  12,
     60,   2,   0,  50,  30,  30,  50,  99,  95,  95,   0,  39,   0,   0,   0,  48,
      4,  88,   2,   0,  55,  35,  35,  55,  99,  80,  80,   0,  43,   0,  26,   0,
     48,  12,  70,   2,   0,  50,  30,  30,  50,  99,  95,  95,   0,  39,   0,   0,
      0,  64,   4,  97,   2,   0,  99,  99,  99,  99,  50,  50,  50,  50,   1,   4,
     35,   0,   0,   0,   0,  24,  83,  84,  82,  73,  78,  71,  32,  80,  65,  68]

TREM_BELL = [
     99,  60,  30,  70,  99,  55,   0,   0,  43,   0,  26,   0,  56,  20,  68,  10,
      0,  99,  25,  12,  40,  99,  88,   0,   0,  39,   0,   0,   0,  56,  10,  98,
      2,   0,  99,  65,  35,  72,  99,  50,   0,   0,  43,   0,  26,   0,  56,  20,
     62,  16,   0,  99,  25,  12,  40,  99,  88,   0,   0,  39,   0,   0,   0,  56,
     10,  87,   2,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,   0,
     56,   0,   0,   2,   0,  99,  99,  99,  99,  99,  99,  99,   0,  39,   0,   0,
      0,  56,   0,   0,   2,   0,  99,  99,  99,  99,  50,  50,  50,  50,   4,   1,
     45,   0,   0,  40,   0,  24,  84,  82,  69,  77,  32,  66,  69,  76,  76,  32]



def op(r=(99, 99, 99, 99), l=(99, 99, 99, 0), out=0, fc=1, ff=0, det=7, mode=0, vel=0, ams=0, rs=0,
       bp=39, ld=0, rd=0, lc=0, rc=0):
    """one operator, packed (17 bytes)"""
    return [*r, *l, bp, ld, rd, (lc & 3) | (rc & 3) << 2, (rs & 7) | (det & 15) << 3, (ams & 3) | (vel & 7) << 2,
            out, (mode & 1) | (fc & 31) << 1, ff]


def voice(name, alg, ops, fb=0, pr=(99, 99, 99, 99), pl=(50, 50, 50, 50), lfo=(35, 0, 0, 0), lfw=0, pms=0, tr=24,
          sync=1):
    """ops OP1..OP6; alg 1..32"""
    b = []
    for o in reversed(ops):   # the record starts with OP6
        b += o
    b += [*pr, *pl, alg - 1, (fb & 7) | (sync & 1) << 3, *lfo, (lfw & 7) << 1 | (pms & 7) << 4, tr]
    b += [ord(c) for c in name.ljust(10)[:10]]
    assert len(b) == 128 and all(0 <= x < 128 for x in b)
    return b


# Algorithm 5: three pairs, 1<-2, 3<-4, 5<-6 (the feedback on 6). The carriers hold (the gate cuts the stab), all
# fast; the pitch starts a little high and falls in 20-odd ms.
ORCH_HIT = voice("ORCH HIT", 5, [
    op(r=(99, 45, 30, 55), l=(99, 85, 70, 0), out=99, fc=1, vel=2),          # 1: the brass
    op(r=(99, 50, 35, 63), l=(99, 85, 60, 0), out=88, fc=1, vel=3),          # 2: its blat, 1:1
    op(r=(95, 45, 30, 55), l=(99, 85, 70, 0), out=88, fc=2, det=10, vel=1),  # 3: the strings, an octave up, wide
    op(r=(99, 50, 35, 63), l=(99, 85, 60, 0), out=84, fc=2, det=4),          # 4: their bow
    op(r=(99, 60, 40, 55), l=(99, 40, 0, 0), out=95, fc=0, vel=2),           # 5: the thump, an octave down
    op(r=(99, 75, 50, 70), l=(99, 20, 0, 0), out=80, fc=3, ff=50)],          # 6: its edge (feedback 5)
    fb=5, pr=(99, 70, 99, 99), pl=(56, 50, 50, 50))   # (27 nov: "muy estridente": the blat, the bow, the edge down)

# FLUTE TONE an octave up (Marote, 27 nov): its transpose C3 -> C4 (byte 117: 24 -> 36)
FLUTE_TONE[117] = 36

VOICES = [("ROUND BASS", ROUND_BASS), ("FLUTE TONE", FLUTE_TONE), ("DRAWBAR", DRAWBAR), ("STRING PAD", STRING_PAD),
          ("TREM BELL", TREM_BELL), ("ORCH HIT", ORCH_HIT)]


def main(path):
    L = ["/* SPDX-License-Identifier: GPL-3.0-only",
         " * generated by tools/gen_fm6_free.py: Facility's free FM6 voices, packed (128 bytes). ROUND BASS: SLOOP /",
         " * Felucca (Leo Kuroshita), GPL-3.0-only; FLUTE TONE, DRAWBAR, STRING PAD, TREM BELL: OpenDX7 (Copyright (c)",
         " * 2026 Keith Adler), MIT (LICENSE.md); ORCH HIT: ours. */",
         "#pragma once", "#include <stdint.h>", f"#define FM6_NFREE {len(VOICES)}",
         f"enum {{ {', '.join('FREE_' + n.replace(' ', '_') for n, _ in VOICES)} }};",
         f"static const uint8_t FM6_FREE[{len(VOICES)}][128] = {{"]
    for name, b in VOICES:
        assert len(b) == 128 and bytes(b[118:128]).decode().rstrip() == name, name
        L.append(f"    {{/* {name} */")
        L.append(",\n".join("     " + ", ".join(f"{x:3d}" for x in b[i:i + 16]) for i in range(0, 128, 16)) + "},")
    L.append("};")
    Path(path).write_text("\n".join(L) + "\n")
    print(f"fm6 free voices: {len(VOICES)} -> {path}")


if __name__ == "__main__":
    main(sys.argv[1])
