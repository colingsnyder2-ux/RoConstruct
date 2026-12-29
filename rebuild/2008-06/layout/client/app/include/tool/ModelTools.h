// ModelTools.h
// Declares AnchorTool, LockTool.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once

#include "v8datamodel/MouseCommand.h"

namespace RBX {
class ModelTool : public MouseCommand {
protected:
    boost::shared_ptr<Instance> target;
    virtual void onMouseHover(const UIEvent&);
    // 0063dda0: IRenderable slot 3 of the ModelTool / AnchorTool / LockTool IRenderable vtables 0084a2c4 / 00839760 /
    // 008397d8 (shouldRender2d, shouldRender3dAdorn, render2d, then this body before render3dSelect).
    virtual void render3dAdorn(Adorn*);
public:
    ModelTool(Workspace*);
};
typedef char ModelToolSize[sizeof(ModelTool) == 0x24 ? 1 : -1];
}

namespace RBX {
extern char sAnchorTool[];
extern char sLockTool[];
class AnchorTool : public Named<ModelTool, sAnchorTool> {
    bool anchored;
    virtual const std::string getCursorName() const;
    virtual void onMouseHover(const UIEvent&);
    virtual MouseCommand* onMouseDown(const UIEvent&);
    // 005c72e0 (`mov eax, ecx; ret 4`): vftable slot 8 of AnchorTool 0083977c and of LockTool (ModelTool's own vftable
    // 0084a2e4 keeps MouseCommand::onMouseUp 005a0140); the 2007 openrbx tool/ToolsSurface.h has this inline override.
    virtual MouseCommand* onMouseUp(const UIEvent&) { return this; }
public:
    AnchorTool(Workspace* workspace) : Named<ModelTool, sAnchorTool>(workspace), anchored(false) {}
};
class LockTool : public Named<ModelTool, sLockTool> {
    virtual const std::string getCursorName() const;
    virtual MouseCommand* onMouseDown(const UIEvent&);
    // 005c72e0 (shared with AnchorTool, slot 8 of the LockTool vftable; openrbx tool/ToolsSurface.h inline override).
    virtual MouseCommand* onMouseUp(const UIEvent&) { return this; }
public:
    LockTool(Workspace* workspace) : Named<ModelTool, sLockTool>(workspace) {}
};
typedef char AnchorToolSize[sizeof(AnchorTool) == 0x28 ? 1 : -1];
typedef char LockToolSize[sizeof(LockTool) == 0x24 ? 1 : -1];
}
