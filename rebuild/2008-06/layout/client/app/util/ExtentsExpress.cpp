// ExtentsExpress.cpp
// Re-expresses a bounding box from one coordinate frame in another.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <G3D/Matrix3.h>

namespace G3D
{
	class CoordinateFrame
	{
	public:
		Matrix3 rotation;
		Vector3 translation;

		// Transforms a point from local to world space.
		Vector3 pointToWorldSpace(const Vector3& v) const
		{
			float m10 = rotation[1][0];
			float m11 = rotation[1][1];
			float m12 = rotation[1][2];
			float t1 = translation[1];
			return Vector3(rotation[0][0] * v[0] + rotation[0][1] * v[1] + rotation[0][2] * v[2] + translation[0],
			    m10 * v[0] + m11 * v[1] + m12 * v[2] + t1,
			    rotation[2][0] * v[0] + rotation[2][1] * v[1] + rotation[2][2] * v[2] + translation[2]);
		}

		// Transforms a point from world to local space.
		Vector3 pointToObjectSpace(const Vector3& v) const
		{
			float p[3];
			p[0] = v[0] - translation[0];
			p[1] = v[1] - translation[1];
			p[2] = v[2] - translation[2];
			return Vector3(rotation[0][0] * p[0] + rotation[1][0] * p[1] + rotation[2][0] * p[2],
			    rotation[0][1] * p[0] + rotation[1][1] * p[1] + rotation[2][1] * p[2],
			    rotation[0][2] * p[0] + rotation[1][2] * p[1] + rotation[2][2] * p[2]);
		}
	};
}

namespace RBX
{
	using G3D::Vector3;
	using G3D::CoordinateFrame;

	class Math
	{
	public:
		static const float& inf()
		{
			static const float i = std::numeric_limits<float>::infinity();
			return i;
		}
	};

	class Extents
	{
	public:
		Extents() {}

		static Extents vv(const Vector3& v0, const Vector3& v1);
		Vector3 getCornerLocal(int index) const;
		Extents express(const CoordinateFrame& from, const CoordinateFrame& to);
		Vector3 low, high;
	};

	Vector3 Extents::getCornerLocal(int i) const
	{
		const Vector3* corners = &low;
		return Vector3(corners[i / 4].x, corners[i / 2 % 2].y, corners[i % 2].z);
	}

	// Returns the box enclosing all eight corners as seen from the other frame.
	Extents Extents::express(const CoordinateFrame& myFrame, const CoordinateFrame& expressInFrame)
	{
		Vector3 minC(Math::inf(), Math::inf(), Math::inf());
		Vector3 maxC(-Math::inf(), -Math::inf(), -Math::inf());

		for (int i = 0; i < 8; ++i)
		{
			const Vector3 inOther = expressInFrame.pointToObjectSpace(myFrame.pointToWorldSpace(getCornerLocal(i)));

			minC = minC.min(inOther);
			maxC = maxC.max(inOther);
		}

		return vv(minC, maxC);
	}
}
