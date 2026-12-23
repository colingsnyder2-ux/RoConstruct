// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
	std::string nativeAssetFolderPath;   // 009740f0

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
