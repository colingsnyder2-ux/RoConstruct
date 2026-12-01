// INFERRED: the function returns whether the first dword of the object is non-null.
struct Fn_005407e0_Obj {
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
struct CheckedIter {
    void* _Container;   // +0 (iterator base / proxy)
    void* _Ptr;         // +4
};

// INFERRED: the disassembly pushes no stack args to this callee, so it is declared with none
// instead of the two stack args suggested; it returns a bool in al.
extern "C" bool __fastcall fn_00402410(void* self, int unusedEdx);
// std::_Iterator_base_aux::_Same_container(const _Iterator_base_aux&) const
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, const void* other);

extern "C" bool __fastcall fn_00540ed0(CheckedIter* self, int unusedEdx, const CheckedIter* right)
{
    if (!fn_00402410(self, 0) || !fn_004d71d0(self, 0, right)) {
        _invalid_parameter_noinfo();
    }
    return self->_Ptr == right->_Ptr;
}

// INFERRED: layout from disassembly; field +4 is a pointer to an object whose +8 slot holds a freshly built 8-byte node.
extern "C" void* __cdecl fn_006a0920(unsigned size);  // cdecl: push 8 / add esp,4 (really operator new)
extern "C" void __fastcall fn_004f0840(void* self, int unusedEdx);  // zeroPointer

struct Node;
extern "C" Node* __fastcall fn_005f1270(Node* self, int unusedEdx, int a, int b);  // CSize(int,int)

struct Node {
    int a, b;
    static void* operator new(unsigned size) { return fn_006a0920(size); }
};

struct Target {
    int unk0;
    struct Obj { int pad0, pad4; Node* slot; }* ptr;
};

extern "C" void __fastcall fn_005412b0(Target* self, int unusedEdx, Target::Obj* arg)
{
    fn_004f0840(self, 0);
    self->ptr = arg;
    if (self->ptr) {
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
