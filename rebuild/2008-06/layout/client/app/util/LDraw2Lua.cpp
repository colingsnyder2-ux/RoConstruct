// =============================================================================
// LDraw2Lua.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/LDraw2Lua.cpp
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

#include <shlobj.h>
#include <string>
#include <boost/thread/once.hpp>
#include <memory>
#include "util/StandardOut.h"
#include "util/LDrawMapRoot.h"

namespace RBX { namespace LDraw2Lua {
std::auto_ptr<LDraw2RobloxMapRoot> currentMap;
boost::once_flag assetFolderOnce = BOOST_ONCE_INIT;
std::string assetFolder;

void initializeAssetFolder()
{
    char path[MAX_PATH];
    if (SHGetFolderPathAndSubDirA(NULL, CSIDL_COMMON_APPDATA, NULL, 0, "Roblox\\content\\", path) == S_OK)
        assetFolder = path;
    else
        StandardOut::singleton()->print(MESSAGE_WARNING, "Failed to get asset folder from registry");
}
} }

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::auto_ptr<RBX::LDraw2Lua::LDraw2RobloxMapRoot>;

namespace RBX { namespace LDraw2Lua {
extern boost::once_flag assetFolderOnce;
extern std::string assetFolder;
void initializeAssetFolder();

std::string originalAssetFolder()
{
    boost::call_once(&initializeAssetFolder, assetFolderOnce);
    return assetFolder;
}

std::string resolveMapPath(const char* path)
{
    typedef std::string (__cdecl *Append)(const std::string&, const char*);
    Append append = &std::operator+<char, std::char_traits<char>, std::allocator<char> >;
    return static_cast<const std::string&>(append(originalAssetFolder(), path));
}
} }
