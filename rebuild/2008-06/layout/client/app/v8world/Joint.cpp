// Joint.cpp
// Base joint: the two connected primitives and their joint frames.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joint.h"
#include "v8world/Primitive.h"
#include "v8world/World.h"
#include "util/Math.h"

namespace RBX
{
	Joint::Joint(Primitive* prim0, Primitive* prim1, const G3D::CoordinateFrame& _jointCoord0,
	    const G3D::CoordinateFrame& _jointCoord1)
	    : Edge(prim0, prim1),
	      jointOwner(NULL),
	      active(false)
	{
		jointCoord0 = Math::snapToGrid(_jointCoord0, 0.1f);
		jointCoord1 = Math::snapToGrid(_jointCoord1, 0.1f);
	}

	Joint::Joint() : Edge(NULL, NULL), jointOwner(NULL), active(false), jointCoord0(), jointCoord1() {}

	Joint::~Joint() {}

	// Changes a connected primitive, telling the world before and after.
	void Joint::setPrimitive(int i, Primitive* p)
	{
		if (p != getPrimitive(i))
		{
			World* world = getWorld();
			if (world && getPrimitive(i))
				world->onJointPrimitiveNulling(this, getPrimitive(i));
			Edge::setPrimitive(i, p);
			if (world && p)
				world->onJointPrimitiveSet(this, p);
		}
	}

	// Changes one joint frame and tells the world.
	void Joint::setJointCoord(int i, const G3D::CoordinateFrame& c)
	{
		if (c != getJointCoord(i))
		{
			if (i == 0)
				jointCoord0 = c;
			else
				jointCoord1 = c;

			World* world = getWorld();
			if (world)
			{
				world->removeJoint(this);
				world->insertJoint(this);
			}
		}
	}

	bool Joint::canBuildJointLoose(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.05f, 0.05f);
	}

	bool Joint::canBuildJointTight(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.01f, 0.01f);
	}

	IJointOwner* Joint::getJointOwner() const
	{
		return jointOwner;
	}

	bool Joint::canBuildJoint(
	    Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1, float angleMax, float planarMax)
	{
		if (!Math::fuzzyAxisAligned(p0->getCoordinateFrame().rotation, p1->getCoordinateFrame().rotation, angleMax))
			return false;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);
		if (!Face::hasOverlap(f0, f1, 0.35f))
			return false;

		if (!Face::overlapWithinPlanes(f0, f1, planarMax))
			return false;

		return true;
	}

	void Joint::setJointOwner(IJointOwner* value)
	{
		jointOwner = value;
	}

	// Reports whether both attachment frames coincide in the world.
	bool RigidJoint::isAligned()
	{
		G3D::CoordinateFrame c0 = getPrimitive(0)->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame c1 = getPrimitive(1)->getCoordinateFrame() * jointCoord1;
		return Math::fuzzyEq(c0, c1, 1e-5f, 1e-5f);
	}

	// Returns where the moving part must be to line up with the stationary one.
	G3D::CoordinateFrame RigidJoint::align(Primitive* pMove, Primitive* pStay)
	{
		const G3D::CoordinateFrame& cMove = getJointCoord(pMove == getPrimitive(0) ? 0 : 1);
		const G3D::CoordinateFrame& cStay = getJointCoord(pStay == getPrimitive(0) ? 0 : 1);
		G3D::CoordinateFrame jointWorld = pStay->getCoordinateFrame() * cStay;
		return jointWorld * cMove.inverse();
	}

	// Builds both attachment frames from the first part's face.
	void RigidJoint::faceIdToCoords(
	    Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1, G3D::CoordinateFrame& c0, G3D::CoordinateFrame& c1)
	{
		c0 = p0->getFaceCoordInObject(nId0);
		G3D::CoordinateFrame jointInWorld = p0->getCoordinateFrame() * c0;
		c1 = p1->getCoordinateFrame().toObjectSpace(jointInWorld);
	}

	// Returns the child's frame relative to the parent through the joint.
	G3D::CoordinateFrame RigidJoint::getChildInParent(Primitive* parent, Primitive* child)
	{
		const G3D::CoordinateFrame& c0 = getJointCoord(parent == getPrimitive(0) ? 0 : 1);
		const G3D::CoordinateFrame& c1 = getJointCoord(child == getPrimitive(0) ? 0 : 1);

		return c0 * c1.inverse();
	}
}

#include "v8world/MechanismTracker.h"
#include "v8world/SimJob.h"
#include "util/StlExtra.h"
#include "v8world/AssemblyLayout.h"

namespace RBX
{
	// True if attached to a simulation job.
	bool MechanismTracker::tracking()
	{
		if (this->simJob)
			return true;
		return false;
	}

	// Returns the simulation job of a primitive's assembly, or null.
	SimJob* SimJob::getSimJobFromPrimitive(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return assembly->getSimJob();
		return 0;
	}

	SimJob::SimJob() {}

	AssemblySimJob::AssemblySimJob(Assembly* assembly) : assembly(assembly) {}

	// Detaches from the current simulation job.
	void MechanismTracker::stopTracking()
	{
		if (simJob)
		{
			fastRemoveShort(simJob->mechanisms, this);
			simJob = NULL;
		}
	}

	SimJob* MechanismTracker::getSimJob()
	{
		return simJob;
	}

	// Moves the tracker to another simulation job.
	void MechanismTracker::setSimJob(SimJob* job)
	{
		stopTracking();
		if (job)
		{
			job->mechanisms.push_back(this);
			simJob = job;
		}
	}

	// Moves every tracker from one job to another.
	void SimJob::transferMechanisms(SimJob* from, SimJob* to)
	{
		while (!from->mechanisms.empty())
		{
			from->mechanisms.back()->setSimJob(to);
		}
	}
}

#include "v8world/IPipelined.h"
#include "v8kernel/Kernel.h"

namespace RBX
{
	// Walks up or down the stage chain to the requested stage type.
	IStage* IPipelined::getStage(IStage::StageType stageType) const
	{
		IStage* stage = currentStage;
		while (stage->getStageType() != stageType)
		{
			stage = static_cast<int>(stage->getStageType()) > static_cast<int>(stageType) ? stage->getUpstream()
			                                                                              : stage->getDownstream();
		}
		return stage;
	}

	void IPipelined::removeFromPipeline(IStage*)
	{
		currentStage = NULL;
	}

	void IPipelined::putInKernel(Kernel* kernel)
	{
		currentStage = kernel;
	}

	void IPipelined::putInPipeline(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::putInStage(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::removeFromStage(IStage*)
	{
		currentStage = currentStage->getUpstream();
	}

	Kernel* IPipelined::getKernel() const
	{
		return static_cast<Kernel*>(getStage(static_cast<IStage::StageType>(7)));
	}

	void IPipelined::removeFromKernel()
	{
		currentStage = currentStage->getUpstream();
	}
}
