// =============================================================================
// AppUnit400_2008Names.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AppUnit400_2008Names.cpp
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

#include "util/RunStateOwner.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "Network/Player.h"
#include "v8datamodel/Selection.h"
#include "reflection/Metadata.h"
#include "AuthoringSettings.h"

namespace RBX
{
	template const Name& Name::declare<sRunService>();
	template const Name& Name::declare<sRenderSettings>();
	template const Name& Name::declare<sTeam>();
	template const Name& Name::declare<Network::sPlayer>();
	template const Name& Name::declare<sSelection>();
	template const Name& Name::declare<Metadata::sReflection>();
	template const Name& Name::declare<Reflection::Metadata::sClasses>();
	template const Name& Name::declare<Reflection::Metadata::sClass>();
	template const Name& Name::declare<Reflection::Metadata::sProperties>();
	template const Name& Name::declare<Reflection::Metadata::sFunctions>();
	template const Name& Name::declare<Reflection::Metadata::sEvents>();
	template const Name& Name::declare<Reflection::Metadata::sMember>();
	template const Name& Name::declare<sAuthoringSettings>();
	template const Name& Name::declare<Reflection::Metadata::sItem>();
}
