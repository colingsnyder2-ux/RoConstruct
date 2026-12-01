// =============================================================================
// rbxmaterialgenerator__InitStatics_Metadata.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/rbxmaterialgenerator__InitStatics_Metadata.cpp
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

#include "reflection/Metadata.h"
#include "reflection/reflection.h"

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			static BoundProp<bool, 1> prop_Browsable("Browsable", "Reflection", &Item::unknown_130, PropertyDescriptor::STANDARD);   // 0096d2ac
			static BoundProp<bool, 1> prop_Deprecated("Deprecated", "Reflection", &Item::unknown_131, PropertyDescriptor::STANDARD);   // 0096d2c8
			static BoundProp<bool, 1> prop_Preliminary("Preliminary", "Reflection", &Item::unknown_132, PropertyDescriptor::STANDARD);   // 0096d2e4
			static BoundProp<std::string, 1> prop_summary("summary", "Reflection", &Item::unknown_134, PropertyDescriptor::STANDARD);   // 0096d300
			static BoundProp<int, 1> prop_ExplorerOrder("ExplorerOrder", "Reflection", &Class::unknown_150, PropertyDescriptor::STANDARD);   // 0096d31c
			static BoundProp<int, 1> prop_ExplorerImageIndex("ExplorerImageIndex", "Reflection", &Class::unknown_154, PropertyDescriptor::STANDARD);   // 0096d338

			void initMetadataStatics() {
				(void)&prop_Browsable;
				(void)&prop_Deprecated;
				(void)&prop_Preliminary;
				(void)&prop_summary;
				(void)&prop_ExplorerOrder;
				(void)&prop_ExplorerImageIndex;
			}
		}
	}
}
