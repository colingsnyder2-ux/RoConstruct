// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <new>

extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_00402400(int** self, int unusedEdx);
// INFERRED: every callee is declared as an fn_<address> extern, because no native headers were shown.
// INFERRED: the callee names in the disassembly comments are mislabeled by identical-code folding, so the real roles are guessed from usage.
// INFERRED: 0x71f210 is a smart-pointer get(), 0x4dc3d0 is empty(), 0x502a70 is zeroPointer(), 0x540f20 is iterator operator!=.
// INFERRED: exception-unwind state is not reproduced; the smart pointers are released by explicit calls.
// INFERRED: g_009738f0 is a global object (list of vertices) used as a 'this' pointer.

namespace G3D
{
	class Vector3
	{
	public:
		float x, y, z;

		Vector3() {}

		Vector3(const Vector3& o) : x(o.x), y(o.y), z(o.z) {}

		static const Vector3& inf(); // 00510960
		Vector3 operator-() const;   // 00483410
		Vector3(max)(const Vector3& o) const;
		Vector3(min)(const Vector3& o) const;
	};

	class CoordinateFrame
	{
	public:
		Vector3 pointToWorldSpace(const Vector3& p) const; // 004766a0
	};
}

// V3 is the 12-byte G3D::Vector3 (real API declared locally: no G3D headers in this TU).
typedef G3D::Vector3 V3;

struct Iter
{
	int a, b;
};

extern "C" char g_009738f0[];

extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, void* out);
extern "C" int __fastcall fn_00553850(void* self, int unusedEdx, void* out);
extern "C" int __fastcall fn_00542710(void* self, int unusedEdx);
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct CheckedIter542990
{
	void* proxy;
	unsigned char* ptr;
};

struct ContainerLike542990
{
	int pad[4];
	unsigned char* end;
};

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

struct RegisteredCommand
{
	int a;
};

namespace DataStructures
{
	template<class T>
	class List
	{
	public:
		T& operator[](unsigned i) const; // 0047f7e0 / 00518b80
	};
}

typedef void*(__thiscall* VFn1)(void* self, void* out);
typedef void*(__thiscall* VFn0)(void* self);

extern "C" void fn_00547440(void* self, V3* lo, V3* hi)
{
	V3 negInf;
	Iter end;
	Iter it;

	new (lo) V3(V3::inf()); // 00514be0 + 00510960
	negInf = -V3::inf();
	new (hi) V3(negInf); // 00514be0 + 00483410 + 00510960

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
		if (fn_004dc3d0(ref1, 0))
		{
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
			V3* vert = reinterpret_cast<V3*>(
			    &(*reinterpret_cast<DataStructures::List<RegisteredCommand>*>((void*)g_009738f0))[idx]); // 00518b80
			V3 w;
			V3 tmp;
			w = ((G3D::CoordinateFrame*)cframe)->pointToWorldSpace(*vert); // 004766a0
			tmp = (hi->max)(w);
			new (hi) V3(tmp); // 00514be0 + 00525e60
			tmp = (lo->min)(w);
			new (lo) V3(tmp); // 00514be0 + 00525e00
		}

		fn_00502a70(ref2, 0);
		fn_00502a70(ref1, 0);
	}
}

extern "C" int __fastcall fn_00503100(void* self, int unusedEdx, int a1); // INFERRED: G3D Array<const void*>::resize
extern "C" int __fastcall fn_004806b0(void* self, int unusedEdx, int a1); // INFERRED: G3D Array resize
extern "C" int __fastcall fn_0054bda0(void* self, int unusedEdx, int a1);

struct DwordArrayHolder
{
	unsigned int* data;
};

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

