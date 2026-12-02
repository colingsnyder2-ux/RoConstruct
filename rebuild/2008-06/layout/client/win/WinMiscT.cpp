// =============================================================================
// WinMiscT.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/WinMiscT.cpp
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

// draft: 00467ad0 getCenteredPosition - smallest function first (116 bytes)
// inherits real RBX::DxUserInput from native headers

#include "util/DxUserInput.h"

namespace RBX
{

G3D::Vector2 DxUserInput::getCenteredPosition()
{
    mutex.Lock();
    RECT rect;
    this->window->GetClientRect(&rect);
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    G3D::Vector2 result(
        (float)(width * 0.5f) + lastPosition.x,
        (float)(height * 0.5f) + lastPosition.y
    );
    mutex.Unlock();
    return result;
}

} // namespace RBX


extern "C" void fn_004692f0(const G3D::Vector2* a, G3D::Vector2* b, G3D::Vector2* c)
{
    // INFERRED: arg roles from stack slots esp+4, esp+8, esp+0xc
    const G3D::Vector2& z = G3D::Vector2::zero();
    b->x = z.x;
    b->y = z.y;
    c->x = a->x + c->x;
    c->y = a->y + c->y;
}
