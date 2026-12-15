// native-flags: /I{headers}/_scratch_repl /I{headers}/_scratch_runsvc /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::SleepStage::stepContacts 0064c280 (inactive; donor openrbx SleepStage2.cpp stepContacts). The member
// vectors toSleeping +0x58 / toStepping +0x70 / toTouching +0x88 / toTouchingSleeping +0xa0 replace the donor statics and
// are emptied after the four changeContactState calls (resize(0) 005e6de0). canCollide reads Primitive +0xa8 and +0xab
// (scratch accessor in _scratch_repl/v8world/Primitive2008.h), computeContactState is inline.
#undef _RELEASEASSERT
#include "v8world/SleepStage2008.h"
#include "v8world/SimJobStage2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Contact2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "util/Profiling.h"

namespace RBX
{
	// Inline in the target (no code of its own): donor isMoving / atLeastOneAssemblyMoving (bodies as SleepStage2008.cpp).
	static inline bool isMovingInline(Assembly* a)
	{
		SleepInfo* info = a->getSleepInfo();
		if (!info)
			return false;
		Sim::AssemblyState state = info->state;
		return state == Sim::AWAKE || state == Sim::RECURSIVE_WAKE_PENDING || state == Sim::WAKE_PENDING;
	}

	static inline bool atLeastOneInline(Assembly* a0, Assembly* a1)
	{
		return isMovingInline(a0) || isMovingInline(a1);
	}

	void SleepStage::stepContacts(ContactList& contacts)
	{
		for (int i = 0; i < contacts.size(); i++)
		{
			Contact* c = contacts[i];

			Primitive* p0 = c->getPrimitive(0);
			Primitive* p1 = c->getPrimitive(1);

			if (!throttling || !p0->getBody()->getCanThrottle() || !p1->getBody()->getCanThrottle())
			{
				bool moving = atLeastOneInline(p0->getAssemblyNoCheck(), p1->getAssemblyNoCheck());

				bool touching = c->step(uiStepId);

				bool canCollide = !p0->getDragging() && !p0->getFlag0xab() && !p1->getDragging() && !p1->getFlag0xab();

				Sim::EdgeState edgeState = c->getEdgeState();
				bool wasTouching = edgeState == Sim::TOUCHING;

				Sim::EdgeState state;
				if (moving)
					state = touching && canCollide ? Sim::TOUCHING : Sim::STEPPING;
				else if (wasTouching && touching && canCollide)
					state = Sim::TOUCHING_SLEEPING;
				else
					state = Sim::SLEEPING;

				if (state != edgeState)
				{
					switch (state)
					{
					case Sim::SLEEPING:
						toSleeping.push_back(c);
						break;
					case Sim::TOUCHING_SLEEPING:
						toTouchingSleeping.push_back(c);
						break;
					case Sim::STEPPING:
						toStepping.push_back(c);
						break;
					case Sim::TOUCHING:
						toTouching.push_back(c);
						break;
					}
				}
			}
		}

		changeContactState(toSleeping, Sim::SLEEPING);
		changeContactState(toStepping, Sim::STEPPING);
		changeContactState(toTouching, Sim::TOUCHING);
		changeContactState(toTouchingSleeping, Sim::TOUCHING_SLEEPING);
		toSleeping.resize(0);
		toStepping.resize(0);
		toTouching.resize(0);
		toTouchingSleeping.resize(0);
	}
}
