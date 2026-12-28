// Geometry.h
// Base of the collision shapes.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Vector3.h>
#include <G3D/Matrix3.h>
#include <G3D/Ray.h>

struct NativeWorldShapesLayout;

namespace RBX
{
	class Geometry
	{
		friend struct ::NativeWorldShapesLayout; // tests/NativeWorldShapesLayout.cpp offset asserts

	public:
		enum GeometryType
		{
			GEOMETRY_BALL = 1,  // Ball::getGeometryType 007286a0
			GEOMETRY_BLOCK = 2, // Block::getGeometryType 0077d810
			GEOMETRY_NONE = 3,  // Geometry::getGeometryType 005e2790
		};

	protected:
		G3D::Vector3 gridSize; // +0x4

	protected:
		virtual void onSetSize() {}                                       // slot 0

	public:
		Geometry() : gridSize() {}
		virtual ~Geometry() {}                                             // slot 1 (??_G 005e73b0)

		virtual GeometryType getGeometryType() const                       // slot 2
		{
			return GEOMETRY_NONE;
		}

		virtual void setGridSize(const G3D::Vector3& _gridSize)            // slot 3
		{
			gridSize = _gridSize;
			onSetSize();
		}

		const G3D::Vector3& getGridSize() const
		{
			return gridSize;
		}

		virtual float getRadius() const                                    // slot 4
		{
			return 0.0f;
		}

		virtual G3D::Vector3 getCenterToCorner(const G3D::Matrix3& rotation) const   // slot 5
		{
			return G3D::Vector3::zero();
		}

		virtual G3D::Matrix3 getMoment(float mass) const                   // slot 6
		{
			return G3D::Matrix3::zero();
		}

		virtual float getGridVolume() const                                // slot 7
		{
			return 0.0f;
		}

		virtual bool hitTest(const G3D::Ray& rayInMe, G3D::Vector3& localHitPoint, bool& inside)   // slot 8
		{
			return false;
		}

		static Geometry* nullGeometry()                                    // 005e7870 (static g 0097abd4)
		{
			static Geometry g;
			return &g;
		}
	};
}
