// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Log.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include <afxwin.h>

namespace RBX
{
	void Debugable::dump(std::ostream& stream)
	{
		const std::type_info& type = typeid(*this);
		stream << type.name();
	}

	Debugable::AssertAction Debugable::assertAction = Debugable::IgnoreAssert; // 0094627c (.data, initial 1)
	bool Debugable::validatingDebug = false;                                   // 00974ac0 (.bss)
	Log::Severity Log::aggregateWorstSeverity = Log::Information; // INFERRED: address unknown, zero-initialised
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

// INFERRED: global std::string at 0x97da68 holding "q0adorn"; storage defined elsewhere
extern std::string g_0097dad4;

// INFERRED: atexit destructor stub for g_0097dad4 at 0x801470
extern "C" void __cdecl fn_00801450(void);

extern "C" void __cdecl fn_007f8fb0(void)
{
	new (&g_0097dad4) std::string("q0adorn");
	atexit(fn_00801450);
}

// INFERRED: derived std::exception subclass with no extra members; its dtor sets the vtable and tail-jumps to ~exception.
struct DerivedException : public std::exception
{
	virtual ~DerivedException() {}
};

extern "C" void __fastcall fn_00568410(DerivedException* self, int unusedEdx)
{
	self->DerivedException::~DerivedException();
}

// INFERRED: file-local layout; offsets taken from the disassembly (multiple-inheritance vptrs at 0, 0x20, 0x10c).
struct Local_0043d6c0
{
	char pad[0x130];
	int field130;
	int field134;
	int field138;
};

extern "C" void __fastcall fn_0043c020(Local_0043d6c0* self, int unusedEdx, int a, int b);

extern "C" Local_0043d6c0* __fastcall fn_0043d6c0(Local_0043d6c0* self, int unusedEdx, int a, int b)
{
	// edx passed through untouched: the original callee is plain __thiscall, so no edx setup is emitted.
	fn_0043c020(self, unusedEdx, a, b);
	self->field138 = 0;
	self->field134 = 0;
	self->field130 = 0;
	*(int*)self = 0x81497c;
	*(int*)((char*)self + 0x20) = 0x81491c;
	*(int*)((char*)self + 0x10c) = 0x814914;
	return self;
}

// INFERRED: sign(v) is 1 / -1 / 0; the constant at 0x81c3b8 is taken as -1.0f.
// INFERRED: signature (float* out, const float* in, int n) from the cdecl stack args.
static inline float signOf(float v)
{
	return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f);
}

extern "C" float* fn_004672e0(float* out, const float* in, int n)
{
	out[0] = in[0];
	out[1] = in[1];
	out[0] += signOf(in[0]) * (float)n;
	out[1] += signOf(in[1]) * (float)n;
	return out;
}

// INFERRED: object with a vtable; slot 5 (+0x14) is a bool(int key) query (e.g. isKeyDown).
struct KeyQuery
{
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual bool isKeyDown(int key);
};

extern "C" bool __fastcall fn_004674a0(KeyQuery* self, int unusedEdx)
{
	return self->isKeyDown(0x77) || self->isKeyDown(0x73) || self->isKeyDown(0x61) || self->isKeyDown(0x64) ||
	       self->isKeyDown(0x111) || self->isKeyDown(0x112) || self->isKeyDown(0x114) || self->isKeyDown(0x113);
}

int keep_CComCtlWrapperRecovery_00422000()
{
	CComCtlWrapper w;
	CComCtlWrapper::ImageList_EndDrag_Type (CComCtlWrapper::*p0)() = &CComCtlWrapper::GetProcAddress_ImageList_EndDrag;
	CComCtlWrapper::ImageList_DragEnter_Type (CComCtlWrapper::*p1)() =
	    &CComCtlWrapper::GetProcAddress_ImageList_DragEnter;
	CComCtlWrapper::ImageList_DragLeave_Type (CComCtlWrapper::*p2)() =
	    &CComCtlWrapper::GetProcAddress_ImageList_DragLeave;
	CComCtlWrapper::ImageList_DragMove_Type (CComCtlWrapper::*p3)() =
	    &CComCtlWrapper::GetProcAddress_ImageList_DragMove;
	CComCtlWrapper::ImageList_DragShowNolock_Type (CComCtlWrapper::*p4)() =
	    &CComCtlWrapper::GetProcAddress_ImageList_DragShowNolock;
	(w.*p0)();
	(w.*p1)();
	(w.*p2)();
	(w.*p3)();
	(w.*p4)();
	return 0;
}
#pragma float_control(pop)

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void(__thiscall* construct_bad_cast)(void*, const char*);
extern bool(__thiscall* type_info_equal)(const void*, const void*);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00946380[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void*);

struct Holder
{
	virtual ~Holder();
	virtual const void* type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
	unsigned long storage[3];
	BadCast();
	~BadCast();
};

