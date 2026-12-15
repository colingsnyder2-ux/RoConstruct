// native-flags: /Od /Ob0 /GS /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// roc-cl: 21022
// roc-flags: /Od /Ob0 /GS /EHsc /MD
// Batch 51: native-flags now match the block's real /Od /Ob0 /GS build (they were /O2 /Ob2 /Oy, so none of the rows matched):
// with them every row 00551b30..00551f29, including both scalar deleting destructors 00551d50 / 00551f00 and
// ~Render::TextureProxy 00551db0, is byte-exact.
// RBX::TextureProxyBase and the (TextureManager&, name, tiled) constructors of Render::TextureProxy /
// RenderNew::TextureProxy (2008-06, inactive native recovery).
//
// These bodies sit in an unoptimized (/Od /GS) block of the image, 00551b30..00551f2f, next to the texture-proxy
// factories 00551920 / 00551a30 (not recovered here: they select on an unnamed global 00942ec4). The optimized RenderLib
// units call them out of line (007ade34 / 007b8474 -> 00551bf0, 007b8fc1 -> 00551b30, 007ae4c1 -> 00551e30).
#include "RenderLib/TextureProxy2008.h"

namespace RBX
{
	TextureProxyBase::TextureProxyBase()
		: intProperty(1),
		  floatProperty(1.0f)
	{
	}

	void TextureProxyBase::setIntProperty(int value)
	{
		intProperty = value;
	}

	int TextureProxyBase::getIntProperty() const
	{
		return intProperty;
	}

	void TextureProxyBase::setFloatProperty(float value)
	{
		floatProperty = value;
	}

	float TextureProxyBase::getFloatProperty() const
	{
		return floatProperty;
	}

	namespace Render
	{
		TextureProxy::TextureProxy(G3D::TextureManager& textureManager, const std::string& filename, bool tiled)
			: loaded(false),
			  textureManager(&textureManager),
			  tiled(tiled)
		{
			this->filename = filename;
		}
	}

	namespace RenderNew
	{
		TextureProxy::TextureProxy(G3D::TextureManager& textureManager, const std::string& filename, bool tiled)
			: loaded(false),
			  textureManager(&textureManager),
			  tiled(tiled)
		{
			this->filename = filename;
		}
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class G3D::ReferenceCountedPointer<RBX::RenderNew::TextureProxy>;
