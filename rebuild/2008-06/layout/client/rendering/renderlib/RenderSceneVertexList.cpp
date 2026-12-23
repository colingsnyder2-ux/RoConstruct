#include <new>
// =============================================================================
// AddrRange_00546000-00547fff.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/RenderSceneVertexList.cpp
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

extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_00402400(int** self, int unusedEdx);
// INFERRED: every callee is declared as an fn_<address> extern, because no native headers were shown.
// INFERRED: the callee names in the disassembly comments are mislabeled by identical-code folding, so the real roles are guessed from usage.
// INFERRED: 0x71f210 is a smart-pointer get(), 0x4dc3d0 is empty(), 0x502a70 is zeroPointer(), 0x540f20 is iterator operator!=.
// INFERRED: exception-unwind state is not reproduced; the smart pointers are released by explicit calls.
// INFERRED: g_009738f0 is a global object (list of vertices) used as a 'this' pointer.

namespace G3D
{
	class Vector3 {
	public:
		float x, y, z;
		Vector3() {}
		Vector3(const Vector3& o) : x(o.x), y(o.y), z(o.z) {}
		static const Vector3& inf();          // 00510960
		Vector3 operator-() const;            // 00483410
		Vector3 (max)(const Vector3& o) const;
		Vector3 (min)(const Vector3& o) const;
	};
	class CoordinateFrame {
	public:
		Vector3 pointToWorldSpace(const Vector3& p) const; // 004766a0
	};
}
// V3 is the 12-byte G3D::Vector3 (real API declared locally: no G3D headers in this TU).
typedef G3D::Vector3 V3;
struct Iter { int a, b; };

extern "C" char g_009738f0[];

extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, void* out);
extern "C" int __fastcall fn_00553850(void* self, int unusedEdx, void* out);
extern "C" int __fastcall fn_00542710(void* self, int unusedEdx);
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);
struct CheckedIter542990 { void* proxy; unsigned char* ptr; };
struct ContainerLike542990 { int pad[4]; unsigned char* end; };
extern "C" void* __fastcall fn_00542990(CheckedIter542990* self, int unusedEdx)
{
	if (!fn_00402410(self, 0))
		_invalid_parameter_noinfo();
	if (!(self->ptr < ((ContainerLike542990*)fn_00402400((int**)self, 0))->end))
		_invalid_parameter_noinfo();
	return self->ptr;
}
extern "C" int __fastcall fn_00548f80(void* self, int unusedEdx, void* out, float t);
extern "C" bool __fastcall fn_00540f20(void* self, int unusedEdx, void* other);
extern "C" void** __fastcall fn_0071f210(void* self, int unusedEdx);
extern "C" bool __fastcall fn_004dc3d0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);
extern "C" unsigned __fastcall fn_00442cd0(void* self, int unusedEdx);
// RakNet DataStructures::List<T>::operator[] (registry manglings; header DS_List.h).
class CommandParserInterface;
struct RegisteredCommand { int a; };
namespace DataStructures
{
	template <class T> class List {
	public:
		T& operator[](unsigned i) const; // 0047f7e0 / 00518b80
	};
}

typedef void* (__thiscall *VFn1)(void* self, void* out);
typedef void* (__thiscall *VFn0)(void* self);

extern "C" void fn_00547440(void* self, V3* lo, V3* hi)
{
	V3 negInf;
	Iter end;
	Iter it;

	new (lo) V3(V3::inf()); // 00514be0 + 00510960
	negInf = -V3::inf(); new (hi) V3(negInf); // 00514be0 + 00483410 + 00510960

	fn_0054c1d0(self, 0, &end);
	fn_00553850(self, 0, &it);

	for (;; fn_00542710(&it, 0))
	{
		if (!fn_00540f20(&it, 0, &end))
			break;

		void* elem = fn_00542990((CheckedIter542990*)&it, 0);

		void* ref1[1];
		void** o1 = fn_0071f210(elem, 0);
		((VFn1)((void**)*o1)[6])(o1, ref1);
		if (fn_004dc3d0(ref1, 0)) {
			fn_00502a70(ref1, 0);
			continue;
		}

		void** o2 = fn_0071f210(elem, 0);
		void* cframe = ((VFn0)((void**)*o2)[7])(o2);

		void* ref2[1];
		fn_00548f80(fn_0071f210(ref1, 0), 0, ref2, 0.0f);

		char* list = (char*)fn_0071f210(ref2, 0) + 0xc;
		for (int i = 0; i < (int)fn_00442cd0(list, 0); ++i)
		{
			int idx = (int)(*reinterpret_cast<DataStructures::List<CommandParserInterface*>*>(list))[i]; // 0047f7e0
			V3* vert = reinterpret_cast<V3*>(&(*reinterpret_cast<DataStructures::List<RegisteredCommand>*>((void*)g_009738f0))[idx]); // 00518b80
			V3 w;
			V3 tmp;
			w = ((G3D::CoordinateFrame*)cframe)->pointToWorldSpace(*vert); // 004766a0
			tmp = (hi->max)(w); new (hi) V3(tmp); // 00514be0 + 00525e60
			tmp = (lo->min)(w); new (lo) V3(tmp); // 00514be0 + 00525e00
		}

		fn_00502a70(ref2, 0);
		fn_00502a70(ref1, 0);
	}
}

extern "C" int __fastcall fn_00503100(void* self, int unusedEdx, int a1); // INFERRED: G3D Array<const void*>::resize
extern "C" int __fastcall fn_004806b0(void* self, int unusedEdx, int a1); // INFERRED: G3D Array resize
extern "C" int __fastcall fn_0054bda0(void* self, int unusedEdx, int a1);
struct DwordArrayHolder { unsigned int* data; };
extern "C" unsigned int* __fastcall fn_0054ae90(DwordArrayHolder* self, int unusedEdx, int index)
{
	return self->data + index;
}
extern "C" int __fastcall fn_0054ad30(void* self, int unusedEdx);

// INFERRED: unknown globals (static objects) in the original image
extern "C" char g_009738ac[];
extern "C" char g_009738c4[];
extern "C" char g_009738f0[];
extern "C" char g_009738fc[];
extern "C" char g_00973928[];
extern "C" char g_00973934[];

extern "C" void fn_00547f60()
{
	fn_00503100(g_009738f0, 0, 1);
	fn_00503100(g_009738fc, 0, 1);
	fn_0054bda0(g_00973934, 0, 1);
	fn_00503100(g_00973928, 0, 1);
	fn_004806b0(g_009738c4, 0, 1);
	*(int*)fn_0054ae90((DwordArrayHolder*)g_009738c4, 0, 0) = 1;
	fn_0054ad30(g_009738ac, 0);
}
