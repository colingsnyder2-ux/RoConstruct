// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 Ogre::RbxSubEntity::setSubMesh(SubMesh*) 004208f0: mov [ecx+0x54], arg; ret 4 (inactive evidence).
// INFERRED: +0x54 is the imported SubEntity::mSubMesh (lod 0), see RbxSubEntity2008.h.
#include "AppUnit67C_2008/RbxSubEntity2008.h"

namespace Ogre
{
	void RbxSubEntity::setSubMesh(SubMesh* subMesh)
	{
		mSubMesh = subMesh;
	}
}
