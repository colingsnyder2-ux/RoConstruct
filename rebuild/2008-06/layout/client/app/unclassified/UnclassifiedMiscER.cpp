// =============================================================================
// AutoRecover_004697e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004697e0.cpp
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

// INFERRED: table at 0x96e3f8 (0x143 dwords) and init flag at 0x96e904 are file-local statics.
static int g_table[0x143];
static bool g_init;

extern "C" int fn_004697e0(int index)
{
    if (g_init)
        return g_table[index];

    for (int i = 0; i < 0x143; i++)
        g_table[i] = 0;
    g_table[27] = 1;
    g_table[49] = 2;
    g_table[50] = 3;
    g_table[51] = 4;
    g_table[52] = 5;
    g_table[53] = 6;
    g_table[54] = 7;
    g_table[55] = 8;
    g_table[56] = 9;
    g_table[57] = 10;
    g_table[48] = 11;
    g_table[45] = 12;
    g_table[61] = 13;
    g_table[8] = 14;
    g_table[9] = 15;
    g_table[113] = 16;
    g_table[119] = 17;
    g_table[101] = 18;
    g_table[114] = 19;
    g_table[116] = 20;
    g_table[121] = 21;
    g_table[117] = 22;
    g_table[105] = 23;
    g_table[111] = 24;
    g_table[112] = 25;
    g_table[91] = 26;
    g_table[93] = 27;
    g_table[13] = 28;
    g_table[306] = 29;
    g_table[97] = 30;
    g_table[115] = 31;
    g_table[100] = 32;
    g_table[102] = 33;
    g_table[103] = 34;
    g_table[104] = 35;
    g_table[106] = 36;
    g_table[107] = 37;
    g_table[108] = 38;
    g_table[59] = 39;
    g_table[39] = 40;
    g_table[96] = 41;
    g_table[304] = 42;
    g_table[92] = 0x56;
    g_table[122] = 44;
    g_table[120] = 45;
    g_table[99] = 46;
    g_table[118] = 47;
    g_table[98] = 48;
    g_table[110] = 49;
    g_table[109] = 50;
    g_table[44] = 51;
    g_table[46] = 52;
    g_table[47] = 53;
    g_table[303] = 54;
    g_table[268] = 55;
    g_table[308] = 56;
    g_table[32] = 57;
    g_table[301] = 58;
    g_table[282] = 59;
    g_table[283] = 60;
    g_table[284] = 61;
    g_table[285] = 62;
    g_table[286] = 63;
    g_table[287] = 64;
    g_table[288] = 65;
    g_table[289] = 66;
    g_table[290] = 67;
    g_table[291] = 68;
    g_table[300] = 69;
    g_table[302] = 70;
    g_table[263] = 71;
    g_table[264] = 72;
    g_table[265] = 73;
    g_table[269] = 74;
    g_table[260] = 75;
    g_init = true;
    g_table[261] = 76;
    g_table[262] = 77;
    g_table[270] = 78;
    g_table[257] = 79;
    g_table[258] = 80;
    g_table[259] = 81;
    g_table[256] = 82;
    g_table[266] = 83;
    g_table[292] = 0x57;
    g_table[293] = 0x58;
    g_table[294] = 0x64;
    g_table[295] = 0x65;
    g_table[296] = 0x66;
    g_table[272] = 0x8d;
    g_table[271] = 0x9c;
    g_table[305] = 0x9d;
    g_table[267] = 0xb5;
    g_table[317] = 0xb7;
    g_table[307] = 0xb8;
    g_table[19] = 0xc5;
    g_table[278] = 0xc7;
    g_table[273] = 0xc8;
    g_table[280] = 0xc9;
    g_table[276] = 0xcb;
    g_table[275] = 0xcd;
    g_table[279] = 0xcf;
    g_table[274] = 0xd0;
    g_table[281] = 0xd1;
    g_table[277] = 0xd2;
    g_table[127] = 0xd3;
    g_table[310] = 0xdb;
    g_table[309] = 0xdc;
    g_table[319] = 0xdd;
    return g_table[index];
}
