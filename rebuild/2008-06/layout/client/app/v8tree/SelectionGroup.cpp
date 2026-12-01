// =============================================================================
// Instance__SelectionGroup.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__SelectionGroup.cpp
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

#include "SelectionGroup.h"
#include "v8tree/Instance.h"
#include <algorithm>

namespace RBX
{
void SelectionGroup::add(Instance* instance)
{
    const Reflection::ClassDescriptor* key = &instance->getDescriptor();
    (*this)[key].push_back(shared_from(instance));
}

void SelectionGroup::remove(Instance* instance)
{
    const Reflection::ClassDescriptor* key = &instance->getDescriptor();
    iterator found = find(key);
    if (found != end()) {
        std::vector<boost::shared_ptr<Instance> >::iterator current =
            std::find(found->second.begin(), found->second.end(), shared_from(instance));
        if (current != found->second.end()) found->second.erase(current);
    }
}
}
