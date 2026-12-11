// =============================================================================
// Inferred_00469c60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Inferred_00469c60.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_00469c60 (placeholder name for 00469c60 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"

int __cdecl sub_00469c60(int index)
{
    static int keyMap[0x143];
    static bool initialized = false;

    if (!initialized)
    {
        for (int i = 0; i < 0x143; ++i)
            keyMap[i] = 0;
        keyMap[0xd] = 0xd;
        keyMap[0x10f] = 0xd;
        keyMap[0x13c] = 0x2a;
        keyMap[0x13d] = 0x2c;
        keyMap[0x1b] = 0x1b;
        keyMap[0x8] = 0x8;
        keyMap[0x9] = 0x9;
        keyMap[0x132] = 0xa2;
        keyMap[0x130] = 0xa0;
        keyMap[0x5c] = 0xe2;
        keyMap[0x12f] = 0xa1;
        keyMap[0x10c] = 0x6a;
        keyMap[0x134] = 0xa4;
        keyMap[0x20] = 0x20;
        keyMap[0x12d] = 0x14;
        keyMap[0x11a] = 0x70;
        keyMap[0x11b] = 0x71;
        keyMap[0x11c] = 0x72;
        keyMap[0x11d] = 0x73;
        keyMap[0x11e] = 0x74;
        keyMap[0x11f] = 0x75;
        keyMap[0x120] = 0x76;
        keyMap[0x121] = 0x77;
        keyMap[0x122] = 0x78;
        keyMap[0x123] = 0x79;
        keyMap[0x12c] = 0x90;
        keyMap[0x12e] = 0x91;
        keyMap[0x107] = 0x67;
        keyMap[0x108] = 0x68;
        keyMap[0x109] = 0x69;
        keyMap[0x10d] = 0x6d;
        keyMap[0x104] = 0x64;
        keyMap[0x105] = 0x65;
        keyMap[0x106] = 0x66;
        keyMap[0x10e] = 0x6b;
        keyMap[0x101] = 0x61;
        keyMap[0x102] = 0x62;
        keyMap[0x103] = 0x63;
        keyMap[0x100] = 0x60;
        keyMap[0x10a] = 0x6e;
        keyMap[0x124] = 0x7a;
        keyMap[0x125] = 0x7b;
        keyMap[0x126] = 0x7c;
        keyMap[0x127] = 0x7d;
        keyMap[0x128] = 0x7e;
        keyMap[0x131] = 0xa3;
        keyMap[0x10b] = 0x6f;
        keyMap[0x133] = 0xa5;
        keyMap[0x116] = 0x24;
        keyMap[0x111] = 0x26;
        keyMap[0x118] = 0x21;
        keyMap[0x114] = 0x25;
        keyMap[0x113] = 0x27;
        keyMap[0x117] = 0x23;
        keyMap[0x112] = 0x28;
        keyMap[0x119] = 0x22;
        keyMap[0x115] = 0x2d;
        keyMap[0x7f] = 0x2e;
        keyMap[0x136] = 0x5b;
        keyMap[0x135] = 0x5c;
        keyMap[0x13f] = 0x5d;
        initialized = true;
    }
    return keyMap[index];
}
