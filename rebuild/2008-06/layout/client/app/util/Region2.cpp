// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <G3D/AABox.h>
#include <G3D/Color4.h>
#include <G3D/CoordinateFrame.h>
#include "RbxGraphics/Adorn.h"
#include "util/Region2.h"

namespace RBX
{
	void Region2::render3dAdorn(Adorn* adorn)
	{
		adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
		for (int i = 0; i < regions.size(); ++i)
		{
			G3D::Vector3 lo(regions[i].x, 0, regions[i].y);
			G3D::Vector3 hi(regions[i].z, 20, regions[i].w);
			G3D::Color4 color(1, 0.2f, 0.2f, 0.5f);
			adorn->box(G3D::AABox(lo, hi), color, G3D::Color4::clear());
		}
	}
}
