// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Primitive2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h
#include "v8world/AssemblyLayout.h"
#include "v8world/SleepStage2008.h"
#include "v8world/IMoving.h"
#include "util/StlExtra.h"

namespace RBX
{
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

	EdgeIterator& EdgeIterator::operator++()
	{
		Primitive* current = primitive;
		edge = getNextExternalUtil(current, current->getNextEdge(edge));
		if (edge == NULL)
			findEdgeOnNextPrimitive();
		return *this;
	}

	EdgeIterator EdgeIterator::begin(Primitive* p)
	{
		EdgeIterator answer(p, getNextExternalUtil(p, p->getFirstEdge()));
		if (answer.edge == NULL)
			answer.findEdgeOnNextPrimitive();
		return answer;
	}
}

namespace RBX
{
	// 005e5f30 ??0SleepInfo@RBX@@QAE@XZ (registry): state = 2 (WAKE_PENDING), sleepCount = 0, then the
	// RunningAverageState default (Vector3 zero, Quaternion 0,0,0,1: fldz stores +0x8..+0x1c, fld1 +0x20).
	SleepInfo::SleepInfo() : state(Sim::WAKE_PENDING), sleepCount(0) {}
}

#undef _RELEASEASSERT

namespace RBX
{
	class Edge;
	class MotorJoint;
}

typedef bool (*MotorJointLess)(const RBX::MotorJoint*, const RBX::MotorJoint*);

template void std::_Sort<RBX::MotorJoint**, int, MotorJointLess>(
    RBX::MotorJoint**, RBX::MotorJoint**, int, MotorJointLess);

template void G3D::Array<RBX::Edge*>::resize(int, bool);
template void G3D::Array<RBX::Edge*>::append(RBX::Edge* const&);

#undef _RELEASEASSERT     // INFERRED: 005e5200 fastRemoveShort has no assert code in the 2008 binary
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h

namespace RBX
{
	SimJob* Clump::getSimJob()
	{
		return simJob;
	}

	bool Clump::computeCanSleep() const
	{
		for (PrimIterator it = PrimIterator::begin(rootPrimitive, PrimIterator::IN_ASSEMBLY); *it != NULL; ++it)
		{
			if (!(*it)->getCanCollide())
			{
				return false;
			}
		}
		return true;
	}

	Body* Clump::getBody()
	{
		return rootPrimitive->getBody();
	}

	void Clump::notifyMoved()
	{
		for (PrimIterator it = PrimIterator::begin(rootPrimitive, PrimIterator::IN_ASSEMBLY); *it != NULL; ++it)
		{
			(*it)->getOwner()->notifyMoved();
		}
	}

	void Clump::putInKernel(Kernel* kernel)
	{
		IPipelined::putInKernel(kernel);
	}

	void Clump::removeFromKernel()
	{
		IPipelined::removeFromKernel();
	}

	void Clump::setSleepInfo(SleepInfo* value)
	{
		sleepInfo = value;
	}

	Assembly* Clump::getRootAssembly()
	{
		return parent != NULL ? parent->getRootAssembly() : static_cast<Assembly*>(this);
	}

	void Clump::onPrimitivesChanged()
	{
		externalEdgesDirty = true;
		maxRadius.setDirty();
		canSleep.setDirty();

		if (parent != NULL)
		{
			parent->onPrimitivesChanged();
		}
	}

	void Clump::setAssembly(Assembly* value)
	{
		assembly = value;

		for (unsigned int i = 0; i < children.size(); i++)
		{
			children[i]->setAssembly(value);
		}
	}

	void Clump::onPrimitiveCanSleepChanged(Primitive* p)
	{
		canSleep.setDirty();
	}

	// 005e6790 (INFERRED name): removePrimitiveImp 005e5ff0, then onPrimitivesChanged (inlined one level, 005e62a0 for
	void Clump::removePrimitive(Primitive* p)
	{
		removePrimitiveImp(p);
		onPrimitivesChanged();
	}

	// 005e67c0 (AssemblyLayout.h INFERRED name addRigidChild, cdecl (parent, joint,
	void Clump::addRigidChild(Primitive* parent, Joint* j, Primitive* child)
	{
		Clump* clump = parent->getClump();

		child->setClump(clump);
		child->getBody()->setParent(parent->getBody());

		clump->onPrimitivesChanged();

		child->getBody()->setMeInParent(static_cast<RigidJoint*>(j)->getChildInParent(parent, child));
	}

	void Assembly::addMotorChild(Primitive* parent, MotorJoint* m, Primitive* child)
	{
		child->getClump()->setParent(parent->getClump());
		child->getBody()->setParent(parent->getBody());
		child->getBody()->setMeInParent(m->resetLink());
	}

	void Clump::setParent(Clump* newParent)
	{
		if (newParent != parent)
		{
			if (parent != NULL)
			{
				fastRemoveShort(parent->children, static_cast<Assembly*>(this));
				parent->onPrimitivesChanged();
			}

			parent = newParent;

			if (parent != NULL)
			{
				parent->addChild(static_cast<Assembly*>(this));
			}

			setAssembly(getRootAssembly());
			onPrimitivesChanged();
		}
	}

	Clump::~Clump()
	{
		removePrimitive(rootPrimitive);

		while (children.size() != 0)
		{
			children.back()->setParent(NULL);
		}

		setParent(NULL);
	}

