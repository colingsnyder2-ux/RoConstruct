// =============================================================================
// NetworkMiscI.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMiscI.cpp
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

// 004aaae0: explicit instantiation of the class the body at 004aaae0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Network/NetworkSettings.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>;
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);

namespace RBX {

// INFERRED: base type owning a heap buffer at +0x18
struct PropBase {
    char pad[0x14];
    char* owned;
    virtual void f() {}
    virtual ~PropBase() {
        delete owned;
    }
};

// INFERRED: derived type; its vptr is reset to the base vtable after the base body
struct PropTest3 : public PropBase {
    virtual ~PropTest3() {}
};

static PropTest3 prop_Test3;

}
