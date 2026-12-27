// Textures.cpp
// Loads textures from content ids for the drawing interface.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppDraw/Textures.h"

namespace RBX
{
	extern ContentProvider* guiContentProvider;
// 00974d74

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
