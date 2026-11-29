// =============================================================================
// machinery__Inferred_00597bd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/templates/machinery__Inferred_00597bd0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/TextureId.h"
#include "reflection/reflection.h"
#include "util/Name.h"

namespace RBX
{
namespace Reflection
{

template<>
bool TypedPropertyDescriptor<TextureId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	TextureId value;
	if (StringConverter<TextureId>::convertToValue(text, value))
	{
		setValue(instance, value);
		return true;
	}
	return false;
}

}
}
