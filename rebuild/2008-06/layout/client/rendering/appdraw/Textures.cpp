// Textures.cpp
// Loads textures from content ids for the drawing interface.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppDraw/Textures.h"

namespace RBX
{
	extern ContentProvider* guiContentProvider;

	// Returns a texture proxy for a content id, or null if loading fails.
	TextureProxyBaseRef Textures::getTextureProxy(Adorn* adorn, const ContentId& id)
	{
		try
		{
			std::string fileName = guiContentProvider->getFile(id);
			return adorn->createTextureProxy(fileName);
		}
		catch (std::exception&)
		{
			return NULL;
		}
	}
}

#include "AppDraw/Fonts.h"
#include "ContentPaths.h"

namespace RBX
{
	G3D::GFontRef Fonts::fontRef;

	// Loads the Comics font on first use and returns it, ignoring load errors.
	G3D::GFontRef Fonts::getFont()
	{
		if (fontRef.isNull())
		{
			try
			{
				fontRef = G3D::GFont::fromFile(LDraw2Lua::resolveMapPath("Fonts\\comics.fnt"));
			}
			catch (std::exception&)
			{
			}
		}

		return fontRef;
	}
}
