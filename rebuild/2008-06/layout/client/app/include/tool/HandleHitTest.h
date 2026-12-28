// HandleHitTest.h
// Declares HandleHitTest.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/NormalId.h"
namespace G3D { class CoordinateFrame; class Ray; class Vector3; }
namespace RBX
{
	class Extents;
	class HandleHitTest
	{
	public:
		static bool hitTestHandleLocal(
		    const Extents&, const G3D::CoordinateFrame&, const G3D::Ray&, G3D::Vector3&, NormalId&);
	};
}
