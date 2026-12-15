// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// dla 2026-12-13 (inactive): 2008-06 native RBX::InstanceHandle ctor(Instance*), linkTo, operatorLess: the rows the link took from the rbxgs util/Handle.cpp member 00594d60.obj of pre5961_pre5871_unplaced.lib (getTarget/empty come from Instance.cpp / RenderScene.cpp objs). Bodies: rbxgs util/Handle.cpp; byte-identical to that member.
#include "util/Handle.h"
#include "v8tree/Instance.h"

namespace RBX
{
	InstanceHandle::InstanceHandle(Instance* target)
		: target(shared_from(target))
	{
	}

	void InstanceHandle::linkTo(boost::shared_ptr<Instance> target)
	{
		this->target = target;
	}

	bool InstanceHandle::operatorLess(const InstanceHandle& other) const
	{
		return this->target < other.target;
	}
}
