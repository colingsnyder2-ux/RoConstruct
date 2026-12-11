// =============================================================================
// ContentProvider__ContentProviderRequestContentString.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderRequestContentString.cpp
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

#include "util/NativeContentProvider.h"
#include <boost/iostreams/copy.hpp>
#include <fstream>
#include <sstream>

namespace RBX
{
boost::shared_ptr<const std::string> ContentProvider::requestContentString(ContentId id) {
    CachedContent* content = loadContent(id, 1, NULL);
    if (!content)
        return boost::shared_ptr<const std::string>();

    boost::mutex::scoped_lock lock(contentCacheMutex);
    if (!content->data) {
        std::ifstream stream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary);
        std::ostringstream data;
        boost::iostreams::copy(stream, data);
        content->data.reset(new std::string(data.str()));
    }
    return content->data;
}
}
