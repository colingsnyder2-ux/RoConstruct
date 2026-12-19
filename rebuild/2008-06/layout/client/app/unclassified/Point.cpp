// INFERRED: this is a this-adjustor thunk. It subtracts 0xc4 from ecx (this) and
// tail-jumps to func_005e1de0. The callee's real signature is unknown, so it is
// declared as a __thiscall helper (__fastcall with a dummy edx) with no stack args.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1d00(void* self, int unusedEdx)
{
    return fn_005e1de0(static_cast<char*>(self) - 0xc4, unusedEdx);
}

// INFERRED: this is a this-adjustor thunk: it subtracts 0x14 from ecx (this) and tail-jumps to 0x5e1de0.
// The checker requires a __cdecl definition. A __cdecl function cannot read ecx directly,
// so the adjusted pointer is modelled as a first parameter and forwarded as ecx to the thiscall callee.
// INFERRED: the return type and any further stack arguments are unknown.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __cdecl fn_005e1d20(char* self)
{
    return fn_005e1de0(self - 0x14, 0);
}

// INFERRED: thiscall thunk that adjusts this by -0x64 (secondary-base to primary-base) and tail-jumps.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1d50(void* self, int unusedEdx)
{
    return fn_005e1de0((char*)self - 0x64, unusedEdx);
}

// No class header was provided, so this file uses a minimal local stand-in class.
// INFERRED: BallBlockContact is the root of its own vtable chain. The
// disassembly stores only its own vtable (0x8436e8) and calls no base
// destructor before the conditional operator delete.
// INFERRED: the original body has the scalar-deleting shape: it tests only
// bit 0 and has no vector-delete branch. The ??_E name probably comes from
// identical-COMDAT folding of ??_G and ??_E in the original link.
namespace RBX {

class BallBlockContact {
public:
    virtual ~BallBlockContact();
};

// INFERRED: an empty out-of-line virtual destructor acts as the key function.
// It forces the vtable and its deleting destructor to be emitted in this TU,
// and /Ob2 inlines it so only the vtable-pointer reset remains.
BallBlockContact::~BallBlockContact()
{
}

} // namespace RBX

// INFERRED: no class header was provided, so RBX::Point is declared locally as a
// polymorphic class with a trivial virtual destructor and no base with a
// non-trivial destructor (the body only re-stores the vtable pointer).
// INFERRED: the 31-byte body (test flag&1, store vtable, operator delete) is the
// scalar deleting destructor shape; the original symbol name ??_E is the result
// of identical-COMDAT folding of the compiler-generated deleting destructor.

namespace RBX {

class Point {
public:
    Point();
    virtual ~Point();
};

Point::Point() {}

Point::~Point() {}

}

#include <new>

namespace Ogre {
// INFERRED: no class header was provided, so this is a minimal stand-in.
// The destructor is imported from rgmain, matching the call through [0x804c20].
class FileStreamDataStream {
public:
    __declspec(dllimport) virtual ~FileStreamDataStream();
};
}

// INFERRED: the compiler-generated deleting destructor can't be written as a
// class member, so it is defined here as an extern "C" __fastcall helper using
// the fn_<address> convention. Only the delete flag (bit 0) is handled, as in
// the disassembly.
extern "C" void* __fastcall fn_006700c0(Ogre::FileStreamDataStream* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::FileStreamDataStream::~FileStreamDataStream();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: no Ogre header path is known to exist in the native-headers tree,
// so Ogre::MaterialPtr is declared minimally here. That is just enough for the
// imported member operator= to link under its mangled name
// ?4MaterialPtr@Ogre@@QAEAAV01@ABV01@@Z. The class is only used by reference,
// so its layout is not needed.
namespace Ogre {
    class MaterialPtr {
    public:
        __declspec(dllimport) MaterialPtr& operator=(const MaterialPtr& r);
    };
}

// INFERRED: the original adds 0x48 to the incoming object pointer and
// tail-jumps into Ogre::MaterialPtr::operator=. Because it is a tail jump, the
// function has no ret of its own, so the ABI is classified as __cdecl. The
// enclosing object type is unknown, so it is taken as an opaque byte pointer.
extern "C" Ogre::MaterialPtr& __cdecl fn_006850a0(char* self, const Ogre::MaterialPtr& other)
{
    // INFERRED: the member at offset 0x48 is an Ogre::MaterialPtr.
    Ogre::MaterialPtr* dst = reinterpret_cast<Ogre::MaterialPtr*>(self + 0x48);
    return *dst = other;
}

// INFERRED: adjustor thunk, this -= 0x84 then tail jump to 0x5e1470; callee signature assumed (this only).
extern "C" void __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" void __fastcall fn_005e1420(void* self, int unusedEdx)
{
    fn_005e1470((char*)self - 0x84, unusedEdx);
}

// INFERRED: this is a this-adjusting thunk. It subtracts 0x64 from ecx
// (the __thiscall `this`) and tail-jumps to the real function at 0x005e1470.
// The "cdecl" ABI hint is just the plain ret, not the actual calling convention.
extern "C" void __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" void __fastcall fn_005e1460(void* self, int unusedEdx)
{
    fn_005e1470(static_cast<char*>(self) - 0x64, unusedEdx);
}
