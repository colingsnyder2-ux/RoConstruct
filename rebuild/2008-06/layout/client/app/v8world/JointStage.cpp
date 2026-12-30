// JointStage.cpp
// IWorldStage, JointStage, and MultiJoint.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joint.h"
#include "v8world/ContactManager.h"
#include "v8world/SleepStage.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DebugSettings.h"
#include "v8kernel/Kernel.h"
#include "v8world/SpatialHash.h"
#include "v8world/SimJobStage.h"
#include "v8world/ClumpStage.h"
#include "v8world/JointStage.h"
#include <intrin.h>
#include "v8world/Ball.h"
#include "v8world/Block.h"


namespace RBX
{
	void IWorldStage::onEdgeAdded(Edge* e)
	{
		e->putInPipeline(this);
		getDownstreamWS()->onEdgeAdded(e);
	}

	void IWorldStage::onEdgeRemoving(Edge* e)
	{
		getDownstreamWS()->onEdgeRemoving(e);
		e->removeFromStage(this);
	}

	int IWorldStage::getMetric(MetricType metricType)
	{
		return getDownstreamWS()->getMetric(metricType);
	}

	JointStage::JointStage(IStage* upstream, World* world) : IWorldStage(upstream, new ClumpStage(this, world), world)
	{
	}

	IStage::StageType JointStage::getStageType()
	{
		return JOINT_STAGE;
	}

	JointStage::~JointStage() {}

	// Reports whether both ends of an edge have passed this stage.
	bool JointStage::edgeHasPrimitivesDownstream(Edge* e)
	{
		Primitive* p0 = e->getPrimitive(0);
		Primitive* p1 = e->getPrimitive(1);
		if (p0->inPipeline() && p1->inPipeline() && p0->downstreamOfStage(this) && p1->downstreamOfStage(this))
			return true;
		return false;
	}

	// Records a joint as incomplete and indexes it by each primitive it connects.
	// INFERRED: 00668850 calls insertToListAndMap 00668340 out of line
	__declspec(noinline) void JointStage::insertToListAndMap(Edge* e)
	{
		Joint* j = rbx_static_cast<Joint*>(e);
		incompleteJoints.insert(j);
		if (Primitive* p0 = j->getPrimitive(0))
			jointMap.insert(std::make_pair(p0, j));
		if (Primitive* p1 = j->getPrimitive(1))
			jointMap.insert(std::make_pair(p1, j));
	}

	// Removes one part-to-joint entry from the lookup map.
	void JointStage::removeFromMap(Joint* j, Primitive* p)
	{
		do
		{
			if (p == NULL)
				break;
			JointMap::iterator pos;
			for (pos = jointMap.lower_bound(p); pos != jointMap.upper_bound(p); ++pos)
			{
				if (pos->second == j)
				{
					jointMap.erase(pos);
					return;
				}
			}
		} while (0);
	}

	// The part's current stage, read from memory again.
	// INFERRED: the cast and the barrier stand for edgeHasPrimitivesDownstream inlined into onPrimitiveAdded 006685b0, which reads
	// this stage's type before the first part's; the plain call compiles to the other order.
	static IStage* rereadStage(IPipelined* p)
	{
		_ReadWriteBarrier();
		return *reinterpret_cast<IStage**>(reinterpret_cast<char*>(p) + 4);
	}

	static bool isDownstream(IStage* current, JointStage* stage)
	{
		return (int)current->getStageType() > (int)stage->getStageType();
	}

	// Returns true if both ends of an edge are ready further down the pipeline.
	static bool bothEndsDownstream(JointStage* stage, Edge* e)
	{
		Primitive* prim0 = e->getPrimitive(0);
		Primitive* prim1 = e->getPrimitive(1);
		return prim0->inPipeline() && prim1->inPipeline() && isDownstream(rereadStage(prim0), stage) &&
		       prim1->downstreamOfStage(stage);
	}

	// Adds a primitive and passes on any joints whose other end is ready.
	void JointStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInPipeline(this);

		static_cast<ClumpStage*>(getDownstream())->onPrimitiveAdded(p);

