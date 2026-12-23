// =============================================================================
// Data_readableString.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Data_readableString.cpp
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

#include <algorithm>
#include <stdio.h>
#include <string>
#include "util/Guid.h"
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

extern const char pageFormat[];

namespace RBX
{
	// INFERRED: the scope prefix is name.substr(min(3, size), min(scopeLength, 32)); buffer size from the frame (char buf[64]).
	std::string Guid::Data::readableString(int scopeLength) const
	{
		char buf[64];
		if (scopeLength > 0)
		{
			std::string prefix = scope->name;
			prefix = prefix.substr(std::min<std::string::size_type>(3, prefix.size()), std::min(scopeLength, 32));
			sprintf(buf, "%s_%d", prefix.c_str(), index);
		}
		else
			sprintf(buf, pageFormat, index);
		return buf;
	}
}
#pragma comment(linker, "/alternatename:?pageFormat@@3QBDB=??_C@_02DPKJAMEF@?$CFd?$AA@")
