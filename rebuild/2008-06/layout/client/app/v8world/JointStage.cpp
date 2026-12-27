// JointStage.cpp
// Physics pipeline stage that holds joints until both their parts are ready.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/JointStage2008.h"
#include "util/RunningAverage.h"
#include "util/Math.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/ClumpStage2008.h"
#include <vector>
#include <intrin.h>

namespace RBX
{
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
	static __forceinline IStage* rereadStage(IPipelined* p)
	{
		_ReadWriteBarrier();
		return *reinterpret_cast<IStage**>(reinterpret_cast<char*>(p) + 4);
	}

	static __forceinline bool isDownstream(IStage* current, JointStage* stage)
	{
		return (int)current->getStageType() > (int)stage->getStageType();
	}

	// Returns true if both ends of an edge are ready further down the pipeline.
	static __forceinline bool bothEndsDownstream(JointStage* stage, Edge* e)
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

	class JointSort
	{
	public:
		static bool lighterJoint(const Joint* a, const Joint* b);
	};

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

	void RunningAverageState::update(const G3D::CoordinateFrame& cofm, float radius)
	{
		position = position * 0.75f + cofm.translation * 0.25f;
		angles = angles * 0.75f + Quaternion(cofm.rotation) * (radius * 0.25f);
	}

	// Reports whether a body has stayed within tolerance of its average pose.
	bool RunningAverageState::withinTolerance(const G3D::CoordinateFrame& cofm, float radius, float tolerance)
	{
		G3D::Vector3 deltaPos = Math::vector3Abs(position - cofm.translation);
		if (Math::maxAxisLength(deltaPos) > tolerance)
			return false;
		Quaternion deltaAngles = Quaternion(cofm.rotation) * radius;
		if ((angles - deltaAngles).maxComponent() > tolerance)
			return false;
		return true;
	}
}
