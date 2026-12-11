// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native RBX::ClumpStage::onEdgeRemoving 0064cf10 (inactive draft).
// INFERRED: the earlier draft here targeted the donor ClumpStage::process(Object*) with v8world/ClumpStage.h and
// TreeStage; 0064cf10 is onEdgeRemoving (vtable 0084b14c slot 5) per native-headers/v8world/ClumpStage2008.h and
// ClumpStageRecovery_0064cec0.cpp, so this unit is rewritten against that header (same body as the sibling unit).
#include "v8world/ClumpStage2008.h"
#include "v8world/Joints2008.h"

namespace RBX
{
	// 0064cf10
	void ClumpStage::onEdgeRemoving(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint* joint = static_cast<Joint*>(e);
			Edge* entry = e;
			if (joint->canStepUi())
				set10.erase(entry);
		}
		IWorldStage::onEdgeRemoving(e);
	}
}
