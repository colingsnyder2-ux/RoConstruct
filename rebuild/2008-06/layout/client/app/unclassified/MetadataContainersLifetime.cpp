// =============================================================================
// MetadataContainersLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/MetadataContainersLifetime.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/Metadata.h"
namespace RBX { namespace Reflection { namespace Metadata {

Members::Members() {}
bool Members::askAddChild(const Instance* child) const
{
    return dynamic_cast<const Member*>(child) != NULL;
}
Member::Member() {}
Member::~Member() {}
Properties::Properties() {}
Properties::~Properties() {}
Functions::Functions() {}
Functions::~Functions() {}
Events::Events() {}
Events::~Events() {}
typedef char ItemSize[sizeof(Item) == 0x150 ? 1 : -1];
typedef char MemberSize[sizeof(Member) == 0x150 ? 1 : -1];
typedef char PropertiesSize[sizeof(Properties) == 0x130 ? 1 : -1];
typedef char FunctionsSize[sizeof(Functions) == 0x130 ? 1 : -1];
typedef char EventsSize[sizeof(Events) == 0x130 ? 1 : -1];
}}}
