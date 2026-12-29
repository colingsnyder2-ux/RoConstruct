// ShootTools.h
// Declares RocketTool, SlingshotTool.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once

#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/PartInstance.h"
#include "util/PV.h"

namespace RBX {
class ShootTool : public MouseCommand {
    boost::shared_ptr<PartInstance> projectile;
    bool enabled;
    int delay;
    int remaining;
    void shoot(const UIEvent&);
protected:
    virtual MouseCommand* onMouseDown(const UIEvent&);
    virtual void onMouseIdle(const UIEvent&);
    virtual void onMouseMove(const UIEvent&);
    virtual MouseCommand* onMouseUp(const UIEvent&);
    virtual const std::string getCursorName() const;
    virtual boost::shared_ptr<PartInstance> createProjectile() = 0;
    virtual PV launch(const UIEvent&, const G3D::CoordinateFrame&) = 0;
    virtual int getShootSound() = 0;
public:
    __declspec(noinline) ShootTool(Workspace*, bool, int);
};
typedef char ShootToolSize[sizeof(ShootTool) == 0x30 ? 1 : -1];
}

namespace RBX {
extern char sRocketTool[];
extern char sSlingshotTool[];

class RocketTool : public Named<ShootTool, sRocketTool> {
    virtual boost::shared_ptr<PartInstance> createProjectile();
    virtual PV launch(const UIEvent&, const G3D::CoordinateFrame&);
    virtual int getShootSound();
public:
    RocketTool(Workspace* workspace) : Named<ShootTool, sRocketTool>(workspace, false, 90) {}
    virtual MouseCommand* isSticky() const;
};
typedef char RocketToolSize[sizeof(RocketTool) == 0x30 ? 1 : -1];

class SlingshotTool : public Named<ShootTool, sSlingshotTool> {
    virtual boost::shared_ptr<PartInstance> createProjectile();
    virtual PV launch(const UIEvent&, const G3D::CoordinateFrame&);
    virtual int getShootSound();
public:
    SlingshotTool(Workspace* workspace) : Named<ShootTool, sSlingshotTool>(workspace, true, 5) {}
    virtual MouseCommand* isSticky() const;
};
typedef char SlingshotToolSize[sizeof(SlingshotTool) == 0x30 ? 1 : -1];
}
