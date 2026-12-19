// =============================================================================
// JointStage__JointStageEvents.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/JointStageEvents.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native RBX::JointStage primitive events (inactive).
#undef _RELEASEASSERT
#include "v8world/JointStage2008.h"
#include "v8world/ClumpStage.h"
#include "v8world/Primitive.h"
#include "v8world/Joint.h"
#include <vector>

namespace RBX
{
	// 006685b0: IPipelined::putInStage 00645830, ClumpStage::onPrimitiveAdded 0064cae0, jointMap (+0x30)
	// lower_bound / upper_bound inline, vector<Joint*>::push_back 004213a0, incompleteJoints (+0x10) erase by key
	// (equal_range 004ad8b0 + erase range 0064ad30), removeFromMap 00668280, downstream slot 4 onEdgeAdded.
	// PARKED (3 hypotheses): 667 vs 671 bytes. Remaining diff: the target keeps `this` in edi (candidate ebx) and in the
	// first downstreamOfStage test calls this->getStageType() before p0's stage (spilling it to [esp + 0xc]), while the
	// second test calls p1's stage first, the order of the edgeHasPrimitivesDownstream 00667f70 body. Most likely the
	// original called edgeHasPrimitivesDownstream(it->second) and it was inlined in the original single unit; that
	// member is defined out of line in JointStage2008.cpp and cannot be repeated here.
	// Batch 25 rejected: this body moved into JointStage2008.cpp (static_cast, condition through
	// edgeHasPrimitivesDownstream(it->second)): 703 B, the multimap lower_bound / upper_bound stay out of line there
	// (the target expands them, 006685ff..) and the frame grows by 0x10. The same one-expansion stage-type evaluation-order
	// flip keeps SleepStage::changeAssemblyState 0064ae90 from matching (see SleepStage2008.cpp).
// onPrimitiveAdded body removed: exact copy provided by JointStageFix2008.obj (server src/2008-06/006685b0.cpp)

	void JointStage::onPrimitiveRemoving(Primitive* p)
	{
		std::vector<Joint*> moveJoints;

		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getJointType() != Joint::ANCHOR_JOINT && j->getJointType() != Joint::FREE_JOINT && j->downstreamOfStage(this))
				moveJoints.push_back(j);
		}

		for (size_t i = 0; i < moveJoints.size(); ++i)
		{
			Joint* j = moveJoints[i];
			getDownstreamWS()->onEdgeRemoving(j);
			insertToListAndMap(j);
		}

		rbx_static_cast<ClumpStage*>(getDownstream())->onPrimitiveRemoving(p);
		p->removeFromStage(this);
	}
}
