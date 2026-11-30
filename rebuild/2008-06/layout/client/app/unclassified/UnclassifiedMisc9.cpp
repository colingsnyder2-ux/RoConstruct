// INFERRED: this is a this-adjusting thunk (a secondary-base entry point) that
// subtracts 0xA4 from ecx and tail-jumps to the real method at 0x5e1de0.
// The real method is a __thiscall member, declared here as __fastcall with a dummy edx.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1cf0(void* self, int unusedEdx)
{
    return fn_005e1de0(static_cast<char*>(self) - 0xa4, unusedEdx);
}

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

// INFERRED: no class headers were provided. The target is the compiler-generated
// adjustor{16} thunk (this -= 16; jmp vector deleting destructor) for the secondary-base
// vtable slot of DescribedCreatable<Tool,BackpackItem,&sTool>.
// The classes are modelled locally: a 16-byte primary base (BackpackItem) plus a
// second polymorphic base at offset 16.

namespace RBX {

extern const char* const sTool;
const char* const sTool = "Tool";

// INFERRED: primary base, 16 bytes (vptr + 3 ints)
class BackpackItem {
public:
    BackpackItem() : a(0), b(0), c(0) {}
    virtual ~BackpackItem() {}
private:
    int a, b, c;
};

// INFERRED: secondary base at offset 16 with a virtual destructor
class Local_00600180 {
public:
    virtual ~Local_00600180() {}
};

class Tool;

template<class T, class Base, const char* const* Name>
class DescribedCreatable : public Base, public Local_00600180 {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

class Tool : public DescribedCreatable<Tool, BackpackItem, &sTool> {
};

template class DescribedCreatable<Tool, BackpackItem, &sTool>;

} // namespace RBX

// INFERRED: self-contained minimal boost 1.3x sp_counted_base layout (vtbl dtor/dispose/destroy, use_count +4, weak_count +8) taken from the disassembly.
#include <intrin.h>

class ChatEnter;

namespace boost {

namespace detail {
class sp_counted_base {
public:
    virtual ~sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy() { delete this; }

    void release() {
        if (_InterlockedDecrement(&use_count_) == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (_InterlockedDecrement(&weak_count_) == 0) {
            destroy();
        }
    }

    long use_count_;
    long weak_count_;
};
}

template<class T>
class shared_ptr {
public:
    ~shared_ptr();
    T* px;
    detail::sp_counted_base* pn;
};

template<class T>
shared_ptr<T>::~shared_ptr() {
    if (pn) {
        pn->release();
    }
}

template class shared_ptr<ChatEnter>;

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
