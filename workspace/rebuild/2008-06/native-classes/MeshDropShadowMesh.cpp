// native-flags: /I{headers}/_scratch_mesh /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 RBX::RenderBase::Mesh::dropShadowMesh() const 00502a40 (inactive evidence).
// Body: copies the ReferenceCountedPointer at +0x48 (shadowSurface +0x18 + dropShadowGeometry +0x30) to the hidden result.
// INFERRED: name/declaration from scratch ViewNew/RenderBaseMesh.h (donor Mesh::dropShadowMesh).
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
