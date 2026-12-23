// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// INFERRED: parameter names. 451 B vs target 453 B; the only difference is import hoisting: the target calls the mfc90
#include <afxwin.h>
#include <shlwapi.h>
#include <atlpath.h>
#include <direct.h>
#include <string>

inline std::string MoveRelative(const char* logPath, std::string subdir)
{
	ATL::CPath dir(logPath);
	dir.RemoveFileSpec();
	dir.Append(subdir.c_str());

	if (!dir.FileExists())
		_mkdir(dir);

	ATL::CPath name(logPath);
	name.StripPath();
	dir.Append(name);

	if (!MoveFileA(logPath, dir))
		DeleteFileA(logPath);

	return std::string(dir);
}
