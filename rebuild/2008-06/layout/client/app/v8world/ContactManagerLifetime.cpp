// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8world/ContactManager.h"
#include "v8world/SpatialHash2008.h" // the 0x8c-byte SpatialHash: ContactManager() 0060d260 allocates `push 0x8c`

namespace RBX
{
	ContactManager::ContactManager(World* value) : spatialHash(new SpatialHash(value, this)), world(value) {}

	ContactManager::~ContactManager()
	{
		delete spatialHash;
	}

	void ContactManager::onPrimitiveAdded(Primitive* p)
	{
		spatialHash->onPrimitiveAdded(p);
	}

	void ContactManager::onPrimitiveRemoved(Primitive* p)
	{
		spatialHash->onPrimitiveRemoved(p);
	}
}

namespace RBX
{
	// 0060cc60
	void ContactManager::stepWorld(const G3D::Array<Primitive*>& primitives)
	{
		spatialHash->onPrimitivesExtentsChanged(primitives);
	}
}
