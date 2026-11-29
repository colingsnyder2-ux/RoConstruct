// =============================================================================
// Classes.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Classes.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/Metadata.h"

namespace RBX
{
namespace Reflection
{
namespace Metadata
{
void Classes::addClass(const RBX::Reflection::ClassDescriptor& descriptor)
{
    Instance* existing;
    {
        const std::string& key = descriptor.name.name;
        existing = findFirstChildByName(key);
    }
    if (existing) {
        static_cast<Item*>(existing)->unknown_130 = false;
        return;
    }

    boost::shared_ptr<Class> c = Creatable<Instance>::create<Class>();
    c.get()->setName(descriptor.name.name);
    c.get()->unknown_130 = false;
    c.get()->setParent(this);
}
}
}
}

namespace RBX
{
namespace Reflection
{
namespace Metadata
{
RBX::Reflection::Metadata::Class* Classes::lookup(const RBX::Reflection::ClassDescriptor& descriptor, bool recursive) const
{
    Instance* result = findFirstChildByName(descriptor.name.toString());
    if (result)
        return static_cast<Class*>(result);

    if (recursive && descriptor.getBase())
        return lookup(*descriptor.getBase(), true);

    return 0;
}
}
}
}
