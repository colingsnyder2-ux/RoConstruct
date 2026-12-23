// =============================================================================
// Color4.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Color4.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#line 1 ".\\G3Dcpp\\Color4.cpp"
/**
 @file Color4.cpp

 Color class.

 @author Morgan McGuire, matrix@graphics3d.com
 @cite Portions by Laura Wollstadt, graphics3d.com
 @cite Portions based on Dave Eberly's Magic Software Library at http://www.magic-software.com

 @created 2002-06-25
 @edited  2006-01-10
 */

#include <stdlib.h>
#include "G3D/Color4.h"
#include "G3D/Color4uint8.h"
#include "G3D/Vector4.h"
#include "G3D/format.h"
#include "G3D/BinaryInput.h"
#include "G3D/BinaryOutput.h"

namespace G3D
{

const Color4& Color4::zero() {
	static Color4 c(0.0f, 0.0f, 0.0f, 0.0f);
	return c;
}

const Color4& Color4::inf() {
	static Color4 c((float)G3D::inf(), (float)G3D::inf(), (float)G3D::inf(), (float)G3D::inf());
	return c;
}

const Color4& Color4::clear() {
	return Color4::zero();
}

Color4::Color4(const Vector4& v) {
	r = v.x;
	g = v.y;
	b = v.z;
	a = v.w;
}

// Deprecated.
const Color4 Color4::ZERO   (0.0f, 0.0f, 0.0f, 0.0f);
const Color4 Color4::CLEAR  (0.0f, 0.0f, 0.0f, 0.0f);

Color4::Color4(const Color4uint8& c) : r(c.r), g(c.g), b(c.b), a(c.a) {
	*this /= 255.0f;
}

unsigned int Color4::hashCode() const {
	unsigned int rhash = (*(int*)(void*)(&r));
	unsigned int ghash = (*(int*)(void*)(&g));
	unsigned int bhash = (*(int*)(void*)(&b));
	unsigned int ahash = (*(int*)(void*)(&a));

	return rhash + (ghash * 37) + (bhash * 101) + (ahash * 241);
}

Color4 Color4::fromARGB(uint32 x) {
	return Color4(
		(float)((x >> 16) & 0xFF),
		(float)((x >> 8) & 0xFF),
		(float)(x & 0xFF),
		(float)((x >> 24) & 0xFF)) / 255.0;
}

Color4::Color4(BinaryInput& bi) {
	deserialize(bi);
}

void Color4::deserialize(BinaryInput& bi) {
	r = bi.readFloat32();
	g = bi.readFloat32();
	b = bi.readFloat32();
	a = bi.readFloat32();
}

void Color4::serialize(BinaryOutput& bo) const {
	bo.writeFloat32(r);
	bo.writeFloat32(g);
	bo.writeFloat32(b);
	bo.writeFloat32(a);
}

//----------------------------------------------------------------------------

Color4 Color4::operator/ (float fScalar) const {
	Color4 kQuot;

	if (fScalar != 0.0f) {
		float fInvScalar = 1.0f / fScalar;
		kQuot.r = fInvScalar * r;
		kQuot.g = fInvScalar * g;
		kQuot.b = fInvScalar * b;
		kQuot.a = fInvScalar * a;
		return kQuot;

	} else {

		return Color4::inf();
	}
}

//----------------------------------------------------------------------------

Color4& Color4::operator/= (float fScalar) {
	if (fScalar != 0.0f) {
		float fInvScalar = 1.0f / fScalar;
		r *= fInvScalar;
		g *= fInvScalar;
		b *= fInvScalar;
		a *= fInvScalar;
	} else {
		r = (float)G3D::inf();
		g = (float)G3D::inf();
		b = (float)G3D::inf();
		a = (float)G3D::inf();
	}

	return *this;
}

//----------------------------------------------------------------------------

std::string Color4::toString() const {
	return G3D::format("(%g, %g, %g, %g)", r, g, b, a);
}

//----------------------------------------------------------------------------

}; // namespace

// ---- merged from Color4_ctor.cpp ----
struct Vector2
{
	float x, y;
};

struct Vector3
{
	float x, y, z;
};

struct Color4
{
	float x, y, z, w;
	Color4(const Vector3&);
};

inline Color4::Color4(const Vector3& v)
	: x(v.x), y(v.y), z(v.z), w(1.0f)
{
}

struct Matrix3
{
	float m[9];
};

struct Frame
{
	Matrix3 rotation;
	Vector3 position;
	Frame(const Matrix3&);
};

struct Part
{
	void* updatePV();
};

struct Human
{
	void* getPart();
};

struct Render
{
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void draw(Vector3*, const void*, const Vector2*, double,
		const Color4*, const Color4*, int, int, int);
};

extern "C" bool __cdecl checkHuman(Human*, int);
extern "C" const Vector3& __cdecl getZero();
extern "C" const Vector3& __cdecl getOne();
extern "C" const Matrix3& __cdecl getIdentity();
extern "C" void __cdecl drawPart(void*, Render*, const Color4*);
extern "C" void __cdecl drawFrame(Render*, const Frame*, int, float,
	float, const Vector3*);

extern const float scaleValue;
extern const float drawValue;
extern const double lineValue;

struct S
{
	virtual const unsigned char* getGeometry();
	unsigned char pad04[4];
	Human* human;
	unsigned char pad0c[4];
	bool enabled;
	unsigned char pad11[19];
	Part* part;
	unsigned char pad28[4];
	Vector3 position;

	void prepare(Render*);
	void f(Render*);
};

void S::f(Render* render)
{
	if (enabled && checkHuman(human, 1))
	{
		prepare(render);
		if (part)
		{
			Color4 color(getOne());
			Part* p = part;
			drawPart(p->updatePV(), render, &color);

			Frame frame(getIdentity());
			frame.position.x = position.x;
			frame.position.y = position.y;
			frame.position.z = position.z;
			drawFrame(render, &frame, 1, scaleValue, 1.0f, &getOne());
		}

		if (human->getPart())
		{
			Color4 color1(getZero());
			Color4 color2(getOne());
			Vector2 width;
			width.x = drawValue;
			width.y = drawValue;
			Vector3 result;
			const unsigned char* geometry = getGeometry();
			render->draw(&result, geometry + 4, &width, lineValue,
				&color2, &color1, 1, 3, 0);
		}
	}
}
