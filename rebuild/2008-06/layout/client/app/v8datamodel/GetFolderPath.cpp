// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <windows.h>
#include <shlobj.h>
#include <string>

std::string getFolderPath(int csidl)
{
	std::string result;
	LPITEMIDLIST pidl;
	char path[MAX_PATH];
	if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) && SHGetPathFromIDListA(pidl, path))
		result = path;
	return result;
}