		std::vector<Joint*> jointsToPush;

		JointMap::iterator pos;

		for (pos = jointMap.Base::lower_bound(p); pos != jointMap.upper_bound(p); ++pos)
		{
			if (bothEndsDownstream(this, pos->second))
			{
				jointsToPush.push_back(pos->second);
			}
		}

		for (unsigned int i = 0; i < jointsToPush.size(); ++i)
		{
			Joint* j = jointsToPush[i];

			incompleteJoints.erase(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));

			getDownstreamWS()->onEdgeAdded(j);
		}
	}

	// Passes a ready edge downstream, otherwise stores it as incomplete.
	void JointStage::onEdgeAdded(Edge* e)
	{
		e->putInStage(this);
		if (edgeHasPrimitivesDownstream(e))
			getDownstreamWS()->onEdgeAdded(e);
		else
			insertToListAndMap(e);
	}

	// Removes an edge from downstream or from the waiting lists.
	void JointStage::onEdgeRemoving(Edge* e)
	{
		if (e->downstreamOfStage(this))
		{
			getDownstreamWS()->onEdgeRemoving(e);
		}
		else
		{
			Joint* j = rbx_static_cast<Joint*>(e);
			incompleteJoints.erase(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));
		}
		e->removeFromStage(this);
	}

	// Pulls a part's joints back into this stage before the part leaves.
	void JointStage::onPrimitiveRemoving(Primitive* p)
	{
		std::vector<Joint*> moveJoints;

		for (Joint* j = p->getFirstJoint(); j; j = p->getNextJoint(j))
		{
			if (j->getJointType() != Joint::ANCHOR_JOINT && j->getJointType() != Joint::FREE_JOINT &&
			    j->downstreamOfStage(this))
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

namespace RBX
{
	// Clears the point and connector slots.
	void MultiJoint::init(int numBreaking)
	{
		numBreakingConnectors = numBreaking;
		numConnector = 0;

		for (int i = 0; i < 4; i++)
		{
			point[(i * 2)] = NULL;
			point[(i * 2) + 1] = NULL;
			connector[i] = NULL;
		}
	}

	MultiJoint::MultiJoint(int numBreaking) : Joint()
	{
		init(numBreaking);
	}

	MultiJoint::MultiJoint(Primitive* p0, Primitive* p1, const G3D::CoordinateFrame& jointCoord0,
	    const G3D::CoordinateFrame& jointCoord1, int numBreaking)
	    : Joint(p0, p1, jointCoord0, jointCoord1)
	{
		init(numBreaking);
	}

	MultiJoint::~MultiJoint() {}

	void MultiJoint::putInKernel(Kernel* _kernel)
	{
		IPipelined::putInKernel(_kernel);
	}

	// Stores a connector and its points and adds it to the physics kernel.
	void MultiJoint::addToMultiJoint(Point* point0, Point* point1, Connector* _connector)
	{
		point[(numConnector * 2)] = point0;
		point[(numConnector * 2) + 1] = point1;
		connector[numConnector] = _connector;

		getKernel()->insertConnector(_connector);
		++numConnector;
	}

	Point* MultiJoint::getPoint(int id)
	{
		return point[id];
	}

	// Removes and frees all connectors and points.
	void MultiJoint::removeFromKernel()
	{
		for (int i = 0; i < numConnector; i++)
		{
			getKernel()->removeConnector(connector[i]);
			delete connector[i];

			getKernel()->deletePoint(point[(i * 2)]);
			getKernel()->deletePoint(point[(i * 2) + 1]);
			point[(i * 2)] = NULL;
			point[(i * 2) + 1] = NULL;
			connector[i] = NULL;
		}

		numConnector = 0;

		IPipelined::removeFromKernel();
	}

	// Reports whether any breakable connector has broken.
	bool MultiJoint::isBroken() const
	{
		for (int i = 0; i < numBreakingConnectors; i++)
		{
			if (connector[i]->getBroken())
				return true;
		}

		return false;
	}

	float MultiJoint::getJointK()
	{
		return std::min(getPrimitive(0)->getJointK(), getPrimitive(1)->getJointK());
	}
}
