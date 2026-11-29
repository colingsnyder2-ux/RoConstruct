// =============================================================================
// GuiDraw__GuiDrawImageSize.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/gui/GuiDraw__GuiDrawImageSize.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "gui/GuiDraw.h"
#include "AppDraw/Textures.h"

namespace RBX { extern ContentProvider* guiContentProvider; }   // 00974d74 (identity registry; defined in GuiContentProviderState.cpp; read by 0064271d: hasContent 005624b0)

namespace RBX
{
	static G3D::ReferenceCountedPointer<TextureProxyBase> silentGetTextureProxyBase(Adorn* adorn, const ContentId& id)
	{
		if (guiContentProvider->hasContent(id))
			return Textures::getTextureProxy(adorn, id);
		else
			return NULL;
	}

	G3D::Vector2 GuiDrawImage::getImageSize() const
	{
		if (size.isZero() && normal.notNull())
		{
			G3D::Vector2 imageSize = normal->getSize();
			const_cast<GuiDrawImage*>(this)->size = imageSize;
		}

		return size;
	}

	bool GuiDrawImage::setImage(Adorn* adorn, const TextureId& textureId)
	{
		if (textureId != currentTexture)
		{
			currentTexture = textureId;

			normal = NULL;
			hover = NULL;
			down = NULL;
			disable = NULL;

			size = G3D::Vector2(0.0f, 0.0f);

			normal = silentGetTextureProxyBase(adorn, currentTexture);

			if (normal.notNull())
			{
				std::string id = textureId.toString();
				std::string base = id.substr(0, id.size() - 4);

				hover = silentGetTextureProxyBase(adorn, ContentId(base + "_ovr.png"));
				down = silentGetTextureProxyBase(adorn, ContentId(base + "_dn.png"));
				disable = silentGetTextureProxyBase(adorn, ContentId(base + "_ds.png"));
			}
		}

		return normal.notNull();
	}
}
