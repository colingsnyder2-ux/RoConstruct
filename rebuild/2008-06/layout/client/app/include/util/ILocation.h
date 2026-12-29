// ILocation.h
// Declares ILocation interface for objects with a world CoordinateFrame.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/CoordinateFrame.h>

namespace RBX
{
	class __declspec(novtable) ILocation
	{
	public:
		virtual const G3D::CoordinateFrame getLocation() const = 0;
	};
}
