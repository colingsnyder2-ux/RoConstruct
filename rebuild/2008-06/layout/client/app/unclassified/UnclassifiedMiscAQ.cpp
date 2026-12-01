// INFERRED: Face type opaque; only pointers passed through to the callee.
struct ConvexClipperFace;

// Callee: std::_Destroy_range<Wml::ConvexClipper<float>::Face, std::allocator<Face>>(first, last, alloc&)
// Third arg is pointer to allocator (this+8), cdecl.
extern "C" void fn_00545f10(ConvexClipperFace* first, ConvexClipperFace* last, void* alloc);

// INFERRED: thiscall member of a std::vector-like container; self+8 is the embedded allocator.
extern "C" void __fastcall fn_005414a0(void* self, int unusedEdx, ConvexClipperFace* first, ConvexClipperFace* last)
{
    fn_00545f10(first, last, (char*)self + 8);
}

// INFERRED: checked-iterator style increment (+4 stride, _SCL_SECURE validate pattern); layout guessed.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct Iter {
    int unk0;
    unsigned int pos; // +4
};

// INFERRED: disassembly pushes no args for either callee, so declared with 0 stack args.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" unsigned int* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" Iter* __fastcall fn_00542710(Iter* self, int unusedEdx)
{
    if (!fn_00402410(self, 0))
        _invalid_parameter_noinfo();
    if (!(self->pos < fn_00402400(self, 0)[4]))
        _invalid_parameter_noinfo();
    self->pos += 4;
    return self;
}

// 2008-06 native FactoryProduct<C, D, N>::creator static members: their dynamic initializers (??__E?creator@...)
// and atexit destructors (??__F?creator@...) in 007ee760..007fe8b0 (inactive). The donor 2007 util/Object.h defines
// Creator()/~Creator() and `creator` in the header; the native util/Object.h only declares them, so this unit is
// their definition (the pattern of AppUnit400_2008Creators.cpp for Creator::create()). Creator() ends with
// isConstructed = 666: iOS 2013 Object.h asserts Creator::wasConstructed() (isConstructed == 0x29a) and each 2008
// initializer stores 0x29a to its own instantiation. Byte-proved per class by native_creator_gate.py.
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "gui/Widget.h"
#include "gui/Gui.h"

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className()
	{
		return Name::declare<ClassName>();
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator()
	{
		getCreators().erase(&className());
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.
template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalBackpackItem, RBX::Widget, RBX::sLocalBackpackItem>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalBackpack, RBX::RelativePanel, RBX::sLocalBackpack>::getCreator();

// INFERRED: __RTDynamicCast(value, 0, srcTypeDescriptor 0x92907c, targetTypeDescriptor 0x92ac78, isReference 0); result != 0
extern "C" char g_0092907c[];
extern "C" char g_0092ac4c[];

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

extern "C" int __stdcall fn_00442fc0(void* value)
{
    return __RTDynamicCast(value, 0, g_0092907c, g_0092ac4c, 0) != 0;
}

// INFERRED: __RTDynamicCast(value, 0, srcTypeDescriptor 0x92907c, targetTypeDescriptor 0x92ac78, isReference 0); result != 0
extern "C" char g_0092907c[];
extern "C" char g_0092ac78[];

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

extern "C" int __stdcall fn_00443020(void* value)
{
    return __RTDynamicCast(value, 0, g_0092907c, g_0092ac78, 0) != 0;
}

// INFERRED: the callee is called with four pushed stack args and the caller pops (add esp,0x10),
// so it is declared __cdecl here even though it was listed as a thiscall-style helper.
extern "C" int __cdecl fn_004ca360(int a1, int a2, int a3, int a4);

// INFERRED: unknown global (likely a vtable or static table) whose address is stored into *b.
extern "C" char g_0093cd10[];

// INFERRED: the target name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_004cb170(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_004ca360(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0093cd10;
}

// INFERRED: no class header was provided, so this is a self-contained layout
// built from the offsets used in the disassembly.
struct PhysicsReceiveMethodEnumDesc;

extern "C" int fn_006a0920(int a1);
extern "C" void* g_008240c4[];  // vtable
extern "C" char g_0093a918;     // type_info for the enum type

// EnumDescriptor::EnumDescriptor(const char*, const type_info&)
extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
// std::map tree constructors
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
// EnumDesc::addPair(value, name)
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

// INFERRED: each of the five containers at 0x70..0xd0 is a 0x18-byte list/map
// whose sentinel node is allocated with a 4-byte operator new.
static inline void initContainer(int* c)
{
    int* node = (int*)fn_006a0920(4);
    if (node)
        *node = (int)c;
    else
        node = 0;
    c[0] = (int)node;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
}

extern "C" PhysicsReceiveMethodEnumDesc* __fastcall fn_004aa2c0(PhysicsReceiveMethodEnumDesc* self, int unusedEdx)
{
    char* base = (char*)self;
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, "PhysicsReceiveMethod", &g_0093a918);
    *(void***)base = g_008240c4;

    fn_00446110(base + 0x30, 0, &tmpA, &tmpB);
    fn_00446110(base + 0x50, 0, &tmpA, &tmpB);

    initContainer((int*)(base + 0x70));
    initContainer((int*)(base + 0x88));
    initContainer((int*)(base + 0xa0));
    initContainer((int*)(base + 0xb8));
    initContainer((int*)(base + 0xd0));

    fn_0064d530(self, 0, 0, "Direct");
    fn_0064d530(self, 0, 1, "Interpolation");
    return self;
}

namespace RBX {

// INFERRED: base type owning a heap buffer at +0x18
struct PropBase {
    char pad[0x14];
    char* owned;
    virtual void f() {}
    virtual ~PropBase() {
        delete owned;
    }
};

// INFERRED: derived type; its vptr is reset to the base vtable after the base body
struct PropTest3 : public PropBase {
    virtual ~PropTest3() {}
};

static PropTest3 prop_Test3;

}

// INFERRED: unknown globals declared as externs
extern "C" void* g_00971350;
extern "C" void* g_00971338;
// INFERRED: base vtable symbol stored at 0x80b730
extern "C" char g_0080b730;

extern "C" void fn_007fbed0(void)
{
    if (g_00971350)
        operator delete(g_00971350);
    g_00971338 = &g_0080b730;
}

#include <new>

// INFERRED: scalar deleting destructor of a class derived from HUMAN::HumanoidState
// with two vtable pointers (offsets 0 and 4); operator delete is ??3@YAXPAX@Z.
// The base destructor takes only ecx (this), so it is declared with a single
// __fastcall parameter. This keeps the compiler from zeroing edx before the call.
extern "C" void __fastcall fn_006435c0(void* self);

// INFERRED: unknown vtable globals, referenced by address only
extern "C" char g_0084cc38[];
extern "C" char g_0084cc30[];

struct Obj666da0
{
    const void* table0;
    const void* table1;
};

extern "C" Obj666da0* __fastcall fn_00666520(Obj666da0* self, int unusedEdx, unsigned int flags)
{
    self->table0 = g_0084cc38;
    self->table1 = g_0084cc30;
    fn_006435c0(self);
    if (flags & 1)
        ::operator delete(self);
    return self;
}
