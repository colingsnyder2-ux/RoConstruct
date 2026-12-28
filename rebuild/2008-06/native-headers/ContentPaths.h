#pragma once
// Asset-folder path helpers and the file-cache flush (ContentProvider.cpp).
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
