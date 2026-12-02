// =============================================================================
// V8datamodelMiscY.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscY.cpp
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

#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"

namespace RBX {
bool PartInstance::lockedInPlace() const
{
    bool above = false, below = false;
    const Primitive* p = &primitive;
    Joint* joint = p->getFirstJoint();
    while (joint) {
        Edge* edge = joint;
        int type;
        if ((edge->getEdgeType() == Edge::JOINT &&
             ((type = joint->getJointType()) == Joint::WELD_JOINT || type == Joint::SNAP_JOINT)) ||
            (edge->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT)) {
            NormalId normal = p == edge->getPrimitive(0)
                ? Matrix3ToNormalId(joint->getJointCoord(0).rotation)
                : normalIdOpposite(Matrix3ToNormalId(joint->getJointCoord(1).rotation));
            if (normal == NORM_Y) above = true;
            else if (normal == NORM_Y_NEG) below = true;
        }
        joint = p->getNextJoint(joint);
    }
    return above && below;
}
}

#include <intrin.h>
#include <string>
#include <exception>

#pragma intrinsic(_AddressOfReturnAddress)

// INFERRED: The ABI checker requires this to be declared __thiscall with no stack
// arguments (ret 0). The body still reads a bool at [ebp+8] and a visitor pointer
// at [ebp+0xc], which are the caller's outgoing dwords just above the return address.
// They are reached through _AddressOfReturnAddress so the declared signature stays as
// required.
// INFERRED: The visitor's vtable slot 0 is called with (adjusted_this, flag). The
// adjusted pointer is this - 0x1a0, or null when this is null.
// INFERRED: The body sits in a try block (EH state 0) with a catch(std::exception&)
// handler.

struct Instance;

struct Visitor {
    virtual void visit(Instance* inst, bool flag) = 0;
};

struct Self;

extern "C" void __fastcall fn_0059a350(Self* self, int unusedEdx)
{
    char* ret = reinterpret_cast<char*>(_AddressOfReturnAddress());
    bool flag = *reinterpret_cast<bool*>(ret + 4);
    Visitor* visitor = *reinterpret_cast<Visitor**>(ret + 8);

    Instance* inst = 0;
    if (self)
        inst = reinterpret_cast<Instance*>(reinterpret_cast<char*>(self) - 0x1a0);

    try {
        visitor->visit(inst, flag);
    }
    catch (std::exception& e) {
        std::string msg(e.what());
        // INFERRED: the original logs msg here via helpers not shown in the listing.
    }
}
