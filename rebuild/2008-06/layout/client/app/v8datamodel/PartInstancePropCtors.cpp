// =============================================================================
// PartInstancePropCtors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/PartInstancePropCtors.cpp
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

#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	Reflection::EnumPropDescriptor<PartInstance, Part::PartType>* forcePartTypeProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, Part::PartType>(
			"Shape", "Part", &PartInstance::getPartType, &PartInstance::setPartTypeUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>* forceFormFactorProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>(
			"formFactor", "Part", &PartInstance::getFormFactor, &PartInstance::setFormFactorUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>* forceCFrameProp()
	{
		return new Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>(
			"CFrame", "Data", &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame, Reflection::PropertyDescriptor::STANDARD);
	}
}
