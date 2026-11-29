// =============================================================================
// ContentProvider__ContentProviderRegisterFile.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderRegisterFile.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/NativeContentProvider.h"
#include "util/ImageContent.h"
#include <sstream>

namespace RBX
{
bool ContentProvider::registerFile(CachedContent* item)
{
    CachedContent temp;
    {
        boost::mutex::scoped_lock lock(contentCacheMutex);
        temp = *item;
    }
    if (!temp.filename) {
        std::istringstream stream(*temp.data);
        ContentId hash = registerImageContent(stream, Name::getNullName());
        std::string filename = findHashFile(hash);
        if (filename.empty()) return false;
        temp.filename.reset(new std::string(filename));
        boost::mutex::scoped_lock lock(contentCacheMutex);
        *item = temp;
    }
    return true;
}
}
