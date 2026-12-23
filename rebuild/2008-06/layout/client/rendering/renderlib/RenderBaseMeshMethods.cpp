// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/RenderBaseMesh.h"

namespace RBX
{
	namespace RenderBase
	{
		const G3D::ReferenceCountedPointer<Mesh::Level> Mesh::detailLevel(float detail) const
		{
			int index = detailIndex(detail);
			return levels[index].getPointer();
		}
	}
}
