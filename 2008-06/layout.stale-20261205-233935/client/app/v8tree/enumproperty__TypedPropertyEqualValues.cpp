// =============================================================================
// enumproperty__TypedPropertyEqualValues.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__TypedPropertyEqualValues.cpp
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

#include "util/TextureId.h"
#include "reflection/property.h"
#include "G3D/Vector3.h"
#include "G3D/CoordinateFrame.h"
#include <string>

namespace RBX
{
namespace Reflection
{

template<>
inline bool TypedPropertyDescriptor<std::string>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template<>
inline bool TypedPropertyDescriptor<TextureId>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template<>
inline bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template<>
inline bool TypedPropertyDescriptor<G3D::Vector3>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template class TypedPropertyDescriptor<std::string>;
template class TypedPropertyDescriptor<TextureId>;
template class TypedPropertyDescriptor<G3D::CoordinateFrame>;
template class TypedPropertyDescriptor<G3D::Vector3>;

}
}
