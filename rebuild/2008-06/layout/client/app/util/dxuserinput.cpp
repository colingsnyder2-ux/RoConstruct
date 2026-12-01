// =============================================================================
// AutoRecover_0046a010.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/AutoRecover_0046a010.cpp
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

#include "util/Rect.h"

// INFERRED: Rect lives in namespace RBX and has a (min, max) Vector2 constructor;
// the header was not visible, so this is a guess. Its two corners are read back
// through a pointer cast so no member names have to be guessed.
// INFERRED: the constant at 0x819bac is taken to be 0.5f (half-extent scale).
// INFERRED: argument roles, from the disassembly:
//   a1 = delta added to the point before clamping
//   a2 = accumulated offset, advanced by the amount clamping moved the point
//   a3 = point, moved by f times that amount
//   a4 = size scale
extern "C" void fn_0046a010(G3D::Vector2* a1, G3D::Vector2* a2, G3D::Vector2* a3,
                            const G3D::Vector2* a4, int margin, float f)
{
    const float kx = a4->x * 0.5f;
    const float ky = 0.5f * a4->y;
    const float m = (float)margin;

    RBX::Rect r(G3D::Vector2(m - kx, m - ky), G3D::Vector2(kx - m, ky - m));

    G3D::Vector2 pos(a3->x, a3->y);
    RBX::Rect other(pos, pos);
    r.unionWith(other);

    // INFERRED: the Rect is laid out as { Vector2 min; Vector2 max; }
    const G3D::Vector2* corners = reinterpret_cast<const G3D::Vector2*>(&r);

    G3D::Vector2 v(a1->x + pos.x, a1->y + pos.y);
    pos = v.clamp(corners[0], corners[1]);

    float dx = v.x - pos.x;
    float dy = v.y - pos.y;

    a3->x = pos.x + dx * f;
    a3->y = pos.y + dy * f;

    a2->x += dx;
    a2->y += dy;
}
