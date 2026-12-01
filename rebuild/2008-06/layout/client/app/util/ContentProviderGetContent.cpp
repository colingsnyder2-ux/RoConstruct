// =============================================================================
// ContentProvider__ContentProviderGetContent.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderGetContent.cpp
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
#include <G3D/format.h>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace RBX
{
std::auto_ptr<std::istream> ContentProvider::getContent(ContentId id)
{
    CachedContent* content = loadContent(id, 2, 0);
    if (!content)
        throw std::runtime_error(G3D::format("Unable to load %s", id.c_str()));
    if (content->data)
        return std::auto_ptr<std::istream>(new std::istringstream(*content->data, std::ios::in));
    return std::auto_ptr<std::istream>(new std::ifstream(content->filename->c_str(), std::ios::in | std::ios::binary));
}
}
