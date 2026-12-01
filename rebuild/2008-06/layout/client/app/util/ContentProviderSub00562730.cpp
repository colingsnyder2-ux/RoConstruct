// =============================================================================
// ContentProvider__ContentProviderSub00562730.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderSub00562730.cpp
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

// INFERRED: RBX::ContentProvider::sub_00562730 (placeholder name for 00562730 from the identity tier; body from assembly)
#include "util/NativeContentProvider.h"
#include <fstream>
#include <sstream>

namespace RBX
{
// INFERRED: 0055f4f0 is an out-of-line stream copy helper (istream, ostream, chunk size); a boost iostreams copy, not recovered here
void __cdecl copyStream(std::istream& in, std::ostream& out, int chunk);

boost::shared_ptr<const std::string> ContentProvider::sub_00562730(const ContentId& id)
{
    CachedContent* content = loadContent(id, 1, NULL);
    if (!content)
        return boost::shared_ptr<const std::string>();
    boost::mutex::scoped_lock lock(contentCacheMutex);
    if (!content->data) {
        std::ifstream file(content->filename->c_str(), std::ios::in | std::ios::binary, _SH_DENYNO);
        std::ostringstream data(std::ios::out);
        copyStream(file, data, 0x1000);
        content->data.reset(new std::string(data.str()));
    }
    return content->data;
}
}
