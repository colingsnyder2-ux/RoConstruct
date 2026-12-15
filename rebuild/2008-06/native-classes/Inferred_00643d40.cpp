// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
// INFERRED: 00643d40 is a recursive thiscall on an Instance (ecx = this, plain `ret`, no arguments) that walks the
// children (+0x108 copy-on-write vector), returns the first child whose dynamic_cast<BodyMover*> (RTTI Instance
// 0092907c -> BodyMover 0095c754) succeeds and otherwise recurses into the child; its only callers are itself and
// HumanoidState::sub_00643eb0 00643eb0 (character -> "has a BodyMover descendant", result normalized to bool).
// The name and the Instance member shape (a descendant twin of findFirstChildOfType, v8tree/Instance.h is leased by
// another worker) are not in the binary: the body is a unit-local __fastcall (ecx = instance) so no shared
// header changes.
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
