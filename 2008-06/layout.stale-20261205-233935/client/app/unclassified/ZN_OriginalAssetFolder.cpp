// =============================================================================
// ZN_OriginalAssetFolder.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ZN_OriginalAssetFolder.cpp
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

#include <string>
#include <boost/thread/once.hpp>
namespace RBX { namespace LDraw2Lua {
extern boost::once_flag assetFolderOnce;   // 00973fe4
extern std::string assetFolder;            // 009740f0
void initializeAssetFolder();              // 0055c3e0
} }
namespace LDraw2Lua
{
std::string originalAssetFolder()
{
    boost::call_once(RBX::LDraw2Lua::initializeAssetFolder, RBX::LDraw2Lua::assetFolderOnce);
    return RBX::LDraw2Lua::assetFolder;
}
}
