#pragma once
// HandleHitTest: ray test against a selection's resize handles (ToolsArrow.cpp).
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