inline BadCast::BadCast()
{
	construct_bad_cast(this, "bad cast");
	storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void* __cdecl fn_00584590(Holder** operand)
{
	if (operand)
	{
		const void* type = *operand ? (*operand)->type() : static_cast<const void*>(g_00929614);

		if (type_info_equal(type, static_cast<const void*>(g_00946380)))
		{
			void* result = reinterpret_cast<char*>(*operand) + 4;
			if (result)
				return result;
		}
	}

	BadCast error;
	fn_0040a3f0(&error);
}

// INFERRED: the 8-byte values are small pair structs (e.g. points/sizes), copied as two dwords.
struct Pair8
{
	int a;
	int b;
};

extern "C" Pair8* __fastcall fn_00540660(void* self, int unusedEdx, void* a1);
extern "C" Pair8* __fastcall fn_00540630(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00541400(void* self, int unusedEdx, void* a1, int a2, int a3, int a4, int a5);

extern "C" int __fastcall fn_00540780(void* self, int unusedEdx)
{
	Pair8 tmp1;
	Pair8 tmp2;
	Pair8 out;

	Pair8 first = *fn_00540660(self, 0, &tmp1);
	Pair8 second = *fn_00540630(self, 0, &tmp2);

	return fn_00541400(self, 0, &out, second.a, second.b, first.a, first.b);
}

// INFERRED: the function returns whether the first dword of the object is non-null.
struct Fn_005407e0_Obj
{
	void* ptr;
};

extern "C" bool __fastcall fn_005407e0(Fn_005407e0_Obj* self, int unusedEdx)
{
	return self->ptr != 0;
}

// INFERRED: the CRT header in this toolchain does not declare this, so declare it here.
// The call goes through an import-table slot, hence dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator== (iterator base at +0, pointer at +4).
struct CheckedIter
{
	void* _Container; // +0 (iterator base / proxy)
	void* _Ptr;       // +4
};

// INFERRED: the disassembly pushes no stack args to this callee, so it is declared with none
// instead of the two stack args suggested; it returns a bool in al.
extern "C" bool __fastcall fn_00402410(void* self, int unusedEdx);
// std::_Iterator_base_aux::_Same_container(const _Iterator_base_aux&) const
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, const void* other);

extern "C" bool __fastcall fn_00540ed0(CheckedIter* self, int unusedEdx, const CheckedIter* right)
{
	if (!fn_00402410(self, 0) || !fn_004d71d0(self, 0, right))
	{
		_invalid_parameter_noinfo();
	}
	return self->_Ptr == right->_Ptr;
}

// INFERRED: layout from disassembly; field +4 is a pointer to an object whose +8 slot holds a freshly built 8-byte node.
extern "C" void __fastcall fn_004f0840(void* self, int unusedEdx); // zeroPointer

struct Node;
extern "C" Node* __fastcall fn_005f1270(Node* self, int unusedEdx, int a, int b); // CSize(int,int)

struct Node
{
	int a, b;

	static void* operator new(unsigned size) { return ::operator new(size); }
};

struct Target
{
	int unk0;

	struct Obj
	{
		int pad0, pad4;
		Node* slot;
	}* ptr;
};

extern "C" void __fastcall fn_005412b0(Target* self, int unusedEdx, Target::Obj* arg)
{
	fn_004f0840(self, 0);
	self->ptr = arg;
	if (self->ptr)
	{
		Node* n = new Node;
		Node* r = n ? fn_005f1270(n, 0, (int)self, (int)(self->ptr->slot)) : 0;
		self->ptr->slot = r;
	}
}

// INFERRED: no headers were available, so these are opaque local stand-ins for the Ogre types.
struct OgreQuaternion;
struct OgreRadian;
struct OgreVector3;

// Ogre::Quaternion::Quaternion(const Radian&, const Vector3&), at 0x5426f0.
// INFERRED: the callee is thiscall (ecx = quaternion) with two stack args, so it is declared fastcall with a dummy edx.
extern "C" OgreQuaternion* __fastcall fn_005426f0(
    OgreQuaternion* self, int unusedEdx, const OgreRadian* angle, const OgreVector3* axis);

// INFERRED: the target is thiscall with ecx = a Vector3* (the axis).
// It forwards (this = arg1, angle = arg3, axis = ecx) to the Quaternion constructor and returns arg1.
// arg2 is unused.
extern "C" OgreQuaternion* __fastcall fn_00541360(
    OgreVector3* self, int unusedEdx, OgreQuaternion* out, int arg2, const OgreRadian* angle)
{
	fn_005426f0(out, 0, angle, self);
	return out;
}

// INFERRED: Face type opaque; only pointers passed through to the callee.
struct ConvexClipperFace;

extern "C" void fn_00545f10(ConvexClipperFace* first, ConvexClipperFace* last, void* alloc);

// INFERRED: thiscall member of a std::vector-like container; self+8 is the embedded allocator.
extern "C" void __fastcall fn_005414a0(void* self, int unusedEdx, ConvexClipperFace* first, ConvexClipperFace* last)
{
	fn_00545f10(first, last, (char*)self + 8);
}
#pragma float_control(pop)
