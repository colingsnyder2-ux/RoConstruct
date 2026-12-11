// =============================================================================
// UserInputBase__UserInputBaseCursor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UserInputBase__UserInputBaseCursor.cpp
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

#include "util/UserInputBase.h"
#include "AppDraw/Textures.h"

namespace RBX
{
void UserInputBase::init(Adorn* adorn)
{
    setCursorId(adorn, TextureId(ContentId::fromAssets("Textures\\ArrowCursor.png")));
}

G3D::ReferenceCountedPointer<TextureProxyBase> UserInputBase::getGameCursor(Adorn* adorn)
{
    if (!currentCursor.notNull())
    {
        currentCursor = Textures::getTextureProxy(adorn, currentCursorId);
        if (!currentCursor.notNull())
            currentCursor = Textures::getTextureProxy(adorn, ContentId::fromAssets("Textures\\ArrowCursor.png"));
    }
    return currentCursor;
}

void UserInputBase::setCursorId(Adorn*, const TextureId& id)
{
    if (currentCursorId != id)
    {
        currentCursorId = id;
        currentCursor = NULL;
    }
}

#pragma float_control(precise, off, push)
void UserInputBase::renderGameCursor(Adorn* adorn)
{
    G3D::ReferenceCountedPointer<TextureProxyBase> texture = getGameCursor(adorn);
    if (texture.notNull())
    {
        G3D::Rect2D rect = adorn->getTextureSize(texture);
        rect = (rect - rect.center()) + getCursorPosition();
        adorn->setTexture(0, texture);
        adorn->rect2d(rect, G3D::Color4(1, 1, 1, 1));
        adorn->setTexture(0, G3D::ReferenceCountedPointer<TextureProxyBase>());
    }
}
#pragma float_control(pop)
}
