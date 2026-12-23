// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /DNATIVE_KERNEL_STAGE_NUMBERING
// INFERRED: RBX::TreeStage::ascendToCommonAncestor (placeholder name for 00669090)
#define NATIVE_KERNEL_STAGE_NUMBERING
#include "AppUnit668/TreeStage.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include <string>
#include "util/Name.h"
#include "AppUnit658/Edge.h"
#include "v8kernel/IPipelined2008.h"

void RBX::TreeStage::ascendToCommonAncestor(Primitive* left, Primitive* right, int leftDepth, int rightDepth, void* context0, void* context1)
{
	for (;;)
	{
		if (leftDepth != rightDepth)
		{
			if (leftDepth > rightDepth)
			{
				--leftDepth;
				left = ascend(false, left, context0, context1);
			}
			else
			{
				--rightDepth;
				right = ascend(true, right, context0, context1);
			}
		}
		else
		{
			if (left == right)
				return;

			left = left ? ascend(false, left, context0, context1) : 0;
			Primitive* nextRight = right ? ascend(true, right, context0, context1) : 0;
			--rightDepth;
			--leftDepth;
			right = nextRight;
		}
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	class JointSort
	{
	public:
		static bool lighterJoint(const Joint* a, const Joint* b);   // 00668e20
	};

	// 00668ea0 (registry func_00668ea0; declared INFERRED in AppUnit668/TreeStage.h): walks p's joints
	// (getFirstJoint 005e7b90 / getNextJoint 005e7ba0) for the active one (+0x24) whose top primitive
	// (getTopPrimitive 005e7490) is p, records it as the lightest when none is recorded yet or
	// lighterJoint(lightest, j) holds (00668ef7: the recorded joint is the first argument), and returns the joint's
	// other primitive; NULL when no such joint exists.
	Primitive* TreeStage::ascend(int side, Primitive* p, Joint*& lightest, int& lightestSide)
	{
		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getActive())
			{
				// 00668eba: the other primitive is a conditional expression (prim0 kept in eax, moved to ebx on
				// the non-matching path), and p is the left operand of the top compare (00668ed1: cmp edi, eax).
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

// RBX::stringHash 00669f60 (?stringHash@RBX@@YAIABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z,
// registry name; declared in native gui/ScoreHud.h). Callers: renderFFALeaderboard 0065556e and the ChatLine
// constructor 0065061e (colour index of a player name). It lies next to its only callee 00669f10 (placeholder
// rsHash, body in Inferred_00669f10.cpp: seed 0xf8c9, multiplier 0x5c6b7, i.e. the RS string hash).

namespace RBX
{
	// 00669f10: declared exactly as Inferred_00669f10.cpp defines it (placeholder name from the identity tier).
	void rsHash(unsigned int* hash, const unsigned char* data, unsigned int length);

	unsigned int stringHash(const std::string&);

	// 00669f60

}

// INFERRED: rsHash (name for 00669f10 chosen from the function's behavior)

namespace RBX {
void rsHash(unsigned int* hash, const unsigned char* data, unsigned int length)
{
    unsigned int a = 63689;
    for (unsigned int i = 0; i < length; ++i)
    {
        *hash = *hash * a + data[i];
        a *= 378551;
    }
    *hash &= 0x7fffffff;
}

}

// INFERRED: 005e86a0 - Global function that removes edge from primitive's lists
extern "C" void __cdecl removeEdgeFromPrimitiveLists(RBX::Edge* e);

namespace RBX
{
#ifdef TREE_STAGE_RECOVERY_SUPERSEDED
// 00669c70
void TreeStage::onEdgeRemoving(Edge* e)
{
    Edge::EdgeType edgeType = e->getEdgeType();

    Joint* joint = 0;
    Primitive* topPrimitive = 0;
    Primitive* lightestPrimitive = 0;
    Joint* lightestJoint = 0;
    bool callHelper = false;
    bool skipHelper = false;

    if (edgeType != Edge::JOINT)  // JOINT = 0
    {
        callHelper = true;
    }
    else
    {
        // Is a JOINT - cast to Joint to access Joint-specific virtual functions
        joint = static_cast<Joint*>(e);

        Joint::JointType jointType = joint->getJointType();

        if (jointType < Joint::ANCHOR_JOINT)  // 5 = ANCHOR_JOINT
        {
            callHelper = true;
        }
        else
        {
            // Joint type >= ANCHOR_JOINT - check active flag
            if (!joint->getActive())  // byte at [esi + 0x24]
            {
                skipHelper = true;
            }
            else
            {
                // Active and jointType >= ANCHOR_JOINT - process the joint
                // Call getTopPrimitive(joint) - 005e7490
                topPrimitive = getTopPrimitive(joint);

                // Call findLightestDownstream(topPrimitive, &lightestPrimitive) - 006699a0
                // Initialize output to 0 (matches target: mov dword ptr [esp + 0x14], 0)
                lightestPrimitive = 0;
                lightestJoint = findLightestDownstream(topPrimitive, lightestPrimitive);

                // Call replaceLightest(oldJoint, newJoint, primitive) - 00669940
                // oldJoint = joint, newJoint = lightestJoint, primitive = lightestPrimitive (output from findLightestDownstream)
                replaceLightest(joint, lightestJoint, lightestPrimitive);

                // Set dirty flag at this + 0x14
                dirty = true;

                skipHelper = true;
            }
        }
    }

    if (callHelper)
    {
        // Call cleanup helper 00669710
        onEdgeRemovingNonJoint(e);
    }

    // Common cleanup path (00669cd3)
    // Call edge->removeFromStage(this) - 00645840 (IPipelined::removeFromStage)
    e->removeFromStage(this);

    // Call fn_005e86a0 (edge cleanup) - 005e86a0
    // INFERRED: Global function that removes edge from primitive's lists
    removeEdgeFromPrimitiveLists(e);
}

// 00669710: private helper for onEdgeRemoving cleanup (non-JOINT or jointType < ANCHOR_JOINT)
void TreeStage::onEdgeRemovingNonJoint(Edge* e)
{
    // INFERRED: 00669710 - cleanup for edges that don't meet the joint criteria
    // The binary just calls this and then proceeds to common cleanup
    (void)e;  // Suppress unused parameter warning
}

// 00669410
void TreeStage::process()
{
    // Check dirty flag at +0x14
    if (!dirty)
        return;

    for (std::set<Assembly*>::iterator it = assemblies.begin(); it != assemblies.end(); )
    {
        Assembly* assembly = *it;
        // Call cleanAssembly(assembly) - 00668f20
        cleanAssembly(assembly);
        // Erase and advance iterator (cleanAssembly removes from set)
        it = assemblies.erase(it);
    }

    // Iterate through edges set at +0x58
    // Clean each edge using cleanEdge (00668fa0) while size at +0x74 is non-zero
    // Target checks _M_size at [esi + 0x74] (edges._M_t._M_impl._M_size)
    while (!edges.empty())
    {
        std::set<Edge*>::iterator it = edges.begin();
        Edge* edge = *it;
        // Call cleanEdge(edge) - 00668fa0
        cleanEdge(edge);
        // Erase the edge (cleanEdge removes from set)
        edges.erase(it);
    }

    // Clear dirty flag
    dirty = false;
}

#endif

// 006699a0

} // namespace RBX

#undef _RELEASEASSERT

namespace RBX
{
	IStage::StageType TreeStage::getStageType()
	{
		return TREE_STAGE;
	}

	void TreeStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInStage(this);
	}

	void TreeStage::onPrimitiveRemoving(Primitive* p)
	{
		p->removeFromStage(this);
	}

int TreeStage::getMetric(MetricType metricType)
{
	if (metricType != MAX_TREE_DEPTH)
		return static_cast<IWorldStage*>(getDownstream())->getMetric(metricType);
	return maxTreeDepth;
}

	void TreeStage::dirtyAssemblies(Joint* j)
	{
		for (int i = 0; i < 2; ++i)
		{
			if (Primitive* p = j->getPrimitive(i))
			{
				if (Assembly* a = p->getAssembly())
					dirtyAssembly(a);
			}
		}
	}

	TreeStage::~TreeStage()
	{
	}

	void TreeStage::stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest)
	{
		process();
		IStage::stepWorld(worldStepId, uiStepId, throttling, moveBodiesTest);
	}
}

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
