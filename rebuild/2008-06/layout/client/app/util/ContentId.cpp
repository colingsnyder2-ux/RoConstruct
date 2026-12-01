// =============================================================================
// ContentProvider__ContentIdAssetsPath.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentIdAssetsPath.cpp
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

// INFERRED: out-of-line placement from the binary (addresses beside fromAssets 0055bd80 in the ContentId unit).
#define isAsset isAsset() const; bool unitInlineIsAsset
#define isHttp isHttp() const; bool unitInlineIsHttp
#include "util/NativeContentProvider.h"
#undef isAsset
#undef isHttp

namespace RBX
{
bool ContentId::isAsset() const {
 return id.substr(0, 11) == "rbxasset://";
}

bool ContentId::isHttp() const {
 return id.substr(0, 4) == "http";
}

ContentId ContentId::fromAssets(const std::string& filePath) {
 return fromAssets(filePath.c_str());
}
}
