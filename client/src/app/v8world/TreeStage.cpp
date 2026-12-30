// TreeStage.cpp
// Spanning-tree physics stage for rooted and free primitive assemblies.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joint.h"
#include "v8world/World.h"
#include "v8world/Assembly.h"
#include "v8world/TreeStage.h"
#include "v8world/AssemblyStage.h"

namespace RBX
{
	class Joint;
	class JointSort
	{
	public:
		static bool lighterJoint(const Joint* a, const Joint* b);
	};

}

namespace RBX
{
	// Returns the area of a part's largest face.
	float getPrimitiveSize(const Primitive* p)
	{
		const G3D::Vector3& size = p->getGeometry()->getGridSize();

		float area;
		float other;

		if (size.x < size.y)
		{
			if (size.x < size.z)
			{
				area = size.z * size.y;
				goto haveArea;
			}

			other = size.y;
		}
		else
		{
			other = size.y < size.z ? size.z : size.y;
		}

		area = other * size.x;

	haveArea:;

		float gridArea = floor(area);

		return (float)(G3D::iRound(gridArea) * (unsigned __int64)p->getSizeMultiplier());
	}

	// Compares two joints by their parts' GUIDs.
	int biggerJointGuid(const Joint* j0, const Joint* j1)
	{
		const Guid* guid0 = &j0->getPrimitive(0)->getGuid();
		const Guid* other0 = &j1->getPrimitive(0)->getGuid();
		const Guid* guid1 = j0->getPrimitive(1) != NULL ? &j0->getPrimitive(1)->getGuid() : NULL;
		const Guid* other1 = j1->getPrimitive(1) != NULL ? &j1->getPrimitive(1)->getGuid() : NULL;

		return Guid::compare(guid0, guid1, other0, other1);
	}

	// Compares two joints by the size of their largest parts.
	int biggerJointSize(const Joint* j0, const Joint* j1)
	{
		float size0 = getPrimitiveSize(j0->getPrimitive(0));

		if (j0->getPrimitive(1) != NULL)
		{
			size0 = G3D::max(size0, getPrimitiveSize(j0->getPrimitive(1)));
		}

		float size1 = getPrimitiveSize(j1->getPrimitive(0));

		if (j1->getPrimitive(1) != NULL)
		{
			size1 = G3D::max(size1, getPrimitiveSize(j1->getPrimitive(1)));
		}

		if (size1 < size0)
		{
			return 1;
		}

		if (size0 < size1)
		{
			return -1;
		}

		return 0;
	}

	// Orders joints by type, then part size, then GUID.
	bool JointSort::lighterJoint(const Joint* j0, const Joint* j1)
	{
		if (j0 == j1)
		{
			return false;
		}

		Joint::JointType type0 = j0->getJointType();
		Joint::JointType type1 = j1->getJointType();

		if (type0 != type1)
		{
			return type0 < type1;
		}

		int bigger = biggerJointSize(j0, j1);

		if (bigger == 1)
		{
			return true;
		}

		if (bigger == -1)
		{
			return false;
		}

		bigger = biggerJointGuid(j0, j1);

		if (bigger == 1)
		{
			return true;
		}

		if (bigger == -1)
		{
			return false;
		}

		return j0 < j1;
	}

