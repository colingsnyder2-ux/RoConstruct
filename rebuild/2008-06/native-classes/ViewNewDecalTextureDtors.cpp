// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 RBX::ViewNew::Decal::~Decal 004e8550 / Texture::~Texture 004e85f0 (inactive evidence): empty bodies; the exe sets the
// vtable (00826ef8 / 00826f2c), destroys the two scoped_connections (+0xf4, +0xe0) and the shared_ptr at +0xd8, then ~PartChunk 004e8250.
#include "ViewNew/PartChunk.h"
#include "RenderLib/Material2008.h"

namespace RBX
{
	namespace ViewNew
	{
		Decal::~Decal()
		{
		}

		Texture::~Texture()
		{
		}
	}
}
