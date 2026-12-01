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

#include <new>

// INFERRED: minimal stand-ins reproducing the mangled names and layout of
// RBX::Sky::prop_SkyRt (BoundProp<TextureId,1>). The class layout is inferred
// from the disassembly: vptr at +0, a heap pointer at +0x18 that is deleted,
// then the vptr is reset to the base vtable.

namespace RBX {

class TextureId
{
};

namespace Reflection {

// INFERRED: base descriptor class; its inline destructor only resets the vptr.
class PropertyDescriptor
{
public:
    PropertyDescriptor() {}
    virtual ~PropertyDescriptor() {}
    char pad[0x14];
};

// INFERRED: member at +0x18 whose destructor frees a heap buffer.
struct HeapHolder
{
    void* p;
    HeapHolder() : p(0) {}
    ~HeapHolder()
    {
        if (p)
            ::operator delete(p);
    }
};

template<class T, int N>
class BoundProp : public PropertyDescriptor
{
public:
    HeapHolder holder; // +0x18
    BoundProp() {}
    virtual ~BoundProp() {}
};

} // namespace Reflection

class Sky
{
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX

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

// INFERRED: RBX::Reflection::Value::sub_005641e0 (placeholder name for 005641e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/type.h"

double RBX::Reflection::Value::sub_005641e0() const
{
	if (isType<double>())
		return boost::any_cast<double&>(const_cast<boost::any&>(value));

	Value temporary(*this);
	return temporary.convert<double>();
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

// INFERRED: no class headers were available, so the object is accessed through raw offsets.
// INFERRED: this is the constructor of Reflection::EnumDesc<DebugSettings::ErrorReporting>.
// INFERRED: the exception-unwind states (the fs:[0] frame) are not reproduced with explicit destructors.

extern "C" int fn_006a0920(int a1);

// EnumDescriptor::EnumDescriptor(const char* name, const type_info& ti)
extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* ti);

// std::_Tree constructor (comparator and allocator by reference)
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);

// EnumDesc<ErrorReporting>::addPair(value, name)
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" char g_00945270[];  // INFERRED: typeid(DebugSettings::ErrorReporting)
extern "C" char g_0082e2f0[];  // INFERRED: EnumDesc vftable
extern "C" char g_0082e32c[];  // 'ErrorReporting'
extern "C" char g_0082e320[];  // 'DontReport'
extern "C" char g_0082e318[];  // 'Prompt'
extern "C" char g_0082e310[];  // 'Report'

static inline void initListHead(unsigned char* base, int off)
{
    void** member = (void**)(base + off);
    void** node = (void**)fn_006a0920(4);
    if (node)
        *node = member;
    else
        node = 0;
    member[0] = node;
    member[3] = 0;
    member[4] = 0;
    member[5] = 0;
}

extern "C" void* __fastcall fn_00564a60(void* self, int unusedEdx)
{
    unsigned char* p = (unsigned char*)self;
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, g_0082e32c, g_00945270);
    *(void**)p = (void*)g_0082e2f0;

    fn_00446110(p + 0x30, 0, &tmpB, &tmpA);
    fn_00446110(p + 0x50, 0, &tmpB, &tmpA);

    initListHead(p, 0x70);
    initListHead(p, 0x88);
    initListHead(p, 0xa0);
    initListHead(p, 0xb8);
    initListHead(p, 0xd0);

    fn_0064d530(self, 0, 0, g_0082e320);
    fn_0064d530(self, 0, 1, g_0082e318);
    fn_0064d530(self, 0, 2, g_0082e310);
    return self;
}
