// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/SleepStage2008.h"
#include <algorithm>
#include <G3D/Array.h>

namespace RBX
{
	// 005e5f30 ??0SleepInfo@RBX@@QAE@XZ (registry): state = 2 (WAKE_PENDING), sleepCount = 0, then the
	// RunningAverageState default (Vector3 zero, Quaternion 0,0,0,1: fldz stores +0x8..+0x1c, fld1 +0x20).
	SleepInfo::SleepInfo()
		: state(Sim::WAKE_PENDING),
		  sleepCount(0)
	{
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	class Edge;
	class MotorJoint;
}

typedef bool (*MotorJointLess)(const RBX::MotorJoint*, const RBX::MotorJoint*);

template void std::_Sort<RBX::MotorJoint**, int, MotorJointLess>(RBX::MotorJoint**, RBX::MotorJoint**, int, MotorJointLess);

template void G3D::Array<RBX::Edge*>::resize(int, bool);
template void G3D::Array<RBX::Edge*>::append(RBX::Edge* const&);
