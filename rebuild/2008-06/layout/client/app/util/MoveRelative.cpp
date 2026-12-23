// =============================================================================
// MoveRelative.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/MoveRelative.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
