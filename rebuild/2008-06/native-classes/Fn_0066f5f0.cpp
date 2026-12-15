// native-flags: /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 0066f5f0 AssemblyStage::onEdgeAdded hand-written (shape of SleepStage::onEdgeAdded 0064b1b0 and the donor AssemblyStage)
// roc-sym: ?onEdgeAdded@AssemblyStage@RBX@@UAEXPAVEdge@2@@Z
#undef _RELEASEASSERT
#define NATIVE_CLUMP_DECL
#include "AppUnit66C/AssemblyStage.h"
#include "v8world/Joints2008.h"
#include "v8world/Contact2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/AssemblyLayout.h"

namespace RBX
{
	void AssemblyStage::onEdgeAdded(Edge* e)
	{
		// INFERRED: both assemblies' externalEdgesDirty (+0x14) is set before the edge enters the stage.
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		a0->externalEdgesDirty = true;
		a1->externalEdgesDirty = true;

		e->putInStage(this);

		if (e->getEdgeType() == Edge::CONTACT)
		{
			Joint* j = Primitive::getJoint(e->getPrimitive(0), e->getPrimitive(1));
			if (!j || !j->downstreamOfStage(this))
				getDownstreamWS()->onEdgeAdded(e);
		}
		else
		{
			Contact* c = Primitive::getContact(e->getPrimitive(0), e->getPrimitive(1));
			if (c && c->downstreamOfStage(this))
				getDownstreamWS()->onEdgeRemoving(c);

			getDownstreamWS()->onEdgeAdded(e);

			Joint* j = static_cast<Joint*>(e);
			if (j->canStepWorld())
				joints.insert(j);
		}
	}
}
