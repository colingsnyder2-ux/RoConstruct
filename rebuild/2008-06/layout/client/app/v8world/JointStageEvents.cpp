// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include <algorithm>
#include <G3D/g3dmath.h>
#include "AppUnit668/TreeStage.h"
#include "AppUnit66C/AssemblyStage.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "util/Guid.h"
#include "v8world/JointStage2008.h"
#include "v8world/ClumpStage.h"
#include <vector>

namespace RBX
{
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

	int biggerJointGuid(const Joint* j0, const Joint* j1)
	{
		const Guid* guid0 = &j0->getPrimitive(0)->getGuid();
		const Guid* other0 = &j1->getPrimitive(0)->getGuid();
		const Guid* guid1 = j0->getPrimitive(1) != NULL ? &j0->getPrimitive(1)->getGuid() : NULL;
		const Guid* other1 = j1->getPrimitive(1) != NULL ? &j1->getPrimitive(1)->getGuid() : NULL;

		return Guid::compare(guid0, guid1, other0, other1);
	}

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
		static bool lighterJoint(const Joint* a, const Joint* b); // 00668e20
	};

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
}

#undef _RELEASEASSERT

namespace RBX
{
	// 006685b0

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
