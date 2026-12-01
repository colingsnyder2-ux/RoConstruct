// INFERRED: the call site pushes one argument and cleans it with "add esp, 4",
// so the callee behaves as a cdecl function taking one argument. This differs
// from the 3-stack-arg __thiscall declaration given in the prompt.
extern "C" int fn_0054c640(void* a1);

extern "C" int __fastcall fn_005423f0(void* self, int unusedEdx)
{
    // INFERRED: the field at +0x18 is a pointer; its real type is unknown.
    void* field = *(void**)((char*)self + 0x18);
    return fn_0054c640(field);
}

#include <stdlib.h>

// INFERRED: the CRT header did not declare this, so declare it as a dllimport (the call goes through an IAT slot).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator++ (element size 0x28).
// Layout: [0] = container pointer, [4] = current element pointer.
struct FnCont_00542930 {
    int pad[4];
    char* endPtr; // +0x10
};

struct FnIter_00542930 {
    void* cont;
    char* ptr;
};

// INFERRED: the call-site pushes no stack args, so the declared stack params are dropped.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" FnCont_00542930* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" FnIter_00542930* __fastcall fn_00542930(FnIter_00542930* self, int unusedEdx)
{
    if (!fn_00402410(self, 0)) {
        _invalid_parameter_noinfo();
    }
    if (!(self->ptr < fn_00402400(self, 0)->endPtr)) {
        _invalid_parameter_noinfo();
    }
    self->ptr += 0x28;
    return self;
}

// INFERRED: the function takes one int-sized argument and returns it plus 0x1d (cdecl).
extern "C" int fn_00542e00(int value)
{
    return value + 0x1d;
}

// INFERRED: takes a pointer argument and returns it offset by 0x14 bytes (cdecl).
extern "C" char* fn_00543630(char* base)
{
    return base + 0x14;
}

// INFERRED: the target takes one pointer argument and returns the address
// of the member at offset 0xc. The real types are unknown, so it is typed
// as a byte pointer.
extern "C" char* fn_00543640(char* self)
{
    return self + 0xc;
}

// INFERRED: 8-byte value returned via out pointer (arg1); arg2 unused. Callee is SortedVertex ctor (reset of *this).
extern "C" void __fastcall fn_005428f0(void* self, int unusedEdx);

extern "C" int* __fastcall fn_00544570(int* self, int unusedEdx, int* out, int unused)
{
    int a = self[0];
    int b = self[1];
    fn_005428f0(self, 0);
    out[0] = a;
    out[1] = b;
    return out;
}

// INFERRED: no class header was provided, so a minimal local declaration of
// Wml::ConvexHull2<float>::SortedVertex stands in for it. The real layout is
// unknown. The callee at 0x5446d0 carries the same mangled name as the target
// in the disassembly comment; it is probably a member sub-object constructor
// (for example Vector2<float>), so it is declared as a plain extern "C" helper.

extern "C" void __fastcall fn_005446d0(void* self, int unusedEdx);

namespace Wml {

template <class Real>
class ConvexHull2;

template <>
class ConvexHull2<float>
{
public:
    class SortedVertex
    {
    public:
        SortedVertex();

        // INFERRED: member layout
        float m_fPoint[2];
        int   m_iIndex;
    };
};

ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_005446d0(this, 0);
}

} // namespace Wml
