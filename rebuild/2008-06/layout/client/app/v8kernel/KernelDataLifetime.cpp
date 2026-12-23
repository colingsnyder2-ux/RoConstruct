// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#define NATIVE_PRIMITIVE_NATIVE_BODY
#include <G3D/Array.h>
#include "v8kernel/Connector2008.h"
#include "v8kernel/KernelData2008.h"

namespace RBX
{
	KernelData::KernelData() {}

	inline KernelData::~KernelData() {}

	void _force_kd_dtor(KernelData* p)
	{
		p->~KernelData();
	}
}
