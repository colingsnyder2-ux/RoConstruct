// =============================================================================
// ClumpStage2__Inferred_0064ca60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ClumpStage2__Inferred_0064ca60.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <v8world/Joint.h>
#include <v8world/Primitive.h>
#include "util/Name.h"

namespace RBX
{

class Joint* __cdecl getJoint(class Primitive* p, enum Joint::JointType jointType)
{
	for (class Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
	{
		if (j->getJointType() == jointType)
			return j;
	}
	return 0;
}

}
