// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/Contact2008.h"
#include "v8world/ContactManager2008.h"

namespace RBX
{
	// 0065aac0; openrbx v8world/SpatialHash.cpp body.
	void SpatialHash::onPrimitiveRemoved(Primitive* p)
	{
		while (p->spatialNodes != NULL)
			destroyNode(p->spatialNodes);
	}
}
