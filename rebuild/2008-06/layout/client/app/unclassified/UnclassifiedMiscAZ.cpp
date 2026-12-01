// INFERRED: the disassembly pushes no stack arguments before the call, so the
// callee is declared with zero stack args here, unlike the 2-arg prototype in
// the task text. It is probably the default constructor of a member (e.g. a
// vertex or point sub-object).
extern "C" int __fastcall fn_00542930(void* self, int unusedEdx);

namespace Wml {

// INFERRED: no class header was available, so this is a minimal layout.
template <class Real>
class ConvexHull2 {
public:
    class SortedVertex {
    public:
        SortedVertex();
        // INFERRED: members are unknown; the constructor only forwards to fn_00542930.
        Real m_afData[3];
    };
};

template <>
ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_00542930(this, 0);
}

} // namespace Wml

struct TreeSelf;
struct TreeOut;

// INFERRED: types opaque; names from callee conventions in the disassembly.
extern "C" void* __fastcall fn_00543580(TreeSelf* self, int unusedEdx, TreeSelf* arg1, int arg2);
extern "C" void __fastcall fn_0054e320(TreeOut* self, int unusedEdx, void* arg1);

extern "C" TreeOut* __fastcall fn_00541c70(TreeSelf* self, int unusedEdx, TreeOut* out, int key)
{
    fn_0054e320(out, 0, fn_00543580(self, 0, self, key));
    return out;
}

// INFERRED: takes one int argument and returns it plus 0x15 (cdecl)
extern "C" int fn_00541d90(int value)
{
    return value + 0x15;
}

// INFERRED: returns arg + 8 (cdecl, pointer-offset accessor); argument type unknown.
extern "C" char* fn_00541da0(char* self)
{
    return self + 8;
}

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

// INFERRED: the function takes one int-sized argument and returns it plus 0x1d (cdecl).
extern "C" int fn_00542e00(int value)
{
    return value + 0x1d;
}

// INFERRED: self is a pointer-to-pointer holder; returns first dword of pointee or 0.
extern "C" int __fastcall fn_00402400(int** self, int unusedEdx)
{
    int* p = *self;
    if (p)
        return *p;
    return 0;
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
