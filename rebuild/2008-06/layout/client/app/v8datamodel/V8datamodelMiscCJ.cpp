// =============================================================================
// TwinInst_00609590.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/TwinInst_00609590.cpp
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

#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/PVInstance.h"
template class RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Controller::ControllerType (RBX::PVInstance::*)() const,
    void (RBX::PVInstance::*)(RBX::Controller::ControllerType),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Controller::ControllerType (RBX::PVInstance::*)() const,
    void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Controller::ControllerType (RBX::PVInstance::*)(),
    void (RBX::PVInstance::*)(RBX::Controller::ControllerType),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Controller::ControllerType (RBX::PVInstance::*)(),
    void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
