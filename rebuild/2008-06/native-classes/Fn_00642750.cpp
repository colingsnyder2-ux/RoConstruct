// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/partchunk-profile
// 00642750 public: bool __thiscall RBX::GuiDrawImage::setImage(class RBX::Adorn *,class RBX::TextureId const &) as its own unit (hand-written fix of extract_fn.py output from Fn_00642750.cpp), no afx prelude; body identical to the source unit.
#include "gui/GuiDraw.h"
#include "AppDraw/Textures.h"

namespace RBX { extern ContentProvider* guiContentProvider; }   // 00974d74

namespace RBX
{
	// 006426f0: ContentProvider::hasContent(ContentId) by value, then Textures::getTextureProxy 00677d30.
	static G3D::ReferenceCountedPointer<TextureProxyBase> silentGetTextureProxyBase(Adorn* adorn, const ContentId& id)
	{
		if (guiContentProvider->hasContent(id))
			return Textures::getTextureProxy(adorn, id);
		else
			return NULL;
	}

	// 00642750: string != currentTexture 0055bd60; resets normal, hover, down, disable (in that order) and size; the
	// "_ovr.png" 0084a840 / "_dn.png" 0084a838 / "_ds.png" 0084a830 variants of the id less its 4-character extension.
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

