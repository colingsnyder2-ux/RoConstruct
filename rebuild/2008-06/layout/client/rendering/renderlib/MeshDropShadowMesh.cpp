// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/RenderBaseMesh.h"

namespace RBX
{
	namespace RenderBase
	{
		G3D::ReferenceCountedPointer<Mesh::Level> Mesh::dropShadowMesh() const
		{
			return shadowSurface.dropShadowGeometry;
		}
	}
}
