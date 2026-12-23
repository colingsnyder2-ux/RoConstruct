// =============================================================================
// JointReflection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/JointReflection.cpp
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

#include "v8datamodel/JointInstance.h"

namespace R = RBX::Reflection;

template std::auto_ptr<R::TypedPropertyDescriptor<RBX::PartInstance*>::GetSet>
R::PropDescriptor<RBX::JointInstance, RBX::PartInstance*>::getset(
	RBX::PartInstance* (RBX::JointInstance::*)() const, void (RBX::JointInstance::*)(RBX::PartInstance*));
template std::auto_ptr<R::TypedPropertyDescriptor<G3D::CoordinateFrame>::GetSet>
R::PropDescriptor<RBX::JointInstance, G3D::CoordinateFrame>::getset(
	const G3D::CoordinateFrame& (RBX::JointInstance::*)() const, void (RBX::JointInstance::*)(const G3D::CoordinateFrame&));
template std::auto_ptr<R::TypedPropertyDescriptor<float>::GetSet>
R::PropDescriptor<RBX::Motor, float>::getset(float (RBX::Motor::*)() const, void (RBX::Motor::*)(float));

template R::RefPropDescriptor<RBX::JointInstance, RBX::PartInstance>::RefPropDescriptor(const char*, const char*,
	RBX::PartInstance* (RBX::JointInstance::*)() const, void (RBX::JointInstance::*)(RBX::PartInstance*),
	R::PropertyDescriptor::Functionality);
