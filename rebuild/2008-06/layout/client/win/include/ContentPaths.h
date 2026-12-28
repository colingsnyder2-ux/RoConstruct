// ContentPaths.h
// Shared declarations of ContentPaths.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>
namespace RBX
{
	namespace LDraw2Lua
	{
		std::string originalAssetFolder();
		std::string resolveMapPath(const char* path);
	}
	void clearFileCache();
}
