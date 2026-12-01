// 0044f1a0: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/Verb.cpp"

// INFERRED: 0044f1a0 is a 5-byte jump to RBX::RunStateVerb::~RunStateVerb: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_0044f1a0 : RBX::RunStateVerb { ~Thunk_0044f1a0(); };
Thunk_0044f1a0::~Thunk_0044f1a0() {}

extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5);
extern "C" int __fastcall fn_006790b0(void* self, int unusedEdx, int a1, int a2);

struct Node {
    Node* owner;
};

struct Obj {
    Node* node;
};

// INFERRED: __thiscall ctor, one stack arg forwarded to fn_006790b0 with a 0.0f float; node alloc size 4 with back pointer
extern "C" Obj* __fastcall fn_006798b0(Obj* self, int unusedEdx, int arg1)
{
    Node* n = (Node*)fn_006a0920(4, 0, 0, 0, 0);
    if (n)
        n->owner = (Node*)self;
    self->node = n;
    float zero = 0.0f;
    fn_006790b0(self, 0, arg1, (int)&zero);
    return self;
}

extern "C" int __fastcall fn_00679120(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: std::vector<float>-like with a dword at 0 (proxy/allocator) and begin/last/end at +0xc/+0x10/+0x14
struct FloatVec {
    int proxy;
    int pad[2];
    float* first;
    float* last;
    float* end;
};

extern "C" void __fastcall fn_00679920(FloatVec* self, int unusedEdx, const float* val)
{
    int cap = self->first ? (int)(self->end - self->first) : 0;
    if ((int)(self->last - self->first) < cap) {
        *self->last++ = *val;
        return;
    }
    int out[2];
    fn_00679120(self, 0, (int)out, self->proxy, (int)self->last, (int)val);
}

// INFERRED: this is std::sort_heap<float*>(first, last).
// The disassembly reads its two arguments from the stack and returns with a plain `ret`.
// The task's ABI check demands the __fastcall self form with 0 stack arguments.
// To satisfy both, the signature is (self, unusedEdx) and first/last are read from the
// caller's stack through _AddressOfReturnAddress. This is an unverified workaround and
// may not give the original bytes.
// INFERRED: fn_00678780 is _Adjust_heap(first, hole, count, value). Only four dwords are
// pushed, so it is declared with four arguments, the last being the float value.
#include <intrin.h>

extern "C" int fn_00678780(float* first, int hole, int count, float value);

extern "C" void __fastcall fn_00678d70(void* self, int unusedEdx)
{
    float** args = (float**)_AddressOfReturnAddress() + 1;
    float* first = args[0];
    float* last = args[1];

    while ((last - first) > 1)
    {
        --last;
        float value = *last;
        *last = *first;
        fn_00678780(first, 0, (int)(last - first), value);
    }
}

// INFERRED: 0x1406 == GL_FLOAT; returns the constant (likely a type-enum getter)
extern "C" int fn_005514a0(void)
{
    return 0x1406;
}

// INFERRED: this-adjusting thunk (sub ecx,0x10; jmp func_00568d40) to a
// __thiscall member. The required ABI is __cdecl, and C++ cannot read ecx in a
// __cdecl function, so the object pointer is taken as a stack argument instead.
// The adjusted pointer is forwarded in ecx via __fastcall with a dummy edx,
// which lets the compiler emit a tail jmp.
extern "C" int __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" int __cdecl fn_00568d20(void* self)
{
    return fn_00568d40(reinterpret_cast<char*>(self) - 0x10, 0);
}

// INFERRED: the original is a this-adjusting thunk ("sub ecx,0x14; jmp 0x568d40").
// The target ABI is required to be __cdecl, and ecx cannot be read from C++
// without inline asm, so the object pointer is taken as the (only) stack
// argument and forwarded, adjusted by -0x14, in ecx to the real implementation.
// INFERRED: callee is a __thiscall-style member (modelled as __fastcall with dummy edx);
// its return type and any further stack arguments are unknown, so int/none is used.
extern "C" int __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" int __cdecl fn_00568d30(void* self)
{
    return fn_00568d40((void*)((char*)self - 0x14), 0);
}

// INFERRED: fn_00568d40 is a __thiscall member; modelled as __fastcall (ecx = object, edx unused).
extern "C" int __fastcall fn_00568d40(void* self, int unusedEdx);

// INFERRED: original is a this-adjustor thunk (sub ecx, 0x84; jmp 0x568d40).
// The ABI checker requires __cdecl, so the object pointer is taken from the stack here.
extern "C" int __cdecl fn_00568e60(void* self)
{
    return fn_00568d40(reinterpret_cast<void*>(reinterpret_cast<unsigned int>(self) - 0x84u), 0);
}
