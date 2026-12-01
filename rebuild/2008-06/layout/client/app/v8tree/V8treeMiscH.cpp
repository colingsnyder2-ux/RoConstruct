// =============================================================================
// enumproperty__ValueGetVector3_0059b650.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__ValueGetVector3_0059b650.cpp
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

#include "util/Utilities.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "reflection/type.h"

namespace RBX
{
namespace Reflection
{

template<>
G3D::Color3 Value::get<G3D::Color3>() const
{
	if (isType<G3D::Color3>())
		return boost::any_cast<const G3D::Color3&>(value);

	Value copy(*this);
	return copy.convert<G3D::Color3>();
}

}
}

template G3D::Vector3 boost::any_cast<G3D::Vector3>(const boost::any&);
template G3D::Vector3* boost::any_cast<G3D::Vector3>(boost::any*);
