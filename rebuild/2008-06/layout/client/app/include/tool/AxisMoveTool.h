// =============================================================================
// AxisMoveTool.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/tool/AxisMoveTool.h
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

#include <memory>
#include <G3D/Ray.h>
#include "tool/ToolsArrow.h"
#include "util/NormalId.h"

namespace RBX
{
class MegaDragger;
class Extents;
extern char sAxisMoveTool[];

class AxisMoveTool : public Named<ArrowToolBase, sAxisMoveTool> {
    std::auto_ptr<MegaDragger> megaDragger;
    std::string cursor;
    bool dragging;
    G3D::Vector2int16 mouseDownView;
    G3D::Ray dragRay;
    int axis;
    G3D::Vector3 dragPoint;
    bool bounds(Extents&);
    bool hitHandle(const UIEvent&, G3D::Vector3&, NormalId&);
    virtual MouseCommand* onMouseDown(const UIEvent&);
    virtual void onMouseMove(const UIEvent&);
    virtual MouseCommand* onMouseUp(const UIEvent&);
    virtual void onMouseIdle(const UIEvent&);
    virtual void render2d(Adorn*);
    virtual void render3dAdorn(Adorn*);
    virtual const std::string getCursorName() const { return cursor; }
public:
    AxisMoveTool(Workspace*);
    virtual MouseCommand* isSticky() const;
};
typedef char AxisMoveToolSize[sizeof(AxisMoveTool) == 0x74 ? 1 : -1];
}
