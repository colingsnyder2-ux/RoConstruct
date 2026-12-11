// =============================================================================
// AutoRecover_006843f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006843f0.cpp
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

// INFERRED: font layout from offsets only: char widths at +0, cell size at +0x200/+0x204
struct FontObj {
    int widths[128];
    int cellW;
    int cellH;
};

// INFERRED: arg meanings guessed from the disassembly
extern "C" void __fastcall fn_006843f0(FontObj* self, int unusedEdx,
    float* out, const std::string* text, double x, double y,
    double scaleW, double scaleH, int mono, float* quads)
{
    double sx = scaleW / self->cellW;
    double sy = scaleH / self->cellH;
    float v = (float)(self->widths[0x4D] * 0.5f * sy);
    unsigned n = (unsigned)text->size();
    for (unsigned i = 0; i < n; i++) {
        unsigned char c = (*text)[i] & 0x7f;
        if (c != 0x20) {
            int row = c >> 4;
            int col = c & 0xf;
            double xx = x;
            if (!mono)
                xx = x * (self->cellW - self->widths[c]) * sx;
            quads[0] = (float)(self->cellW * col);
            quads[1] = (float)(self->cellH * row + 1);
            quads[2] = (float)xx;
            quads[3] = (float)(xx + sx);
            quads[4] = (float)(self->cellW * (col + 1) - 1);
            quads[5] = (float)(self->cellH * (row + 1) - 2);
            quads[6] = v;
            quads += 16;
        }
        if (!mono)
            x += self->widths[c] * sx;
        else
            x += sx;
    }
    out[0] = (float)x;
    out[1] = (float)y;
}
