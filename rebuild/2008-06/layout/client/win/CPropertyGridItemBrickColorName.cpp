// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CPropertyGridItemBrickColor.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/Color3uint8.h>

CString CPropertyGridItemBrickColor::brickColorName(COLORREF clr)
{
	const float scale = 1.0f / 255.0f;
	RBX::BrickColor color = RBX::BrickColor::closest(G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale,
		GetBValue(clr) * scale));
	return color.name().c_str();
}
