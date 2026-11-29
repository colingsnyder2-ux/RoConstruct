// =============================================================================
// ContentProvider__ContentProviderSub00562670.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderSub00562670.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: RBX::ContentProvider::sub_00562670 (placeholder name for 00562670 from the identity tier; body from assembly)
#include "util/NativeContentProvider.h"
#include <fstream>
#include <sstream>

namespace RBX
{
void ContentProvider::sub_00562670(const ContentId& id, ::RBX::RequestResult& result, std::string& filename)
{
    CachedContent* content = loadContent(id, 1, NULL);
    if (!content) {
        if (id.isHttp() && !isUrlBad(id.c_str())) {
            result = (::RBX::RequestResult)0;
            return;
        }
        result = (::RBX::RequestResult)2;
        return;
    }
    if (!registerFile(content)) {
        result = (::RBX::RequestResult)2;
        return;
    }
    filename = *content->filename;
    result = (::RBX::RequestResult)1;
}
}
