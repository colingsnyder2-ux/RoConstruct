// =============================================================================
// SubchatRecovery2008E.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/SubchatRecovery2008E.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: parameter names. 451 B vs target 453 B; the only difference is import hoisting: the target calls the mfc90
#include <afxwin.h>
#include <shlwapi.h>
#include <atlpath.h>
#include <direct.h>
#include <string>

std::string MoveRelative(const char* logPath, std::string subdir)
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
