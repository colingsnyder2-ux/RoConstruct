// HitTest.h
// Declares HitTest.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "AppDraw/Part.h"
#include "G3D/Ray.h"
#include "G3D/Vector3.h"

namespace RBX
{
	class HitTest
	{
	private:
		static bool hitTestBox(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal);
		static bool hitTestBall(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal);
		static bool hitTestCylinder(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal);

	public:
		static bool hitTest(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal);
		static const float handleOffset();
		static float distanceToHandleRadius(const G3D::Vector3&, const G3D::Vector3&);
	};
}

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
