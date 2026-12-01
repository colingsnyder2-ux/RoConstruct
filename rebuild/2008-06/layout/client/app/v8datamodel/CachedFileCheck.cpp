// =============================================================================
// Surface__CachedFileCheck.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surface__CachedFileCheck.cpp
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

// INFERRED: the function name; the binary records none and no 2007 analog exists (openrbx has no _stat / _unlink use).
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>

namespace RBX
{
	bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile)
	{
		struct _stat cachedStat;
		if (_stat(cachedFile.c_str(), &cachedStat) != 0)
			return false;

		struct _stat sourceStat;
		_stat(sourceFile.c_str(), &sourceStat);

		bool current = cachedStat.st_mtime >= sourceStat.st_mtime;
		if (!current)
			_unlink(cachedFile.c_str());
		return current;
	}
}