	Clump::Clump(Primitive* root)
	    : externalEdgesDirty(true),
	      sleepInfo(NULL),
	      rootPrimitive(root),
	      parent(NULL),
	      simJob(NULL),
	      sleepStepId(-1),
	      sleepStepCount(-1),
	      maxRadius(this, &Clump::computeMaxRadius),
	      canSleep(this, &Clump::computeCanSleep)
	{
		assembly = static_cast<Assembly*>(this);
		Primitive* p = rootPrimitive; // the target keeps the reloaded +0x1c in edi across setClump
		p->setClump(this);
		p->getBody()->setParent(NULL);
		onPrimitivesChanged();
	}

	// 005e5ff0 (INFERRED name): every clump child of p first (PrimIterator::findFirstChild 00647540 IN_CLUMP, recursion
	void Clump::removePrimitiveImp(Primitive* p)
	{
		Primitive* child;
		while ((child = PrimIterator::findFirstChild(p, PrimIterator::IN_CLUMP)) != NULL)
		{
			removePrimitiveImp(child);
			onPrimitivesChanged();
		}
		p->getBody()->setParent(NULL);
		p->setClump(NULL);
	}

	bool lessAssembly(const Assembly* a0, const Assembly* a1)
	{
		if (a0 == a1)
		{
			return false;
		}

		if (a0->getRootPrimitive() == a1->getRootPrimitive())
		{
			return false;
		}

		return Guid::compare(&a0->getRootPrimitive()->getGuid(), &a1->getRootPrimitive()->getGuid()) == -1;
	}

	Joint* Clump::getJointToParent(Primitive* p)
	{
		Joint* joint = p->getFirstJoint();

		while (joint != NULL)
		{
			if (joint->getActive())
			{
				Primitive* other = joint->getPrimitive(0);

				if (p == other)
				{
					other = joint->getPrimitive(1);
				}

				if (other == NULL || p->getBody()->getParent() == other->getBody())
				{
					return joint;
				}
			}

			joint = p->getNextJoint(joint);
		}

		return NULL;
	}

	bool Clump::getAnchored() const
	{
		return rootPrimitive->getAnchor();
	}

	unsigned int Clump::numMotors() const
	{
		unsigned int answer = 0;
		Joint* joint = getJointToParent(rootPrimitive);

		if (static_cast<Edge*>(joint)->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT)
		{
			answer = 1;
		}

		for (unsigned int i = 0; i < children.size(); i++)
		{
			answer += children[i]->numMotors();
		}

		return answer;
	}

	const MotorJoint* Clump::getMotorImp(unsigned int& motorId) const
	{
		Joint* joint = getJointToParent(rootPrimitive);

		if (static_cast<Edge*>(joint)->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT)
		{
			if (motorId == 0)
			{
				return static_cast<MotorJoint*>(joint);
			}

			motorId--;
		}

		for (unsigned int i = 0; i < children.size(); i++)
		{
			const MotorJoint* motor = children[i]->getMotorImp(motorId);

			if (motor != NULL)
			{
				return motor;
			}
		}

		return NULL;
	}

	MotorJoint* Assembly::getMotor(unsigned int index)
	{
		unsigned int i = index;

		return const_cast<MotorJoint*>(getMotorImp(i));
	}

	float Clump::computeMaxRadius() const
	{
		float answer = 0;
		G3D::Vector3 offsetCenter = rootPrimitive->getBody()->getBranchCofmPos();

		for (PrimIterator it = PrimIterator::begin(rootPrimitive, PrimIterator::IN_ASSEMBLY); *it != NULL; ++it)
		{
			Primitive* primitive = *it;

			G3D::Vector3 offset = primitive->getBody()->getCoordinateFrame().translation - offsetCenter;
			G3D::Vector3 extent = Math::vector3Abs(offset);

			answer = std::max(answer, (extent + primitive->getGeometry()->getGridSize() * 0.5f).magnitude());
		}

		return answer;
	}

	// 005e6ba0 (INFERRED name): every external edge of the assembly (EdgeIterator::begin 00647730 from the root, ++
	void Clump::computeExternalEdges(G3D::Array<Edge*>& edges)
	{
		EdgeIterator it = EdgeIterator::begin(rootPrimitive);
		EdgeIterator stop = EdgeIterator::end(); // the target keeps end() in ebx / ebp across the loop

		for (; it != stop; ++it)
		{
			edges.append(*it);
		}
	}

	// 005e6c70 (INFERRED name): when externalEdgesDirty (+0x14), externalEdges (+0x8) resize(0, false) 005e6540 and
	const G3D::Array<Edge*>& Clump::getExternalEdges()
	{
		if (externalEdgesDirty)
		{
			externalEdges.fastClear();
			computeExternalEdges(externalEdges);
		}

		externalEdgesDirty = false;
		return externalEdges;
	}

	void Clump::addChild(Assembly* child)
	{
		children.push_back(child);
		std::sort(children.begin(), children.end(), lessAssembly);
	}

	RBX::PrimIterator Assembly::assemblyPrimBegin(void) const
	{
		return PrimIterator::begin(getRootPrimitive(), PrimIterator::IN_ASSEMBLY);
	}

	RBX::PrimIterator Assembly::assemblyPrimEnd(void) const
	{
		return PrimIterator::end(PrimIterator::IN_ASSEMBLY);
	}

	Assembly* Assembly::otherAssembly(Edge* e) const
	{
		Assembly* assembly0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* assembly1 = e->getPrimitive(1)->getAssemblyNoCheck();

		return assembly0 != this ? assembly0 : assembly1;
	}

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
}
