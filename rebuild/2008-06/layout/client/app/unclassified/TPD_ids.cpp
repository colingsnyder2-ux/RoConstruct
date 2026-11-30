// =============================================================================
// TypedPropertyDescriptor__TPD_ids.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/TypedPropertyDescriptor__TPD_ids.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/TextureId.h"
#include "util/ContentProvider.h"
#include "reflection/reflection.h"
#include "util/Name.h"

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<TextureId>::getVariant(const DescribedBase* instance, Value& value) const
{
	value = getset->getValue(instance);
}

template<>
void TypedPropertyDescriptor<ContentId>::getVariant(const DescribedBase* instance, Value& value) const
{
	value = getset->getValue(instance);
}

template<>
void TypedPropertyDescriptor<ContentId>::setVariant(DescribedBase* instance, const Value& value) const
{
	getset->setValue(instance, value.get<ContentId>());
}

}
}
