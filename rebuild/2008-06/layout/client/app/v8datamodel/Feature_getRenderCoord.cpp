// =============================================================================
// Feature_getRenderCoord.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Feature_getRenderCoord.cpp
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

struct Matrix3 {
	float m[9];
};

struct Transform {
	Matrix3 rotation;
	float x, y, z;

	const Transform& get() const;
};

struct Part {
	Transform convert(const Transform& value);
};

extern char instanceType;
extern char partType;

extern "C" void* __cdecl runtimeCast(
	void* object, long displacement, void* sourceType,
	void* destinationType, int isReference);

struct Feature {
	char padding[0x104];
	void* object;

	Transform localTransform();
};
namespace G3D { class CoordinateFrame; }
namespace RBX { class Feature {
	protected:
		bool getRenderCoord(G3D::CoordinateFrame& out) const;
	}; }

bool RBX::Feature::getRenderCoord(G3D::CoordinateFrame& out) const
{
	Transform& result = reinterpret_cast<Transform&>(out);
	::Feature* self = (::Feature*)this;
	Part* part = static_cast<Part*>(
		runtimeCast(self->object, 0, &instanceType, &partType, 0));

	if (part) {
		Transform local = self->localTransform();
		const Transform& value = part->convert(local).get();

		result.rotation = value.rotation;
		result.x = value.x;
		result.y = value.y;
		result.z = value.z;
		return true;
	}

	return false;
}
