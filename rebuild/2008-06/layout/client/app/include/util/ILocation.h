// ILocation.h
// Declares __declspec.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <g3d/coordinateframe.h>

namespace RBX
{
	class __declspec(novtable) ILocation
	{
	public:
		virtual const G3D::CoordinateFrame getLocation() const = 0;
	};
}
