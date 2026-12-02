// =============================================================================
// NullTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/NullTool.cpp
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

// Inactive recovery. Render predicate ABI and ClickDetector query remain unproven.
#include "tool/NullTool.h"
#include "v8datamodel/UserController.h"
#include "Network/Players.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX {
char sNewNullTool[] = "NewNullTool";
NewNullTool::NewNullTool(Workspace* workspace)
    : Base(workspace), cursor("ArrowCursor"), hasWaypoint(false) {}
NewNullTool::~NewNullTool() {}
MouseCommand* NewNullTool::onMouseUp(const UIEvent&)
{
    releaseCapture();
    return this;
}
bool NewNullTool::isLocalHeadHidden() const
{
    ModelInstance* character = Network::Players::findLocalCharacter(workspace);
    if (character) {
        Humanoid* humanoid = Humanoid::modelIsCharacter(character);
        if (humanoid) {
            PartInstance* head = humanoid->getHead();
            if (head && head->getAlphaModifier() == 0.0f) return true;
        }
    }
    return false;
}

// Original 00629b20 is a cdecl ClickDetector query. Its C++ symbol is unproven.
// This inactive declaration preserves its typed ABI without inventing a class layout.
bool queryClickDetectors(PartInstance*, float, bool);
void NewNullTool::onMouseIdle(const UIEvent& event)
{
    PartInstance* part = getUnlockedPartByLocalCharacter(event, waypoint);
    bool clickable = queryClickDetectors(part, distanceFromCharacter(waypoint), false);
    if (part) {
        if (clickable) { cursor = "DragCursor"; return; }
        if (characterCanReach(waypoint) && !isLocalHeadHidden()) {
            cursor = "ArrowCursor";
            return;
        }
    }
    cursor = "ArrowFarCursor";
}
void NewNullTool::onMouseHover(const UIEvent& event)
{
    PartInstance* part = getUnlockedPartByLocalCharacter(event, waypoint);
    bool clickable = queryClickDetectors(part, distanceFromCharacter(waypoint), false);
    if (part) {
        if (clickable) { cursor = "DragCursor"; hasWaypoint = false; return; }
        if (characterCanReach(waypoint) && !isLocalHeadHidden()) {
            cursor = "ArrowCursor";
            hasWaypoint = true;
            return;
        }
    }
    cursor = "ArrowFarCursor";
    hasWaypoint = false;
}
MouseCommand* NewNullTool::onMouseDown(const UIEvent& event)
{
    G3D::Vector3 point;
    PartInstance* part = getUnlockedPartByLocalCharacter(event, point);
    if (queryClickDetectors(part, distanceFromCharacter(point), true)) return this;
    if (part && characterCanReach(point) && !isLocalHeadHidden()) {
            ModelInstance* character = Network::Players::findLocalCharacter(workspace);
            if (character && !character->contains(part)) {
                if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
                    humanoid->moveTo(point, part);
            }
    }
    return this;
}
void NewNullTool::render3dAdorn(Adorn* adorn)
{
    if (hasWaypoint) {
        ControllerService* service = ServiceProvider::find<ControllerService>(workspace);
        if (service) {
            MovementKeys keys;
            service->getHardwareDevice()->getMovementKeys(keys);
            if (!keys.any()) Humanoid::renderWaypoint(adorn, waypoint);
        }
    }
}
template<> const Name& Named<MouseCommand, sNewNullTool>::name()
{
    static const Name& value = Name::declare(sNewNullTool, -1);
    return value;
}
template<> const Name& Named<MouseCommand, sNewNullTool>::getName() const
{
    return Name::declare<sNewNullTool>();
}
}

#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX {
char sNullTool[] = "NullTool";
NullTool::NullTool(Workspace* workspace) : Named<MouseCommand, sNullTool>(workspace) {}
NullTool::~NullTool() {}

const std::string NullTool::getCursorName() const { return "ArrowFarCursor"; }
MouseCommand* NullTool::isSticky() const { return new NullTool(workspace); }
MouseCommand* NullTool::onMouseUp(const UIEvent&)
{
    releaseCapture();
    return this;
}

template<> const Name& Named<MouseCommand, sNullTool>::getName() const
{
    return NativeToolName<NullTool>::get();
}
template<> MouseCommand* TToolVerb<NullTool, RunStateVerb>::newMouseCommand()
{
    return new NullTool(dataModel->getWorkspace());
}
}

#include <new>

// INFERRED: scalar deleting destructor of a class derived from HUMAN::HumanoidState
// with two vtable pointers (offsets 0 and 4); operator delete is ??3@YAXPAX@Z.
// The base destructor takes only ecx (this), so it is declared with a single
// __fastcall parameter. This keeps the compiler from zeroing edx before the call.
extern "C" void __fastcall fn_00615780(void* self);

// INFERRED: unknown vtable globals, referenced by address only
extern "C" char g_00843bd4[];
extern "C" char g_00843bbc[];

struct Obj666da0
{
    const void* table0;
    const void* table1;
};

extern "C" Obj666da0* __fastcall fn_00618130(Obj666da0* self, int unusedEdx, unsigned int flags)
{
    self->table0 = g_00843bd4;
    self->table1 = g_00843bbc;
    fn_00615780(self);
    if (flags & 1)
        ::operator delete(self);
    return self;
}
