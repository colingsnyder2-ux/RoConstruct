// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 005b4410 BrickMap::insert hand-written (body from BrickColorMapPopulation.cpp)
// PARKED: 74.38; original builds Color4uint8 as r,g at +8/+9, b,a(0) at +0xe/+0xf (a zero-inited, wider temp); 2 tries
#include "v8datamodel/BrickColor.h"

namespace RBX {
void BrickColor::BrickMap::insert(Number number, unsigned char r, unsigned char g, unsigned char b, std::string name)
	{
		G3D::Color4uint8 c;
		c.r = r;
		c.g = g;
		c.b = b;

		allColors.push_back(BrickColor(number));

		map1.insert(std::pair<Number, G3D::Color4uint8>(number, c));

		map2.insert(std::pair<Number, G3D::Color4>(number, G3D::Color4(c)));

		map3.insert(std::pair<Number, std::string>(number, name));
	}
}
