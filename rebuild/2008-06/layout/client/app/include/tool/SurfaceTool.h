// =============================================================================
// SurfaceTool.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/tool/SurfaceTool.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once

#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surface.h"

namespace RBX
{
class SurfaceTool : public MouseCommand {
    boost::shared_ptr<PartInstance> partInstance;
    Surface* surface;
    int surfaceId;
    std::string cursor;
protected:
    virtual MouseCommand* onMouseDown(const UIEvent&);
    virtual void onMouseHover(const UIEvent&);
    virtual void render3dAdorn(Adorn*);
public:
    virtual void applyToSurface(Surface*) = 0;
    SurfaceTool(Workspace*);
};
typedef char SurfaceToolSize[sizeof(SurfaceTool) == 0x48 ? 1 : -1];
}
