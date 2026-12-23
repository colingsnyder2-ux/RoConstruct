// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppDraw/Fonts.h"
#include <string>

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string resolveMapPath(const char*);
	}

	G3D::GFontRef Fonts::fontRef;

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
