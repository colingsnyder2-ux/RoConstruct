// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native ContactManager forwarder 0060cc60 and SpatialHash 0065abf0 (inactive): batch variant of
// onPrimitiveExtentsChanged over a G3D::Array<Primitive*>.
#include "v8world/ContactManager2008.h"
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	// 0060cc60
	void ContactManager::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		spatialHash->onPrimitivesExtentsChanged(primitives);
	}

	// 0065abf0
	void SpatialHash::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		for (int i = 0; i < primitives.size(); i++)
			onPrimitiveExtentsChanged(primitives[i], primitives[i]->fuzzyExtents);
	}
}
