// =============================================================================
// TextureProxy__TextureProxyRenderNew.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/TextureProxyRenderNew.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// RBX::RenderNew::TextureProxy / MegaTextureProxy / BadConversion, optimized RenderLib unit (2008-06, inactive native
// recovery). Image block 007ad9d0..007aee5f; recovered here: getSize 007adb70, stringify(double) 007adbe0 with the
// BadConversion copy constructor 007adcf0, the root constructor 007ade10, shade 007aded0, ~TextureProxy 007ae3b0,
// MegaTextureProxy(TextureManager&, name) 007ae4b0 and its ??_G 007aea40; also TextureProxy(const std::string&) 0066ffb0
// (emitted in the AdornRbxGfx image block, whose createTextureProxy 00670380 is its only caller). resolve 007aec70 /
// MegaTextureProxy::resolve 007ae4e0 are exact in TextureProxyResolve2008.cpp / MegaTextureProxyResolve2008.cpp (batch 42
// check); the shading helpers 007ad9d0 / 007ada80 / 007add10 are not built here.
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

		// dedup: RBX::RenderNew::stringify defined in Fn_007adbe0.obj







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
