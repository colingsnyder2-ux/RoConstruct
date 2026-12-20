// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 0066f6e0 AssemblyStage::onEdgeRemoving hand-written (shape of the donor AssemblyStage)
// roc-sym: ?onEdgeRemoving@AssemblyStage@RBX@@UAEXPAVEdge@2@@Z
// PARKED: bytes exact (100.00) but inlined IPipelined::inStage(IStage*) leaves an extra COMDAT (thr5 fails: defs canonical lacks)
#undef _RELEASEASSERT
#define NATIVE_CLUMP_DECL
#include "AppUnit66C/AssemblyStage.h"
#include "v8world/Joints2008.h"
#include "v8world/Contact2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/AssemblyLayout.h"

namespace RBX
{
	void AssemblyStage::onEdgeRemoving(Edge* e)
	{
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		a0->externalEdgesDirty = true;
		a1->externalEdgesDirty = true;

		if (e->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(e);

		if (e->getEdgeType() != Edge::CONTACT)
		{
			Joint* j = static_cast<Joint*>(e);
			joints.erase(j);
			j->canStepWorld();   // INFERRED: slot 11 is called and its result unused

			Contact* c = Primitive::getContact(e->getPrimitive(0), e->getPrimitive(1));
			if (c && c->inStage(this))
				getDownstreamWS()->onEdgeAdded(c);
		}

		e->removeFromStage(this);
	}
}
