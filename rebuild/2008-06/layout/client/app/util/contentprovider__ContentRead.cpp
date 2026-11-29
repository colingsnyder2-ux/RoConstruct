// =============================================================================
// contentprovider__ContentRead.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/contentprovider__ContentRead.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/ContentRequest.h"
#include "util/StandardOut.h"
#include <sstream>

namespace RBX
{
void readContent(RequestCallback callback, RequestResult result, boost::shared_ptr<const std::string> text)
{
    try {
        std::istringstream input(*text);
        callback(result, input);
    } catch (std::exception& error) {
        StandardOut::singleton()->print(MESSAGE_ERROR, "ContentProvider callback exception: %s", error.what());
    }
}
}
