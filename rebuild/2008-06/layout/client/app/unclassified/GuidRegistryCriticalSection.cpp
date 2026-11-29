// =============================================================================
// GuidRegistryCriticalSection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/GuidRegistryCriticalSection.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>
#include <boost/thread/exceptions.hpp>

namespace RBX
{
void* newGuidRegistryCriticalSection()
{
    try {
        CRITICAL_SECTION* section = new CRITICAL_SECTION;
        if (section == 0) throw boost::thread_resource_error();
        InitializeCriticalSection(section);
        return section;
    } catch (...) {
        throw boost::thread_resource_error();
    }
}
}
