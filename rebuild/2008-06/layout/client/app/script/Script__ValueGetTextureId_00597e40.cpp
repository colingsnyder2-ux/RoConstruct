// =============================================================================
// Script__ValueGetTextureId_00597e40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/script/Script__ValueGetTextureId_00597e40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/type.h"
#include "util/TextureId.h"
#include <boost/any.hpp>

namespace RBX { namespace Reflection {
template<class T> T Value::get() const
{
	if (isType<T>()) return boost::any_cast<const T&>(value);
	Value copy(*this);
	return copy.convert<T>();
}
template TextureId Value::get<TextureId>() const;
}}
