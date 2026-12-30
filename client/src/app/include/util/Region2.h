// Region2.h
// Declares Region2.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once

#include <G3D/Array.h>
#include <G3D/Vector4.h>

namespace RBX
{
	class Adorn;

	class Region2
	{
	public:
		G3D::Array<G3D::Vector4> regions; // +0x00 (x0, y0, x1, y1)
		bool invert;                      // +0x0c
		bool infinite;                    // +0x0d

		Region2() : invert(false), infinite(true) {}

		static const Region2& getInfinite(); // 00577690
		void render3dAdorn(Adorn* adorn);    // 00608890
	};
}
