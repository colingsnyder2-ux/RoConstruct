// =============================================================================
// Y1_PartInstanceGetset.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Y1_PartInstanceGetset.cpp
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
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"

namespace RBX { namespace Reflection {
	typedef bool (PartInstance::*Y1B)() const;
	template std::auto_ptr<PropDescriptor<PartInstance, Part::PartType>::GetSet>
		PropDescriptor<PartInstance, Part::PartType>::getset<Part::PartType (PartInstance::*)() const, void (PartInstance::*)(Part::PartType)>(
			Part::PartType (PartInstance::*)() const, void (PartInstance::*)(Part::PartType));
	template std::auto_ptr<PropDescriptor<PartInstance, PartInstance::FormFactor>::GetSet>
		PropDescriptor<PartInstance, PartInstance::FormFactor>::getset<PartInstance::FormFactor (PartInstance::*)() const, void (PartInstance::*)(PartInstance::FormFactor)>(
			PartInstance::FormFactor (PartInstance::*)() const, void (PartInstance::*)(PartInstance::FormFactor));
	template std::auto_ptr<PropDescriptor<PartInstance, G3D::CoordinateFrame>::GetSet>
		PropDescriptor<PartInstance, G3D::CoordinateFrame>::getset<const G3D::CoordinateFrame& (PartInstance::*)() const, void (PartInstance::*)(const G3D::CoordinateFrame&)>(
			const G3D::CoordinateFrame& (PartInstance::*)() const, void (PartInstance::*)(const G3D::CoordinateFrame&));
} }
