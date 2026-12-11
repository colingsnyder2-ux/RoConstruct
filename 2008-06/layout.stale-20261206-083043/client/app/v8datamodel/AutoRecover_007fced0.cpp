// INFERRED: header-free model of the compiler-generated atexit destructor
// for Sky::prop_SkyRt. The static object lives at 0x974750; its member at
// 0x974768 is a heap pointer, and the vtable is reset to 0x80b730.
extern void* g_00974768;
extern const void* g_00974750;
extern const char g_0080b730[];

extern "C" void fn_007fced0(void)
{
    if (g_00974768)
        operator delete(g_00974768);
    g_00974750 = g_0080b730;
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

// INFERRED: no class headers were available, so this is the EnumDesc<EnviromentalPhysicsThrottle>
// constructor written against raw member offsets and fn_ externs.
// It will not match the original's SEH unwind states, because no destructible members are declared.

extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);
extern "C" int fn_006a0920(int a1);

extern "C" char g_009452a0[];   // type_info of the enum (INFERRED)
extern "C" char g_0082e2fc[];   // vtable (INFERRED)

static void initList(char* base)
{
    // INFERRED: empty container with a freshly allocated sentinel node
    int* head = (int*)fn_006a0920(4);
    if (head)
        *head = (int)base;
    else
        head = 0;
    *(int**)base = head;
    *(int*)(base + 0xc) = 0;
    *(int*)(base + 0x10) = 0;
    *(int*)(base + 0x14) = 0;
}

extern "C" void* __fastcall fn_00564be0(void* self, int unusedEdx)
{
    char* p = (char*)self;
    char a[4];
    char b[4];

    fn_0056c590(self, 0, "EnviromentalPhysicsThrottle", g_009452a0);
    *(void**)p = (void*)g_0082e2fc;
    fn_00446110(p + 0x30, 0, b, a);
    fn_00446110(p + 0x50, 0, b, a);
    initList(p + 0x70);
    initList(p + 0x88);
    initList(p + 0xa0);
    initList(p + 0xb8);
    initList(p + 0xd0);

    fn_0064d530(self, 0, 0, "DefaultAuto");
    fn_0064d530(self, 0, 1, "Disabled");
    fn_0064d530(self, 0, 2, "Random");
    fn_0064d530(self, 0, 3, "Always");
    return self;
}

// INFERRED: layout of the static; only the vtable slot and the deleted pointer matter.
struct FakeProp {
    void* vtbl;
    char pad[0x14];
    void* owned;
};

extern FakeProp g_prop_SkyRt;
extern char g_vtbl_80b730[];

// INFERRED: stands in for the compiler-generated atexit destructor.
extern "C" void fn_007fcc90()
{
    if (g_prop_SkyRt.owned)
        operator delete(g_prop_SkyRt.owned);
    g_prop_SkyRt.vtbl = g_vtbl_80b730;
}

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
