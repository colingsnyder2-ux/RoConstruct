// Textures.h
// Declares Textures.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RenderLib/TextureProxy.h"
#include "RbxGraphics/Adorn.h"
#include "util/ContentProvider.h"

namespace RBX
{
	class Textures
	{
	public:
		static TextureProxyBaseRef getTextureProxy(Adorn* adorn, const ContentId& id);
	};
}

#include "G3D/ReferenceCount.h"
#include "GLG3D/GFont.h"

namespace RBX
{
    class Fonts
    {
    private:
        static G3D::GFontRef fontRef;

    public:
        static G3D::GFontRef getFont(int);
        static G3D::GFontRef getFont();
    };
}
