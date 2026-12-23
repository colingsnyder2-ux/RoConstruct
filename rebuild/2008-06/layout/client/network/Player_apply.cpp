// =============================================================================
// Player_apply.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player_apply.cpp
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

// INFERRED: owner object type unknown; fields accessed at the original offsets (+0x170 character, scale object +0x1c0/+0x1c8).
// INFERRED: the 0x14-byte out buffer of 00489910 (frame size 0x30) is read as floats at +0, +8, +0x10 (width = [2]-[0], height = [4]-[2]).
// INFERRED: minimal local declarations (mangled names match 005d75a0, 00598cb0, 005185f0); the heavy native headers are not needed.
namespace G3D
{
	class Vector2 { public: float x, y; Vector2() {} };
	class Vector3 { public: float x, y, z; Vector2 xz() const; };
	class CoordinateFrame { public: float rotation[9]; Vector3 translation; };
}
namespace RBX
{
	class ModelInstance;
	class PartInstance { public: const G3D::CoordinateFrame& getCoordinateFrame() const; };
	class Humanoid { public: static PartInstance* getHeadFromCharacter(const ModelInstance* character); };
}

struct Settings;
struct Rect4 { float x0, y0, x1, y1; };
extern "C" void* fn_00492e00(void* self);                                            // cdecl, returns the scale object
extern "C" void __fastcall fn_00489910(void* self, int, float* out);                 // thiscall ret 4
extern "C" void __fastcall fn_0048b8a0(void* self, int, Rect4* r, const void* a, const void* b);   // thiscall ret 0xc
extern "C" void __fastcall fn_0048ae50(void* target, int, Rect4* r);                 // thiscall ret 4

struct Player {
	void apply(Settings& target);
};

void Player::apply(Settings& target)
{
	char* scaleObj = (char*)fn_00492e00(this);
	if (!scaleObj)
		return;
	RBX::ModelInstance* character = *(RBX::ModelInstance**)((char*)this + 0x170);
	if (!character)
		return;
	RBX::PartInstance* head = RBX::Humanoid::getHeadFromCharacter(character);
	if (!head)
		return;
	float view[5];
	fn_00489910(this, 0, view);
	float w = view[2] - view[0];
	float h = view[4] - view[2];
	G3D::Vector2 pos = head->getCoordinateFrame().translation.xz();
	double scale = (double)(1.0f / *(float*)(scaleObj + 0x1c0)) * *(double*)(scaleObj + 0x1c8);
	if (0.3 < scale) { w *= 0.5f; h *= 0.5f; }
	else if (0.2 > scale) { w += 2.0f; h += 2.0f; }
	float hw = w * 0.5f, hh = h * 0.5f;
	Rect4 r;
	r.x0 = pos.x - hw; r.y0 = pos.y - hh; r.x1 = pos.x + hw; r.y1 = pos.y + hh;
	fn_0048b8a0(this, 0, &r, (const void*)0x96fdd0, (const void*)0x96fcf0);
	fn_0048ae50(&target, 0, &r);
}
