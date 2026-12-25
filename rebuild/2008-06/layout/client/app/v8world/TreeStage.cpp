// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "AppUnit668/TreeStage.h"
#include "AppUnit66C/AssemblyStage.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#define NATIVE_CLUMP_DECL
#include "v8world/AssemblyLayout.h"
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}
// INFERRED: RBX::TreeStage::ascendToCommonAncestor (placeholder name for 00669090)
#define NATIVE_KERNEL_STAGE_NUMBERING

void RBX::TreeStage::ascendToCommonAncestor(
    Primitive* left, Primitive* right, int leftDepth, int rightDepth, void* context0, void* context1)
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
		static bool lighterJoint(const Joint* a, const Joint* b); // 00668e20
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

namespace RBX
{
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

		if (edgeType != Edge::JOINT) // JOINT = 0
		{
			callHelper = true;
		}
		else
		{
			// Is a JOINT - cast to Joint to access Joint-specific virtual functions
			joint = static_cast<Joint*>(e);

			Joint::JointType jointType = joint->getJointType();

			if (jointType < Joint::ANCHOR_JOINT) // 5 = ANCHOR_JOINT
			{
				callHelper = true;
			}
			else
			{
				// Joint type >= ANCHOR_JOINT - check active flag
				if (!joint->getActive()) // byte at [esi + 0x24]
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
		(void)e; // Suppress unused parameter warning
	}

	// 00669410
	void TreeStage::process()
	{
		// Check dirty flag at +0x14
		if (!dirty)
			return;

		for (std::set<Assembly*>::iterator it = assemblies.begin(); it != assemblies.end();)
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

	TreeStage::~TreeStage() {}

	void TreeStage::stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest)
	{
		process();
		IStage::stepWorld(worldStepId, uiStepId, throttling, moveBodiesTest);
	}

	class Joint* __cdecl getJoint(class Primitive* p, enum Joint::JointType jointType)
	{
		for (class Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getJointType() == jointType)
				return j;
		}
		return 0;
	}

	void rsHash(unsigned int* hash, const unsigned char* data, unsigned int length);

	unsigned int stringHash(const std::string& s)
	{
		unsigned int length = s.size();
		const unsigned char* data = reinterpret_cast<const unsigned char*>(s.c_str());
		unsigned int hash = 0;
		rsHash(&hash, data, length);
		return hash;
	}
}

namespace RBX
{
	// 00668cd0 (registry func_00668cd0; TreeStage::createAssembly, declared INFERRED in AppUnit668/TreeStage.h; only
	// caller processEdge 00669560): `push 0x78; call new`, Clump(Primitive*) 005e6cf0 under the new-expression EH state.
	// Assembly is the never-constructed Clump view (AssemblyLayout.h), hence the static_cast (no code).
	Assembly* TreeStage::createAssembly(Primitive* p)
	{
		return static_cast<Assembly*>(new Clump(p));
	}

	// 00669090
	void TreeStage::reconcile(
	    Primitive* left, Primitive* right, int leftDepth, int rightDepth, Joint*& lightest, int& lightestSide)
	{
		for (;;)
		{
			if (leftDepth != rightDepth)
			{
				if (leftDepth > rightDepth)
				{
					--leftDepth;
					left = ascend(0, left, lightest, lightestSide);
				}
				else
				{
					--rightDepth;
					right = ascend(1, right, lightest, lightestSide);
				}
			}
			else
			{
				if (left == right)
					return;
				left = left ? ascend(0, left, lightest, lightestSide) : 0;
				Primitive* nextRight = right ? ascend(1, right, lightest, lightestSide) : 0;
				--rightDepth;
				--leftDepth;
				right = nextRight;
			}
		}
	}

	// 006691e0
	void TreeStage::dirtyAssemblyAndRemove(Assembly* a)
	{
		if (!a)
			return;
		if (a->inPipeline() && a->downstreamOfStage(this))
		{
			static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
			dirtyAssembly(a);
		}
	}

	// 00669290
	void TreeStage::eraseDirtyAssembly(Assembly* a)
	{
		if (!a)
			return;
		assemblies.erase(a);
		if (a->inPipeline())
		{
			if (a->downstreamOfStage(this))
				static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
			a->removeFromPipeline(this);
		}
	}

	// 006692e0
	void TreeStage::eraseDirtyAssemblyAndDelete(Assembly* a)
	{
		if (!a)
			return;
		eraseDirtyAssembly(a);
		delete a;
	}

