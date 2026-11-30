// =============================================================================
// TreeStage__TreeStageAscend.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/unclassified/TreeStage__TreeStageAscend.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef _RELEASEASSERT
#include "AppUnit668/TreeStage.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	class JointSort
	{
	public:
		static bool lighterJoint(const Joint* a, const Joint* b);   // 00668e20
	};

	// 00668ea0 (registry func_00668ea0; declared INFERRED in AppUnit668/TreeStage.h): walks p's joints
	Primitive* TreeStage::ascend(int side, Primitive* p, Joint*& lightest, int& lightestSide)
	{
		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getActive())
			{
				Primitive* other = (p == j->getPrimitive(0)) ? j->getPrimitive(1) : j->getPrimitive(0);
				if (p == getTopPrimitive(j))
				{
					if (!lightest || JointSort::lighterJoint(lightest, j))
					{
						lightest = j;
						lightestSide = side;
					}
					return other;
				}
			}
		}
		return 0;
	}
}
