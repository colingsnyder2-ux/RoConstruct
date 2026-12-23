// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

namespace G3D
{
	class Vector3 {
	public:
		float x, y, z;
		Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
		Vector3 operator-(const Vector3&) const;
	};

	typedef Vector3 (Vector3::*VectorSubtract)(const Vector3&) const;
	VectorSubtract keepVectorSubtract = &Vector3::operator-;
}