// ---- merged from ArrayCtor.cpp ----
namespace ArrayCtorNs {
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

extern "C" int __fastcall fn_0054d390(void* self, int unusedEdx, int a1, int a2);

// INFERRED: constructor-like wrapper (returns this) that forwards two zero args to fn_0054d390
extern "C" void* __fastcall fn_0054bec0(void* self, int unusedEdx)
{
	fn_0054d390(self, 0, 0, 0);
	return self;
}

// INFERRED: object has an int field at +4; unknown class, so a plain struct stands in.
struct Obj54bf90
{
	int unk0;
	int field4;
};

extern "C" int __fastcall fn_0054d430(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d660(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054bf90(Obj54bf90* self, int unusedEdx)
{
	fn_0054d430(self, 0, self->field4 + 1, 0);
	fn_0054d660(self, 0);
}

// INFERRED: object's first dword is a base pointer to an array of 16-byte elements; returns &base[index].
// The two dead "xor/jne" loops in the original look like a stripped assert/debug macro; not reproduced.
struct Array16
{
	char* base;
};

extern "C" char* __fastcall fn_0054bfc0(Array16* self, int unusedEdx, int index)
{
	return (char*)(index << 4) + (int)self->base;
}

// The CRT import is declared locally because the headers did not provide it.

// INFERRED: the target is a checked-iterator dereference (_SECURE_SCL style),
// i.e. operator* / operator-> on a vector-like iterator.
// The iterator holds a pointer at +4.
struct CheckedIter
{
	void* proxy;        // +0
	unsigned char* ptr; // +4
};

// INFERRED: the callee takes no stack args in the actual call (no pushes in the
// disassembly), so it is declared with none. It most likely returns a bool, such
// as a "has container" check.

// INFERRED: returns a container-like pointer whose field at +0x10 is the end pointer.
struct ContainerLike
{
	int pad[4];
	unsigned char* end; // +0x10
};

// INFERRED: callee is std::_Iterator_base_aux::_Same_container (thiscall, 1 stack arg, bool return);
// declared with the fn_ convention. The element pointer is passed as "this" and the third
// argument is passed as the single stack argument.

// INFERRED: a find-if style loop over 4-byte elements; returns the first element for which the
// callee returns true, or `last`.

// INFERRED: no class header was found. The object has a data pointer at +0xC,
// and 0x546320 (labelled ConvexBody::getPolygonCount) is likely an identical
// size() routine folded together with it.
struct ElemContainer
{
	int pad0;
	int pad1;
	int pad2;
	unsigned* first; // +0xC
};

// INFERRED: this looks like a checked vector<T>::operator[] returning &first[index] for a 4-byte element.

// INFERRED: layout from disassembly only; +8 is an embedded allocator-like sub-object, +0xc/+0x10/+0x14 are begin/cur/end of a dword buffer.
// INFERRED: fn_00542a30 is called with no pushed args in the disassembly, so it is declared with none (max-size query).
extern "C" unsigned __fastcall fn_00542a30(void* self, int unusedEdx);
extern "C" int fn_00553270(void);
extern "C" unsigned* __fastcall fn_00542de0(void* self, int unusedEdx, unsigned a1);

struct Buf553
{
	char pad[8];
	char sub[4];     // +8
	unsigned* begin; // +0xc
	unsigned* cur;   // +0x10
	unsigned* end;   // +0x14
};

extern "C" bool __fastcall fn_005530e0(Buf553* self, int unusedEdx, unsigned count)
{
	self->begin = 0;
	self->cur = 0;
	self->end = 0;
	if (count == 0)
		return false;
	if (fn_00542a30(self, 0) < count)
	{
		fn_00553270();
	}
	else
	{
		self->begin = fn_00542de0(self->sub, 0, count);
		self->cur = self->begin;
		self->end = self->begin + count;
	}
	return true;
}

// INFERRED: unnamed class; self+0xc is forwarded as arg1, self as arg2, result is the stack arg returned.
extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

extern "C" void* __fastcall fn_00553850(void* self, int unusedEdx, void* out)
{
	fn_005444a0(out, 0, *(int*)((char*)self + 0xc), (int)self);
	return out;
}

}

struct Fn54A9F0Obj;

extern "C" int __fastcall fn_0054bf50(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
extern "C" int __fastcall fn_0054bfe0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00481520(void* self, int unusedEdx);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);

extern "C" Fn54A9F0Obj* __fastcall fn_0054a9f0(Fn54A9F0Obj* self, int unusedEdx)
{
	char* p = (char*)self;
	// INFERRED: disassembly pushes no stack args to fn_0054bf50 here; the callee
	// reads them as garbage, so pass zeros to keep the call shape.
	fn_0054bf50(p, 0, 0, 0, 0, 0, 0, 0);
	fn_00481520(p + 0xc, 0);
	fn_0054bfe0(p + 0x18, 0);
	fn_00481520(p + 0x24, 0);
	fn_004f0810(p + 0x30, 0);
	return self;
}

// INFERRED: no headers were available, so the callee declarations below are
// local and written to produce the same mangled names as the originals.
namespace Wml
{
	template<class Real>
	class ConvexHull3
	{
	public:
		int GetType() const;
	};
}

namespace G3D
{
	int iClamp(int val, int low, int hi);
}

// INFERRED: the owning class is unknown; the sub-object at +0xc is used as the hull.
struct FnObj_0054aca0
{
	char pad[0xc];
	Wml::ConvexHull3<float> hull;
};

extern "C" int __fastcall fn_0054aca0(FnObj_0054aca0* self, int unusedEdx, double x)
{
	// clamp((int)(GetType() * x), 0, GetType() - 1)
	int hi = self->hull.GetType() - 1;
	int n = self->hull.GetType();
	int v = (int)((double)n * x);
	return G3D::iClamp(v, 0, hi);
}
