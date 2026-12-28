#pragma once
// JointSort: ordering of joints by weight, used by the joint and tree stages.
namespace RBX
{
	class Joint;
	class JointSort
	{
	public:
		static bool lighterJoint(const Joint* a, const Joint* b);
	};
}
