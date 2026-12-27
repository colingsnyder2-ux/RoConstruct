// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: RBX::HUMAN::Dead::sub_00666da0 (placeholder name for 00666da0)
#define NATIVE_SIMJOB_PENDING
#include "humanoid/HumanoidStates3.h"

void* RBX::HUMAN::Dead::sub_00666da0(unsigned int flags)
{
	this->Dead::~Dead();
	if (flags & 1)
		operator delete(this);
	return this;
}

// INFERRED: scalar deleting destructor of a HumanoidState subclass (two vptrs, +0/+4); the base destructor takes only ecx, so it is __fastcall with one parameter (no edx zeroing).
