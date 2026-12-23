// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#include <sstream>
#include "RenderLib/TextureProxy2008.h"

namespace RBX
{
	namespace RenderNew
	{
		G3D::Vector2 TextureProxy::getSize()
		{
			G3D::Vector2 out;
			if (!ogreTexture.isNull())
			{
				out.x = ogreTexture->getWidth();
				out.y = ogreTexture->getHeight();
			}
			else
			{
				out.y = 0.0f;
				out.x = 0.0f;
			}
			return out;
		}

		TextureProxy::TextureProxy(const std::string& name)
			: loaded(false)
		{
			filename = name;
		}

		TextureProxy::TextureProxy(G3D::ReferenceCountedPointer<TextureProxy> root)
			: loaded(false),
			  textureManager(NULL),
			  root(root)
		{
			this->filename = "";
		}

		TextureProxyBaseRef TextureProxy::shade(const G3D::Color3& color, const TextureProxyBaseRef& base)
		{
			TextureProxy* baseTex = dynamic_cast<TextureProxy*>(base.getPointer());
			TextureProxy* newTex = new TextureProxy(baseTex);
			newTex->textureManager = textureManager;
			newTex->root = baseTex;
			newTex->shadeColor = color;
			newTex->shadeTexture = this;
			return newTex;
		}

		TextureProxy::~TextureProxy()
		{
		}

		MegaTextureProxy::MegaTextureProxy(G3D::TextureManager& textureManager, const std::string& filename)
			: TextureProxy(textureManager, filename, false),
			  scalar(0.0f)
		{
		}
	}
}
