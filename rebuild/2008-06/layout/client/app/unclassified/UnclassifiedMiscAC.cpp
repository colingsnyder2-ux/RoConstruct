#include <cstddef>

namespace RBX {

class TextureId {};

namespace Reflection {

// INFERRED: base descriptor class; its inline virtual dtor resets the vptr to the base vtable
class PropertyDescriptor {
public:
    PropertyDescriptor() {}
    virtual ~PropertyDescriptor() {}
    int pad[5];
};

// INFERRED: BoundProp<TextureId,1> owns a buffer pointer at offset 0x18
template<class T, int N>
class BoundProp : public PropertyDescriptor {
public:
    void* owned;
    BoundProp() : owned(0) {}
    virtual ~BoundProp()
    {
        if (owned)
            ::operator delete(owned);
    }
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX

// INFERRED: layout of BoundProp modeled as a file-local struct; object at 0x9746e0,
// pointer member at +0x18 (0x9746f8), vtable pointer at +0.
struct FakeBoundProp {
    const void* vtable;
    char pad[0x14];
    void* ptr;
};

extern FakeBoundProp prop_SkyRt_obj;
extern const char g_vtable_0080b730[];

extern "C" void fn_007fcd10(void);

#pragma comment(linker, "/alternatename:fn_007fcd10=??__F?prop_SkyRt@Sky@RBX@@2V?$BoundProp@VTextureId@RBX@@$00@Reflection@2@A@@YAXXZ")

extern "C" void fn_007fcd10(void)
{
    if (prop_SkyRt_obj.ptr)
        operator delete(prop_SkyRt_obj.ptr);
    prop_SkyRt_obj.vtable = g_vtable_0080b730;
}

// INFERRED: stand-in for the static BoundProp<TextureId,1> object layout.
extern "C" {
    extern void* g_009745f4;   // heap pointer member (e.g. owned string buffer)
    extern void* g_009745dc;   // vtable slot of the static prop object
    extern char  g_0080b730[]; // vtable of base descriptor class
}

// INFERRED: atexit destructor for RBX::Sky::prop_SkyRt
extern "C" void __cdecl fn_007fcdd0(void)
{
    if (g_009745f4)
        operator delete(g_009745f4);
    g_009745dc = (void*)g_0080b730;
}

// INFERRED: object layout; only the two floats at +0x14c (lower bound) and +0x150 (value) are used.
struct ClampedFloatObject {
    char  pad[0x14c];
    float minValue;   // +0x14c
    float value;      // +0x150
};

// INFERRED: global float upper bound at 0x8163a4
extern "C" float g_float_008163a4;
// INFERRED: property descriptor at 0x96d49c, passed to the change notifier
extern "C" char g_desc_0096d49c[];

// INFERRED: tail-called thiscall helper (property-changed raise) taking a descriptor pointer
extern "C" void __fastcall fn_0040db00(ClampedFloatObject* self, int unusedEdx, const void* desc);

extern "C" void __fastcall fn_004490c0(ClampedFloatObject* self, int unusedEdx, float v)
{
    float upper = g_float_008163a4;
    const float* p = (v > self->minValue) ? &v : &self->minValue;
    if (!(upper > *p))
        p = &upper;
    float result = *p;
    if (self->value != result) {
        self->value = result;
        fn_0040db00(self, 0, g_desc_0096d49c);
    }
}

// INFERRED: vtable-slots-only object (0xc8 bytes). Target is __thiscall (ecx) and tail-jumps to 0x563b40, so the "cdecl" ABI guess comes from the jmp. A member function matches the server-verified analog.
struct Local_005640a0
{
    unsigned long data[50];
    void fn_005640a0();
    void fn_00563b40();
};

void Local_005640a0::fn_005640a0()
{
    data[0] = 0x82e2ac;
    data[4] = 0x82e29c;
    data[5] = 0x82e294;
    data[8] = 0x82e28c;
    data[9] = 0x82e27c;
    data[17] = 0x82e26c;
    data[25] = 0x82e25c;
    data[33] = 0x82e24c;
    data[41] = 0x82e23c;
    data[49] = 0x82e22c;
    *(unsigned long*)0x96c318 = 0;
    fn_00563b40();
}
