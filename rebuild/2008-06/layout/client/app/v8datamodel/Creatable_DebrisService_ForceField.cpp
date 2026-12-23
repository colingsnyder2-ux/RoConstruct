// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <stddef.h>
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/ForceField.h"

struct NativeDebrisForceFieldLayout
{
	typedef char DebrisQueue[offsetof(RBX::DebrisService, queue) == 0x130 ? 1 : -1];
	typedef char DebrisMaxItems[offsetof(RBX::DebrisService, maxItems) == 0x150 ? 1 : -1];
	typedef char DebrisTimer[offsetof(RBX::DebrisService, timer) == 0x154 ? 1 : -1];
	typedef char ForceFieldRendered[offsetof(RBX::ForceField, rendered) == 0x140 ? 1 : -1];
	typedef char ForceFieldCycle[offsetof(RBX::ForceField, sparkleCycle) == 0x144 ? 1 : -1];
};

size_t nativeDebrisServiceSize()
{
	return sizeof(RBX::DebrisService);
}

size_t nativeForceFieldSize()
{
	return sizeof(RBX::ForceField);
}

// The original emits these creators in the units that first create each class.
template boost::shared_ptr<RBX::DebrisService> RBX::Creatable<RBX::Instance>::create<RBX::DebrisService>();
template boost::shared_ptr<RBX::ForceField> RBX::Creatable<RBX::Instance>::create<RBX::ForceField>();
