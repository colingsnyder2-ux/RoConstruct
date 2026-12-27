// PrimIterator.cpp
// Walks the parts of a clump or assembly tree and the edges leading outside it.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Primitive2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#define NATIVE_CLUMP_DECL
#include "v8world/AssemblyLayout.h"

namespace RBX
{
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
	RBX::Primitive* PrimIterator::findNextSibling(Primitive* parent, Primitive* child, SearchType searchType)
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
