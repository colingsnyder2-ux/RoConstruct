// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/RenderBaseMesh.h"

namespace RBX
{
	namespace RenderBase
	{
		extern bool g3dVarDirty; // original 009738a1

		void Mesh::sendGeometry(const Level* level, G3D::RenderDevice* rd)
		{
			debugAssert(rd); // INFERRED disabled invariant in original release code.
			if (g3dVarDirty)
				return;
			if (!level)
				return;
			int size = level->indexArray.size();
			if (size > 0)
				rd->sendIndices(level->primitive, level->indexArray);
		}

		void Mesh::endRender(G3D::RenderDevice* rd)
		{
			if (g3dVarDirty)
				return;
			rd->endIndexedPrimitives();
			debugAssert(rd); // INFERRED disabled invariant in original release code.
		}
	}
}
