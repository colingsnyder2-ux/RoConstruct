// =============================================================================
// ToolsSurface__ModelToolActions.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsSurface__ModelToolActions.cpp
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

#include "tool/ModelTools.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"
#include "util/Sound.h"

namespace RBX
{
const std::string AnchorTool::getCursorName() const
{
    if (target) {
        if (anchored) return "UnAnchorCursor";
        return "AnchorCursor";
    }
    return "AnchorCursor";
}

const std::string LockTool::getCursorName() const
{
    if (target) {
        bool locked = PartInstance::getLocked(target.get());
        if (locked) return "UnlockCursor";
        return "LockCursor";
    }
    return "LockCursor";
}

MouseCommand* LockTool::onMouseDown(const UIEvent&)
{
    if (target) {
        bool value = PartInstance::getLocked(target.get());
        PartInstance::setLocked(target.get(), !value);
        ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(PING_SOUND);
    }
    return this;
}
}
