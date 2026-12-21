// =============================================================================
// Assembly_assemblyPrimIterators.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Assembly_assemblyPrimIterators.cpp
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

#undef _RELEASEASSERT // INFERRED: 005e5200 fastRemoveShort has no assert code in the 2008 binary
#include <G3D/Array.h>
#include <G3D/CoordinateFrame.h>
#include "v8world/Primitive2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h
#include "v8world/AssemblyLayout.h"
#include "v8world/IMoving.h"
#include "util/StlExtra.h"
#include "util/Math.h"
#include <algorithm>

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

	// 005e67c0 (registry placeholder func_005e67c0; AssemblyLayout.h INFERRED name addRigidChild, cdecl (parent, joint,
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
}

namespace RBX
{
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
}

namespace RBX
{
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
}

namespace RBX
{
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