	// 00668f20
	void TreeStage::cleanAssembly(Assembly* a)
	{
		if (!a->inPipeline())
			a->putInStage(this);
		bool deeper = a->downstreamOfStage(this);
		bool wantDownstream = !a->getAnchored();
		if (deeper != wantDownstream)
		{
			if (wantDownstream)
				static_cast<AssemblyStage*>(getDownstream())->onAssemblyAdded(a);
			else
				static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
		}
		else if (deeper)
			static_cast<AssemblyStage*>(getDownstream())->wakeAssembly(a);
	}

	// 00668fa0
	void TreeStage::cleanEdge(Edge* e)
	{
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		bool deeper = e->downstreamOfStage(this);
		bool wantDownstream = a0 != a1 && (!a0->getAnchored() || a1->getAnchored() == false);
		if (deeper != wantDownstream)
		{
			if (deeper)
				static_cast<AssemblyStage*>(getDownstream())->onEdgeRemoving(e);
			else
				static_cast<AssemblyStage*>(getDownstream())->onEdgeAdded(e);
		}
	}

	// 00669150
	void TreeStage::collectTopJoints(Primitive* p, std::set<Primitive*>* out)
	{
		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getActive() && static_cast<Edge*>(j)->getEdgeType() == Edge::JOINT &&
			    j->getJointType() >= Joint::ANCHOR_JOINT)
			{
				Primitive* other = j->getPrimitive(0);
				if (p == other)
					other = j->getPrimitive(1);
				Primitive* value = other;
				if (other == getTopPrimitive(j))
				{
					out->insert(value);
					collectTopJoints(other, out);
				}
			}
		}
	}

	// INFERRED: 005e89f0 (Edge* cdecl): inserts the edge into its primitives' edge lists
	void insertEdgeIntoPrimitives(Edge* e);
	// INFERRED: 005e86a0 (Edge* cdecl): the removal counterpart, called last by onEdgeRemoving 00669c70
	void removeEdgeFromPrimitives(Edge* e);

	static Joint::JointType jointTypeOf(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
			return static_cast<Joint*>(e)->getJointType();
		return Joint::NO_JOINT;
	}

	// 00669b60
	void TreeStage::addJointEdge(Joint* j)
	{
		Primitive* p1 = j->getPrimitive(1);
		Primitive* p0 = j->getPrimitive(0);

		// INFERRED: the two reconcile outputs sit in one 8-byte local (joint +0, side +4; side is zeroed first) and
		// depth0 takes j's home slot; separate Joint* / int locals put the joint in j's home slot instead.
		struct
		{
			Joint* joint;
			int side;
		} lightest;

		lightest.side = 0;
		lightest.joint = 0;
		int depth0 = p0 ? p0->getBodyDepth() : 0;
		int depth1 = p1 ? p1->getBodyDepth() : 0;
		reconcile(p0, p1, depth0, depth1, lightest.joint, lightest.side);
		if (!lightest.joint || JointSort::lighterJoint(j, lightest.joint))
		{
			replaceLightest(lightest.joint, j, j->getPrimitive((lightest.side + 1) % 2));
			dirty = true;
		}
	}

	// 00669c00
	void TreeStage::onEdgeAdded(Edge* e)
	{
		jointTypeOf(e);
		insertEdgeIntoPrimitives(e);
		e->putInStage(this);
		if (jointTypeOf(e) >= Joint::ANCHOR_JOINT)
			addJointEdge(static_cast<Joint*>(e));
		else
			addPendingEdge(e);
	}

	// 00669870
	TreeStage::TreeStage(IStage* upstream, World* world)
	    : IWorldStage(upstream, new AssemblyStage(this, world), world),
	      maxTreeDepth(0),
	      dirty(false)
	{
	}

	// 00669340
	void TreeStage::addPendingEdge(Edge* e)
	{
		if (dirty)
		{
			bool inList = e->getInEdgeList();
			Edge* value = e;
			if (!inList)
			{
				edges.insert(value);
				dirty = true;
				e->setInEdgeList(true);
			}
		}
		else
		{
			cleanEdge(e);
		}
	}

	// 00669560
	void TreeStage::processEdge(Edge* e, Primitive* from)
	{
		Primitive* other = e->getPrimitive(0);
		if (from == other)
			other = e->getPrimitive(1);
		Assembly* a = static_cast<Assembly*>(other->getClump());
		bool isRoot = a && a->getRootPrimitive() == other;
		if (e->getEdgeType() == Edge::JOINT)
		{
			Joint::JointType type = static_cast<Joint*>(e)->getJointType();
			if (type == Joint::WELD_JOINT || type == Joint::SNAP_JOINT)
			{
				if (a == from->getClump() && other->getBody()->getParent() == from->getBody() &&
				    !other->getBody()->getLink())
				{
					Clump::updateRigidChild(from, static_cast<Joint*>(e), other);
					return;
				}
				if (a)
				{
					if (isRoot)
						eraseDirtyAssemblyAndDelete(a);
					else
					{
						dirtyAssemblyAndRemove(a->getAssembly());
						a->removePrimitive(other);
					}
				}
				dirtyAssemblyAndRemove(from->getAssembly());
				Clump::addRigidChild(from, static_cast<Joint*>(e), other);
				return;
			}
		}
		if (isRoot)
		{
			dirtyAssemblyAndRemove(a->getAssembly());
			other->getBody()->setParent(NULL);
			a->setParent(NULL);
		}
		else
		{
			if (a)
			{
				dirtyAssemblyAndRemove(a->getAssembly());
				a->removePrimitive(other);
			}
			a = createAssembly(other);
		}
		if (e->getEdgeType() == Edge::JOINT && static_cast<Joint*>(e)->getJointType() == Joint::MOTOR_JOINT)
		{
			dirtyAssemblyAndRemove(from->getAssembly());
			eraseDirtyAssembly(a);
			Assembly::addMotorChild(from, static_cast<MotorJoint*>(static_cast<Joint*>(e)), other);
			return;
		}
		Joint::JointType type = static_cast<Joint*>(e)->getJointType();
		if (type == Joint::FREE_JOINT || type == Joint::ANCHOR_JOINT)
			dirtyAssembly(a);
	}

	// 006697a0
	void TreeStage::walkEdges(Edge* e, Primitive* from, int depth)
	{
		maxTreeDepth = std::max(maxTreeDepth, depth);
		processEdge(e, from);
		Primitive* p = e->otherPrimitive(from);
		for (Edge* next = p->getFirstEdge(); next; next = p->getNextEdge(next))
		{
			if (next->getEdgeType() == Edge::JOINT && static_cast<Joint*>(next)->getJointType() >= Joint::ANCHOR_JOINT)
			{
				if (static_cast<Joint*>(next)->getActive())
				{
					Primitive* other = next->getPrimitive(0);
					if (p == other)
						other = next->getPrimitive(1);
					if (other && other != from)
						walkEdges(next, p, depth + 1);
				}
			}
			else
			{
				Edge* value = next;
				if (!next->getInEdgeList())
				{
					edges.insert(value);
					dirty = true;
					next->setInEdgeList(true);
				}
			}
		}
	}

	// 00669940 (registry func_00669940; declared INFERRED in AppUnit668/TreeStage.h; callers onEdgeAdded path 00669b60 and
	// onEdgeRemoving 00669c70): the old lightest joint is dirtied (dirtyAssemblies 00669240) and deactivated (+0x24 = 0);
	// with no replacement the old joint's prim0 clump (+0xc -> +0x5c) is erased and deleted (006692e0, tail path);
	// otherwise the new joint is dirtied, activated (+0x24 = 1) and walked from p at depth 0 (walkEdges 006697a0).
	void TreeStage::replaceLightest(Joint* oldJoint, Joint* newJoint, Primitive* p)
	{
		if (oldJoint)
		{
			dirtyAssemblies(oldJoint);
			oldJoint->setActive(false);
			if (!newJoint)
			{
				eraseDirtyAssemblyAndDelete(static_cast<Assembly*>(oldJoint->getPrimitive(0)->getClump()));
				return;
			}
		}
		if (newJoint)
		{
			dirtyAssemblies(newJoint);
			newJoint->setActive(true);
			walkEdges(newJoint, p, 0);
		}
	}

	// 006699a0
	// The iterator is declared before the loop and assigned: 00669a02..00669a12 load begin() (`mov eax, [eax]`) and copy
	// it into the loop register (`mov ebx, eax`); the for-init declaration form fuses the two (`mov ebx, [eax]`).
	Joint* TreeStage::findLightestDownstream(Primitive* p, Primitive*& lightestOther)
	{
		std::set<Primitive*> reachable;
		reachable.insert(p);
		collectTopJoints(p, &reachable);
		Joint* lightest = 0;
		std::set<Primitive*>::iterator it;
		for (it = reachable.begin(); it != reachable.end(); ++it)
		{
			Primitive* q = *it;
			for (Joint* j = q->getFirstJoint(); j; j = q->getNextJoint(j))
			{
				if (!j->getActive() && static_cast<Edge*>(j)->getEdgeType() == Edge::JOINT &&
				    j->getJointType() >= Joint::ANCHOR_JOINT)
				{
					Primitive* other = j->otherPrimitive(q);
					if (!other || reachable.find(other) == reachable.end())
					{
						if (!lightest || JointSort::lighterJoint(j, lightest))
						{
							lightest = j;
							lightestOther = other;
						}
					}
				}
			}
		}
		return lightest;
	}

	// 00669410: cleanAssembly 00668f20 over assemblies +0x38 (the iterator declared before the loop, as in
	// findLightestDownstream), the inline clear (_Erase 00669050), then cleanEdge 00668fa0 / inEdgeList +0x1c = false /
	// erase 0064aa20 of edges.begin() while edges +0x58 is non-empty (size +0x74), and dirty +0x14 = false.
	void TreeStage::process()
	{
		if (dirty)
		{
			std::set<Assembly*>::iterator it;
			for (it = assemblies.begin(); it != assemblies.end(); ++it)
			{
				cleanAssembly(*it);
			}
			assemblies.clear();

			while (edges.size() != 0)
			{
				std::set<Edge*>::iterator e = edges.begin();
				cleanEdge(*e);
				(*e)->setInEdgeList(false);
				edges.erase(e);
			}

			dirty = false;
		}
	}

	// 00669c70: getTopPrimitive 005e7490 is called before lightestOther is zeroed (00669c9a..00669caa), so the top
	// primitive is a named local ahead of it; findLightestDownstream 006699a0, replaceLightest 00669940, dirty +0x14;
	// other edges go to 00669710; then IPipelined::removeFromStage 00645840 and 005e86a0.
	void TreeStage::onEdgeRemoving(Edge* e)
	{
		if (jointTypeOf(e) >= Joint::ANCHOR_JOINT)
		{
			Joint* j = static_cast<Joint*>(e);
			if (j->getActive())
			{
				Primitive* top = getTopPrimitive(j);
				Primitive* lightestOther = 0;
				Joint* lightest = findLightestDownstream(top, lightestOther);
				replaceLightest(j, lightest, lightestOther);
				dirty = true;
			}
		}
		else
		{
			onEdgeRemovingNonJoint(e);
		}
		e->removeFromStage(this);
		removeEdgeFromPrimitives(e);
	}

	// 00669710: edges that are not anchoring joints (onEdgeRemoving 00669c70): the downstream onEdgeRemoving (slot 5)
	// when the edge is downstream of this stage, then edges +0x58 erase-by-key 005e9f60 and inEdgeList +0x1c = false.
	// The key copy is stored before the inEdgeList test (00669741), as in walkEdges.
	void TreeStage::onEdgeRemovingNonJoint(Edge* e)
	{
		if (e->downstreamOfStage(this))
		{
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(e);
		}
		Edge* value = e;
		if (e->getInEdgeList())
		{
			edges.erase(value);
			e->setInEdgeList(false);
		}
	}

	// 00669d30
	SnapJoint* SnapJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		if (((s0 == STUDS && s1 == INLET) || (s0 == INLET && s1 == STUDS)) &&
		    Joint::canBuildJointTight(p0, p1, nId0, nId1))
		{
			G3D::CoordinateFrame c0;
			G3D::CoordinateFrame c1;
			RigidJoint::faceIdToCoords(p0, p1, nId0, nId1, c0, c1);
			return new SnapJoint(p0, p1, c0, c1);
		}
		return NULL;
	}

	// 00669e20 ?canBuildJoint@WeldJoint@RBX@@SAPAV12@PAVPrimitive@2@0W4NormalId@2@1@Z (Joints2008.h; registry
	// (2), canBuildJointTight 00645560, faceIdToCoords 00645980, new(0x88) WeldJoint (vtable 0083e0bc).
	WeldJoint* WeldJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		if ((s0 == WELD || s1 == WELD) && Joint::canBuildJointTight(p0, p1, nId0, nId1))
		{
			G3D::CoordinateFrame c0;
			G3D::CoordinateFrame c1;
			RigidJoint::faceIdToCoords(p0, p1, nId0, nId1, c0, c1);
			return new WeldJoint(p0, p1, c0, c1);
		}
		return NULL;
	}
}
