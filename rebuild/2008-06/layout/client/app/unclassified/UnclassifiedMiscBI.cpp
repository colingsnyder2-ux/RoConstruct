// INFERRED: no headers were available, so these are opaque local stand-ins for the Ogre types.
struct OgreQuaternion;
struct OgreRadian;
struct OgreVector3;

// Ogre::Quaternion::Quaternion(const Radian&, const Vector3&), at 0x5426f0.
// INFERRED: the callee is thiscall (ecx = quaternion) with two stack args, so it is declared fastcall with a dummy edx.
extern "C" OgreQuaternion* __fastcall fn_005426f0(OgreQuaternion* self, int unusedEdx,
                                                  const OgreRadian* angle,
                                                  const OgreVector3* axis);

// INFERRED: the target is thiscall with ecx = a Vector3* (the axis).
// It forwards (this = arg1, angle = arg3, axis = ecx) to the Quaternion constructor and returns arg1.
// arg2 is unused.
extern "C" OgreQuaternion* __fastcall fn_00541360(OgreVector3* self, int unusedEdx,
                                                  OgreQuaternion* out, int arg2,
                                                  const OgreRadian* angle)
{
    fn_005426f0(out, 0, angle, self);
    return out;
}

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

#include <map>
#include <string>

namespace RBX { class Name; }

struct Mutex;

// INFERRED: callee signatures from the disassembly; lookup key is a std::string passed by reference.
extern "C" void fn_00557330(void (*once)(), long& flag);
extern "C" void fn_00553970();
extern "C" void fn_00554160();
extern "C" std::map<std::string, const RBX::Name*>& fn_00553f20();
extern "C" Mutex& fn_00553910();
extern "C" void __fastcall fn_00594ce0(Mutex* m, int unusedEdx);
extern "C" void __fastcall fn_00594d00(Mutex* m, int unusedEdx);

extern long g_00973a2c;
extern long g_009739d4;
extern const RBX::Name* g_009739d0;

// INFERRED: scoped lock over the boost::mutex returned by moo2()
struct ScopedLock {
    Mutex* m;
    ScopedLock(Mutex& mm) : m(&mm) { fn_00594ce0(m, 0); }
    ~ScopedLock() { fn_00594d00(m, 0); }
};

extern "C" const RBX::Name* fn_00554180(const std::string& key)
{
    fn_00557330(fn_00553970, g_009739d4);
    ScopedLock lock(fn_00553910());

    typedef std::map<std::string, const RBX::Name*> Map;
    Map::iterator it = fn_00553f20().find(key);
    if (it == fn_00553f20().end()) {
        fn_00557330(fn_00554160, g_00973a2c);
        return g_009739d0;
    }
    return it->second;
}

#include <stdlib.h>

// INFERRED: opaque storage for the SignalDesc global at 0x97abec
struct SignalDescObj {
    void ctor(const char* name, const char* part);
};
extern SignalDescObj g_0097abec;

extern "C" void fn_007ffa30(void);

extern "C" void fn_007f6e40(void)
{
    g_0097abec.ctor("AssemblyAdded", "part");
    atexit(fn_007ffa30);
}