	// Returns the other primitive of p's lightest upstream joint, or NULL.
	Primitive* TreeStage::ascend(int side, Primitive* p, Joint*& lightest, int& lightestSide)
	{
		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getActive())
			{
				Primitive* other = (p == j->getPrimitive(0)) ? j->getPrimitive(1) : j->getPrimitive(0);
				if (p == Primitive::downstreamPrimitive(j))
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

	// Folds bytes into a running RS string hash.
	// INFERRED: rsHash (00669f10; seed 0xf8c9, multiplier 0x5c6b7).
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

	// Returns max tree depth, or asks the next stage for other metrics.
	int TreeStage::getMetric(MetricType metricType)
	{
		if (metricType != MAX_TREE_DEPTH)
			return static_cast<IWorldStage*>(getDownstream())->getMetric(metricType);
		return maxTreeDepth;
	}

	// Marks the assemblies on both sides of a joint as needing rebuild.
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

	// Returns the RS hash of a string.
	unsigned int stringHash(const std::string& s)
	{
		unsigned int length = s.size();
		const unsigned char* data = reinterpret_cast<const unsigned char*>(s.c_str());
		unsigned int hash = 0;
		rsHash(&hash, data, length);
		return hash;
	}

	// Assembly is the never-constructed Clump view.
	Assembly* TreeStage::createAssembly(Primitive* p)
	{
		return static_cast<Assembly*>(new Clump(p));
	}

	// Walks two primitives up to their common ancestor, tracking the lightest joint on the way.
	void TreeStage::reconcile(
	    Primitive* left, Primitive* right, int leftDepth, int rightDepth, Joint*& lightest, int& lightestSide)
	{
		if (leftDepth != rightDepth)
		{
			if (leftDepth > rightDepth)
				reconcile(ascend(0, left, lightest, lightestSide), right, leftDepth - 1, rightDepth, lightest, lightestSide);
			else
				reconcile(left, ascend(1, right, lightest, lightestSide), leftDepth, rightDepth - 1, lightest, lightestSide);
		}
		else if (left != right)
		{
			Primitive* nextLeft = left ? ascend(0, left, lightest, lightestSide) : 0;
			Primitive* nextRight = right ? ascend(1, right, lightest, lightestSide) : 0;
			reconcile(nextLeft, nextRight, leftDepth - 1, rightDepth - 1, lightest, lightestSide);
		}
	}

	// Tells downstream stages the assembly is being removed and marks it dirty.
	void TreeStage::dirtyAssemblyAndRemove(Assembly* a)
	{
		if (a->inPipeline() && a->downstreamOfStage(this))
		{
			static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
			dirtyAssembly(a);
		}
	}

	// Drops an assembly from the dirty set and from the pipeline.
	void TreeStage::eraseDirtyAssembly(Assembly* a)
	{
		assemblies.erase(a);
		if (a->inPipeline())
		{
			if (a->downstreamOfStage(this))
				static_cast<AssemblyStage*>(getDownstream())->onAssemblyRemoving(a);
			a->removeFromPipeline(this);
		}
	}

	// Removes an assembly from the stage and deletes it.
	void TreeStage::eraseDirtyAssemblyAndDelete(Assembly* a)
	{
		eraseDirtyAssembly(a);
		delete a;
	}

	// Moves an assembly into or out of the downstream stage according to whether it is anchored.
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

	// Adds or removes an edge downstream depending on whether it connects two movable assemblies.
	void TreeStage::cleanEdge(Edge* e)
	{
		Assembly* a0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* a1 = e->getPrimitive(1)->getAssemblyNoCheck();
		bool deeper = e->downstreamOfStage(this);
		bool wantDownstream = a0 != a1 && (!a0->getAnchored() || !a1->getAnchored());
		if (deeper != wantDownstream)
		{
			if (deeper)
				static_cast<AssemblyStage*>(getDownstream())->onEdgeRemoving(e);
			else
				static_cast<AssemblyStage*>(getDownstream())->onEdgeAdded(e);
		}
	}

	// Recursively collects the primitives downstream of this one in the joint tree.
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
				if (other == Primitive::downstreamPrimitive(j))
				{
					out->insert(value);
					collectTopJoints(other, out);
				}
			}
		}
	}

	// Returns an edge's joint type, or none for contacts.
	static Joint::JointType jointTypeOf(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
			return static_cast<Joint*>(e)->getJointType();
		return Joint::NO_JOINT;
	}

	// Inserts a joint into the spanning tree if it beats the lightest joint on the existing path.
	void TreeStage::addJointEdge(Joint* j)
	{
		Primitive* p0 = j->getPrimitive(0);
		Primitive* p1 = j->getPrimitive(1);

		// INFERRED: the outputs share one local; as separate variables the joint would take the argument's stack slot.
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

	// Handles a new edge, routing tree joints and ordinary edges differently.
	void TreeStage::onEdgeAdded(Edge* e)
	{
		jointTypeOf(e);
		Primitive::insertEdge(e);
		e->putInStage(this);
		if (jointTypeOf(e) >= Joint::ANCHOR_JOINT)
			addJointEdge(static_cast<Joint*>(e));
		else
			addPendingEdge(e);
	}

	TreeStage::TreeStage(IStage* upstream, World* world)
	    : IWorldStage(upstream, new AssemblyStage(this, world), world),
	      maxTreeDepth(0),
	      dirty(false)
	{
	}

	// Queues an edge for cleaning while the tree is dirty, otherwise cleans it now.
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

	// Attaches the primitive across a tree joint to the right clump or assembly for the joint type.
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

	// Depth-first walk of the joint tree, rebuilding assemblies and queuing the other edges.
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

	// The iterator is declared before the loop and assigned: a for-init declaration compiles differently.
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

	// The top primitive is a named local, read before lightestOther is zeroed.
	void TreeStage::onEdgeRemoving(Edge* e)
	{
		if (jointTypeOf(e) >= Joint::ANCHOR_JOINT)
		{
			Joint* j = static_cast<Joint*>(e);
			if (j->getActive())
			{
				Primitive* top = Primitive::downstreamPrimitive(j);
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
		Primitive::removeEdge(e);
	}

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

	// Creates a snap joint if studs meet inlets on touching faces.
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

	// Creates a weld joint if either touching face has a weld surface.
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

	// Returns the next edge that connects to a different assembly.
	Edge* EdgeIterator::getNextExternalUtil(Primitive* p, Edge* e)
	{
		while (e != NULL)
		{
			Primitive* other = e->getPrimitive(0);
			if (p == other)
				other = e->getPrimitive(1);

			if (other != NULL && p->getAssemblyNoCheck() != other->getAssemblyNoCheck())
				return e;

			e = p->getNextEdge(e);
		}
		return NULL;
	}

	// True if the joint makes one primitive the tree parent of the other.
	bool PrimIterator::isParent(Primitive* parentCandidate, Primitive* child, Joint* joint, SearchType searchType)
	{
		if (parentCandidate == NULL || child == NULL || !joint->getActive())
			return false;

		bool jointed;
		if (searchType == IN_CLUMP)
			jointed = RigidJoint::isRigidJoint(joint);
		else
			jointed = RigidJoint::isRigidJoint(joint) || MotorJoint::isMotorJoint(joint);

		if (jointed && child->getBody()->getParent() == parentCandidate->getBody())
		{
			bool sameClump = parentCandidate->getClump() == child->getClump();
			return searchType == IN_CLUMP
			           ? sameClump
					   : sameClump || parentCandidate->getAssemblyNoCheck() == child->getAssemblyNoCheck();
		}
		return false;
	}

	// Finds the primitive's parent through its joints.
	Primitive* PrimIterator::findParent(Primitive* p, SearchType searchType)
	{
		Joint* joint = p->getFirstJoint();
		while (joint != NULL)
		{
			Primitive* other = p == joint->getPrimitive(0) ? joint->getPrimitive(1) : joint->getPrimitive(0);
			if (isParent(other, p, joint, searchType))
				return other;

			joint = p->getNextJoint(joint);
		}
		return NULL;
	}

	// Finds the first child through the joints.
	Primitive* PrimIterator::findFirstChild(Primitive* p, SearchType searchType)
	{
		Joint* joint = p->getFirstJoint();
		while (joint != NULL)
		{
			Primitive* other = p == joint->getPrimitive(0) ? joint->getPrimitive(1) : joint->getPrimitive(0);
			if (isParent(p, other, joint, searchType))
				return other;

			joint = p->getNextJoint(joint);
		}
		return NULL;
	}

	// Finds the next sibling of this node or of an ancestor.
	Primitive* PrimIterator::findNextRelative(Primitive* parent, Primitive* p, SearchType searchType)
	{
		if (parent == NULL)
			return NULL;

		Primitive* sibling = findNextSibling(parent, p, searchType);
		if (sibling != NULL)
			return sibling;

		Primitive* grandparent = findParent(parent, searchType);
		return findNextRelative(grandparent, parent, searchType);
	}

	// Advances depth-first through the tree.
	PrimIterator& PrimIterator::operator++()
	{
		SearchType type = searchType;
		Primitive* current = primitive;

		Primitive* next = findFirstChild(current, type);
		if (next == NULL)
		{
			Primitive* parent = findParent(current, type);
			primitive = findNextRelative(parent, current, type);
		}
		else
			primitive = next;

		return *this;
	}

	// Finds the child that follows the given one under the same parent.
	Primitive* PrimIterator::findNextSibling(Primitive* parent, Primitive* child, SearchType searchType)
	{
		Joint* found = NULL;
		Joint* joint = parent->getFirstJoint();
		while (joint)
		{
			Primitive* other = joint->otherPrimitive(parent);
			if (isParent(parent, other, joint, searchType))
			{
				if (other == child)
					found = joint;
				else if (found)
					return other;
			}
			joint = parent->getNextJoint(joint);
		}
		return NULL;
	}

	// Moves on to later primitives until one has an external edge.
	void EdgeIterator::findEdgeOnNextPrimitive()
	{
		while (edge == NULL)
		{
			Primitive* next = *++PrimIterator::begin(primitive, PrimIterator::IN_ASSEMBLY);
			primitive = next;
			if (next == NULL)
				return;

			edge = getNextExternalUtil(next, next->getFirstEdge());
		}
	}

	// Advances to the next external edge.
	EdgeIterator& EdgeIterator::operator++()
	{
		Primitive* current = primitive;
		edge = getNextExternalUtil(current, current->getNextEdge(edge));
		if (edge == NULL)
			findEdgeOnNextPrimitive();
		return *this;
	}

	// Starts iteration at the first external edge of the assembly.
	EdgeIterator EdgeIterator::begin(Primitive* p)
	{
		EdgeIterator answer(p, getNextExternalUtil(p, p->getFirstEdge()));
		if (answer.edge == NULL)
			answer.findEdgeOnNextPrimitive();
		return answer;
	}
}
