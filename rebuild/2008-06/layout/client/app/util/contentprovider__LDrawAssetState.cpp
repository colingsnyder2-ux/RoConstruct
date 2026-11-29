// =============================================================================
// contentprovider__LDrawAssetState.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/contentprovider__LDrawAssetState.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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

template class std::auto_ptr<RBX::LDraw2Lua::LDraw2RobloxMapRoot>;
