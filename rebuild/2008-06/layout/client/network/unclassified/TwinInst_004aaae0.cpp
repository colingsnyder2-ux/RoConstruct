// =============================================================================
// TwinInst_004aaae0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/unclassified/TwinInst_004aaae0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Network/NetworkSettings.h"
template class RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>;
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)() const,
    void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)() const,
    void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)(),
    void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)(),
    void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
