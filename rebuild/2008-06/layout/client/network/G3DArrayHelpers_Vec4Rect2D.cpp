// =============================================================================
// G3DArrayHelpers_Vec4Rect2D.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/G3DArrayHelpers_Vec4Rect2D.cpp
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

// INFERRED: G3D-style Array<Vector4> append(const T&) with aliasing guard; layout {data,size,capacity}.

struct Vec4 { float x, y, z, w; };

struct Vec4Array {
	Vec4* data;
	int size;
	int capacity;
};

// INFERRED: __thiscall grow helper (resize to newSize, shrink flag 0), callee-clean, args (newSize, 0)
extern "C" void __fastcall fn_0048a7c0(Vec4Array* self, int unusedEdx, int newSize, int flag);

extern "C" void __fastcall fn_0048ae50(Vec4Array* self, int unusedEdx, const Vec4* v)
{
	if (self->size < self->capacity) {
		Vec4* slot = self->data + self->size;
		if (slot) {
			slot->x = v->x;
			slot->y = v->y;
			slot->z = v->z;
			slot->w = v->w;
		}
		++self->size;
		return;
	}

	if (v >= self->data && v < self->data + self->size) {
		// value lives inside the buffer that is about to be reallocated: copy first
		Vec4 tmp = *v;
		fn_0048ae50(self, 0, &tmp);
		return;
	}

	fn_0048a7c0(self, 0, self->size + 1, 0);
	Vec4* last = self->data + (self->size - 1);
	last->x = v->x;
	last->y = v->y;
	last->z = v->z;
	last->w = v->w;
}

// INFERRED: signature from the disassembly (thiscall, 3 stack args, ret 0xc); the arg types are guesses.
struct Vec2 { float x, y; };
struct Vec2i16 { short x, y; };

// INFERRED: callee at +0xc in the vtable of the object at [arg+0x18]; takes (ptr, Vector2int16*).
struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void set(void* sub, Vec2i16* v); };
struct Holder { char pad[0x18]; Target* target; };

// G3D::Vector2int16::Vector2int16(const Vector2&)
extern "C" void __fastcall fn_005122d0(Vec2i16* self, int unusedEdx, const Vec2* v);

extern "C" void __fastcall fn_0048b8a0(char* self, int unusedEdx, const Vec2* pair, Holder* a, Holder* b)
{
	Vec2i16 v;
	fn_005122d0(&v, 0, pair);
	a->target->set(self ? self + 0x14 : 0, &v);

	Vec2i16 w;
	fn_005122d0(&w, 0, pair + 1);
	b->target->set(self ? self + 0x14 : 0, &w);
}

extern "C" long __cdecl _InterlockedDecrement(volatile long*);

struct Control {
	virtual void unused();
	virtual void dispose();
	virtual void destroy();
	volatile long strong;
	volatile long weak;
	void release();
};

__forceinline void Control::release()
{
	if (_InterlockedDecrement(&strong) == 0) {
		dispose();
		if (_InterlockedDecrement(&weak) == 0)
			destroy();
	}
}

struct S {
	void* pointer;
};

// INFERRED: callee takes a pointer to the first of the 5 stack dwords (a by-value record)
extern "C" int __stdcall fn_0048e3b0(unsigned long* a1);

// INFERRED: the 5 stack dwords form a record: 3 words, a ref-count control block pointer, and a trailing dword
extern "C" S* __fastcall fn_0048e5d0(S* self, int unusedEdx,
	unsigned long a1, unsigned long a2, unsigned long a3,
	Control* control, unsigned long last)
{
	self->pointer = 0;
	fn_0048e3b0(&a1);

	if (control)
		control->release();

	return self;
}

extern "C" int __fastcall fn_0048d9e0(void* self, int unusedEdx, int a1, int a2);

extern "C" void* _AddressOfReturnAddress(void);

// INFERRED: the original reads two stack dwords (object, const char*) and returns with
// a plain ret, so no callee-cleaned stack args. The required signature is
// (self, unusedEdx) with 0 stack args, so the two real args are read from the caller's
// stack right above the return address.
extern "C" void* __fastcall fn_0048e620(void* self, int unusedEdx)
{
	void** ra = (void**)_AddressOfReturnAddress();
	void* obj = ra[1];
	const char* s = (const char*)ra[2];

	volatile int dummy = 0; // INFERRED: dead local stored to [esp+4]
	(void)dummy;
	const char* p = s;
	while (*p++ != '\0') {
	}
	const char* end = s + (p - (s + 1));
	fn_0048d9e0(obj, 0, (int)s, (int)end);
	return obj;
}

// INFERRED: Src/Dst are opaque polymorphic types; real names unknown (TDs 0x92907c / 0x92e15c).
// Src has a parent pointer at +0x104 (vptr + 0x100 bytes of unknown members).
struct Dst;
struct Src {
	virtual ~Src() {}
	char pad[0x100];
	Src* parent; // +0x104
};
struct Dst : Src {
};

extern "C" void* __fastcall fn_004530f0(Dst* self, int unusedEdx);

// INFERRED: cdecl; walks the parent chain to the first Dst ancestor-or-self, then tail-calls fn_004530f0.
extern "C" void* fn_00492e00(Src* node)
{
	for (; node; node = node->parent) {
		Dst* d = dynamic_cast<Dst*>(node);
		if (d)
			return fn_004530f0(d, 0);
	}
	return 0;
}

#include <boost/shared_ptr.hpp>

// INFERRED: minimal stand-in for boost::any; only the templated operator= is needed.
namespace boost
{
	class any {
	public:
		template<class T> any& operator=(const T& rhs);
		void* content;
	};
}

namespace RBX
{
	class Instance;
	namespace Reflection
	{
		class Type {
		public:
			template<class T> static const Type& singleton();
		};
		struct Value {
			const Type* type;
			boost::any  value;
			template<class T> T& convert();
			// INFERRED: inline setter storing type then value
			template<class T> void set(const T& v)
			{
				type = &Type::singleton<T>();
				value = v;
			}
		};
	}
}

using RBX::Instance;
using RBX::Reflection::Value;
using RBX::Reflection::Type;

// INFERRED: target object type; the bound method takes and returns shared_ptr<Instance> by value.
struct ObjThis {
	boost::shared_ptr<Instance> method(boost::shared_ptr<Instance> a);
};
typedef boost::shared_ptr<Instance> (ObjThis::*InstFn)(boost::shared_ptr<Instance>);

// INFERRED: member-function descriptor with the method pointer at +0x38 and this-adjust at +0x3c
struct MemberFnDesc {
	char       pad[0x38];
	InstFn     fn;
	int        thisAdjust;
};

extern "C" void __fastcall fn_0049b810(MemberFnDesc* self, int unusedEdx, char* obj, Value* result, Value* arg)
{
	result->set(((ObjThis*)(obj + self->thisAdjust)->*(self->fn))(arg->convert< boost::shared_ptr<Instance> >()));
}
