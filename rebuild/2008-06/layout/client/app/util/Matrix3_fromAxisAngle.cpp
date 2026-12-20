// =============================================================================
// Matrix3_fromAxisAngle.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Matrix3_fromAxisAngle.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

struct Vector3 {
	float x, y, z;
	Vector3(float, float, float);
};

struct Matrix3 {
	float elements[9];
	static Matrix3 __cdecl fromAxisAngle(const Vector3&, float);
	Matrix3 operator*(const Matrix3&) const;
};

void __cdecl rotate(Matrix3& matrix, float angle) {
	static const Vector3 axis(0.0f, 1.0f, 0.0f);
	Matrix3 rotation = Matrix3::fromAxisAngle(axis, angle);
	matrix = rotation * matrix;
}
