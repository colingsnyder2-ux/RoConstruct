// =============================================================================
// MetadataExplorer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/MetadataExplorer.cpp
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

#include "reflection/Metadata.h"
#include <algorithm>

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{

			int Class::getImageIndex() const {
				if (unknown_154 == -1)
					return dynamic_cast<const Class*>(getParent()) && dynamic_cast<const Class*>(getParent())->getImageIndex();
				return (std::max)(unknown_154, 0);
			}

		} // namespace Metadata
	} // namespace Reflection
} // namespace RBX

int RBX::Reflection::Metadata::Class::explorerOrder() const
{
	if (unknown_150)
		return unknown_150;
	if (dynamic_cast<Class*>(getParent())) {
		if (dynamic_cast<Class*>(getParent())->explorerOrder())
			return 1;
	}
	return 0;
}
