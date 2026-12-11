// =============================================================================
// Inferred_005ed830.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Inferred_005ed830.cpp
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

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ed830 (placeholder name for 005ed830 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
namespace Reflection
{

template<>
bool EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ed830(DescribedBase* instance, int intValue) const
{
	const EnumDesc<SurfaceType>& desc = EnumDesc<SurfaceType>::singleton();
	if (desc.isValue(intValue)) {
		this->setValue(instance, SurfaceType(intValue));
		return true;
	}
	return false;
}

}
}
