// =============================================================================
// xmlserializer__MD5HasherLegacyHash.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8xml/xmlserializer__MD5HasherLegacyHash.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/ContentProvider.h"
#include <string>

namespace RBX
{
#if 1 // util/ContentProvider.h now declares MD5Hasher::convertToLegacyHash (INFERRED), so the body is enabled
	std::string MD5Hasher::convertToLegacyHash(std::string hash)
	{
		std::string result;
		for (int i = 0; i < 32; i += 2)
		{
			if (hash[i] != '0')
				result += hash[i];
			result += hash[i + 1];
		}
		return result;
	}
#endif
}
