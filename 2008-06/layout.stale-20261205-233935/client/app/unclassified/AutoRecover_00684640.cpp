// =============================================================================
// AutoRecover_00684640.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00684640.cpp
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

#include <string>

// INFERRED: constants at 0x82d038 and 0x84e800 unknown; placeholders.
extern const double kScale;
extern const double kFixedScale;

// INFERRED: layout from offsets only; self+0 is a 128-entry int width table,
// 0x134 fixed width, 0x200 baseW, 0x204 baseH.
extern "C" void __fastcall fn_00684640(char* self, int unusedEdx, float* out,
                                       std::string* str, double scale, int fixedWidth)
{
    int baseW = *(int*)(self + 0x200);
    int baseH = *(int*)(self + 0x204);
    double s = scale * kScale;
    double ratio = (double)baseW / ((double)baseW * s / baseH);
    double total = 0.0;
    int n = (int)str->size();

    if (!fixedWidth) {
        for (int i = 0; i < n; ++i)
            total += (double)((int*)self)[(*str)[i] & 0x7f] * ratio;
        out[0] = (float)total;
        out[1] = (float)s;
    } else {
        int w = *(int*)(self + 0x134) * n;
        out[0] = (float)(ratio * (double)w * kFixedScale);
        out[1] = (float)s;
    }
}
