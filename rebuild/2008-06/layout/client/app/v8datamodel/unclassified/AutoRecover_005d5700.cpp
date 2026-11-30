// =============================================================================
// AutoRecover_005d5700.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/AutoRecover_005d5700.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/Clothing.h"

namespace RBX
{
	// INFERRED: the DescribedCreatable<Clothing, CharacterAppearance, sClothing> base constructor (0x5d5270),
	// the vtable stores and the default construction of outfit1 / outfit2 (std::string plus Name::getNullName())
	// are all emitted implicitly by the compiler. Only the body is explicit:
	// a temporary std::string("Clothing") is passed to Instance::setName (0x55af90).
	Clothing::Clothing()
	{
		setName("Clothing");
	}
}
