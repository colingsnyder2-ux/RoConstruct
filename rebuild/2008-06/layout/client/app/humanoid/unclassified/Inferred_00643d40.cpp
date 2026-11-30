// =============================================================================
// Inferred_00643d40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/unclassified/Inferred_00643d40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 00643d40 is a recursive thiscall on an Instance (ecx = this, plain `ret`, no arguments) that walks the
#include "humanoid/HumanoidState.h"
#include "v8datamodel/BodyMovers.h"

namespace RBX
{
	namespace HUMAN
	{
		// 00643d40 INFERRED name
		BodyMover* __fastcall findFirstDescendantBodyMover(Instance* self)
		{
			if (self->children)
			{
				std::vector<boost::shared_ptr<Instance> >::const_iterator end = self->children->end();
				std::vector<boost::shared_ptr<Instance> >::const_iterator it = self->children->begin();
				for (; it != end; ++it)
				{
					Instance* child = it->get();
					if (BodyMover* result = dynamic_cast<BodyMover*>(child))
						return result;
					if (BodyMover* result = findFirstDescendantBodyMover(child))
						return result;
				}
			}
			return NULL;
		}
	}
}
