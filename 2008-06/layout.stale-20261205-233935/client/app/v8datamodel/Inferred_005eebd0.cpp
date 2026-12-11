// =============================================================================
// Inferred_005eebd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Inferred_005eebd0.cpp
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

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005eebd0 (placeholder name for 005eebd0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "CRenderSettings.h"
#include "v8datamodel/GameSettings.h"

namespace RBX
{
namespace Reflection
{

template<>
std::string EnumPropDescriptor<GameSettings, CRenderSettings::AASamples>::sub_005eebd0(const DescribedBase* instance) const
{
	CRenderSettings::AASamples value = CRenderSettings::AASamples(0);
	value = this->getValue(instance);
	const EnumDesc<CRenderSettings::AASamples>& desc = EnumDesc<CRenderSettings::AASamples>::singleton();
	return desc.convertToString(value);
}

}
}
