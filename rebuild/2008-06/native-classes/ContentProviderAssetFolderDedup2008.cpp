// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL /I{headers}/mfc-noinline-pcxstr-len /I{headers}/std-noinline-string
// =============================================================================
// ContentProviderAssetFolder.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProviderAssetFolder.cpp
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

// INFERRED: ContentProvider::setAssetFolder is static here and the target string a namespace-scope global (nativeAssetFolderPath);
#include <atlbase.h>
#include <atlpath.h>
#include <shlwapi.h>
#include <G3D/format.h>
#include <stdexcept>
#include "util/ContentProvider.h"
#include "util/standardout.h"

namespace LDraw2Lua { std::string originalAssetFolder(); }

namespace RBX
{
extern std::string nativeAssetFolderPath;   // 009740f0

	void ContentProvider::setAssetFolder(const char* sPath)
	{
		LDraw2Lua::originalAssetFolder();
		StandardOut::singleton()->print(MESSAGE_INFO, "setAssetFolder %s", sPath);
		ATL::CPath path(sPath);
		if (PathIsRelative(path))
			throw std::runtime_error(G3D::format("The path '%s' is a relative path", (const char*)path));
		if (!PathIsDirectory(path))
			throw std::runtime_error(G3D::format("The path '%s' does not exist", (const char*)path));
		path.AddBackslash();
		nativeAssetFolderPath = path;
	}

	std::string ContentProvider::assetFolder() const
	{
		return nativeAssetFolderPath;
	}
}
