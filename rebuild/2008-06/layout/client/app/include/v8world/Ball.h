// Ball.h
// Ball shape.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8world/Geometry.h"

namespace RBX
{
	class Ball : public Geometry
	{
		friend struct ::NativeWorldShapesLayout;

	private:
		float realRadius; // +0x10

	private:
		G3D::Matrix3 getMomentSolid(float mass) const;   // 00649130
		virtual void onSetSize();                        // 00649190

	public:
		Ball() : realRadius(0.0f) {}

		virtual bool hitTest(const G3D::Ray& rayInMe, G3D::Vector3& localHitPoint, bool& inside);   // 006491a0

		virtual GeometryType getGeometryType() const     // 007286a0 (folded)
		{
			return GEOMETRY_BALL;
		}

		virtual float getRadius() const                  // 005e73d0
		{
			return realRadius;
		}

		virtual G3D::Vector3 getCenterToCorner(const G3D::Matrix3& rotation) const   // 005e73e0
		{
			return G3D::Vector3(realRadius, realRadius, realRadius);
		}

		virtual G3D::Matrix3 getMoment(float mass) const; // 005e7400 (body in native-classes/Ball.cpp)

		virtual float getGridVolume() const;             // 00649170
	};
}
