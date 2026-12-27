// Clump.cpp
// Clumps and assemblies: groups of rigidly joined parts and their motor-linked children.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Primitive2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/SleepStage2008.h"
#include "v8world/IMoving.h"
#include "util/StlExtra.h"

namespace RBX
{
	// 005e5f30
	SleepInfo::SleepInfo() : state(Sim::WAKE_PENDING), sleepCount(0) {}

	SleepInfo::~SleepInfo() {}
}

typedef bool (*MotorJointLess)(const RBX::MotorJoint*, const RBX::MotorJoint*);

namespace RBX
{
	SimJob* Clump::getSimJob()
	{
		return simJob;
	}

	// A clump may sleep only if every part in the assembly can collide.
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

	// Tells every part owner in the assembly that it moved.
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

	// Invalidates cached size and sleep data up the parent chain.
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

	// Assigns the assembly to this clump and all its children.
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

	// Adds a rigidly jointed primitive to the parent's clump and fixes its body offset.
	// 005e67c0 (AssemblyLayout.h INFERRED name addRigidChild, cdecl (parent, joint,
	void Clump::addRigidChild(Primitive* parent, Joint* j, Primitive* child)
	{
		Clump* clump = parent->getClump();

		child->setClump(clump);
		child->getBody()->setParent(parent->getBody());

		clump->onPrimitivesChanged();

		child->getBody()->setMeInParent(static_cast<RigidJoint*>(j)->getChildInParent(parent, child));
	}

	// Attaches a child clump and body to its parent through a motor.
	void Assembly::addMotorChild(Primitive* parent, MotorJoint* m, Primitive* child)
	{
		child->getClump()->setParent(parent->getClump());
		child->getBody()->setParent(parent->getBody());
		child->getBody()->setMeInParent(m->resetLink());
	}

	// Moves this clump under a new parent, updating both child lists.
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

	// Detaches its root part, children and parent.
	Clump::~Clump()
	{
		removePrimitive(rootPrimitive);

		while (children.size() != 0)
		{
			children.back()->setParent(NULL);
		}

		setParent(NULL);
	}

	// Creates a clump around a root part.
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

	// Recursively removes a primitive and its clump children from the clump.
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

	// Orders assemblies by their root part's GUID.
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

	void Clump::updateRigidChild(Primitive* parent, Joint* j, Primitive* child)
	{
		child->getBody()->setMeInParent(static_cast<RigidJoint*>(j)->getChildInParent(parent, child));
	}

	// Finds the active joint connecting a part toward its parent.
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

	// Counts motor joints in this clump and its children.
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

	// Finds the motor joint with the given index by walking the clump tree.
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

	// Computes the radius around the centre of mass that encloses all parts.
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

	// Collects all edges leaving the clump.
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

	// Returns the clump's external edges, rebuilding the cache if dirty.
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

	// Returns the assembly on the other side of an edge.
	Assembly* Assembly::otherAssembly(Edge* e) const
	{
		Assembly* assembly0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* assembly1 = e->getPrimitive(1)->getAssemblyNoCheck();

		return assembly0 != this ? assembly0 : assembly1;
	}
}
