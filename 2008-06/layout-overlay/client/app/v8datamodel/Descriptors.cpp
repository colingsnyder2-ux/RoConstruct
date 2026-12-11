// =============================================================================
// AppUnit5BC_2008Descriptors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AppUnit5BC_2008Descriptors.cpp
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

#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/JointInstance.h"

namespace RBX
{
	template const Name& Name::declare<sExplosion>();
	template const Name& Name::declare<sFlagStandService>();
	template const Name& Name::declare<sObjectValue>();

	namespace Reflection
	{
		template ClassDescriptor& Described<Explosion, sExplosion, FactoryProduct<Explosion, Instance, sExplosion> >::classDescriptor();
		template ClassDescriptor& Described<FlagStandService, sFlagStandService, FactoryProduct<FlagStandService, Instance, sFlagStandService> >::classDescriptor();
		template ClassDescriptor& Described<Visit, sVisit, FactoryProduct<Visit, Instance, sVisit> >::classDescriptor();
		template ClassDescriptor& Described<JointInstance, sJointInstance, NonFactoryProduct<Instance, sJointInstance> >::classDescriptor();
		template ClassDescriptor& Described<ObjectValue, sObjectValue, FactoryProduct<ObjectValue, Instance, sObjectValue> >::classDescriptor();
	}
}
