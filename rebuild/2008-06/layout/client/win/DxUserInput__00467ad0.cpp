// =============================================================================
// DxUserInput__00467ad0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/DxUserInput__00467ad0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
