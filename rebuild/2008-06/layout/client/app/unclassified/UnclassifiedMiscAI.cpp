extern "C" char g_0080ee30[];   // INFERRED: unnamed global at 0x0080ee30 in the original

// Thiscall helper with 0 stack args, modelled as __fastcall with only the object pointer (ecx).
extern "C" void __fastcall fn_00497740(void* self);
// StringConverter<CoordinateFrame>::convertToValue analog: 1 pushed arg, caller pops.
extern "C" bool __cdecl fn_0060a2f0(const void* a1);
extern "C" void* __cdecl fn_006a0920(unsigned int a1);
// The caller pops all pushes ("add esp, 0xc" covers the 0x30 push plus these two), so this is cdecl.
extern "C" void __cdecl fn_00419010(void* a1, const void* a2);

// INFERRED: shared-pointer-like dword at stack offset 8 of the by-value argument block,
// destroyed by the callee (fn_00497740 on [esp+0x20]).
struct Local_0041c8f0_Shared {
    unsigned int object;
    ~Local_0041c8f0_Shared() { fn_00497740(this); }
};

// INFERRED: object layout from the stores at [esi], [esi+8].
struct Local_0041c8f0_Self {
    const void* manager;
    unsigned int reserved;
    void* storage;
};

// INFERRED: the 13 stack dwords form one contiguous by-value argument block;
// only the dword at offset 8 has a destructor.
extern "C" Local_0041c8f0_Self* __fastcall fn_0041c8f0(Local_0041c8f0_Self* self, int unusedEdx,
                                                     unsigned int a1, unsigned int a2,
                                                     Local_0041c8f0_Shared a3,
                                                     unsigned int a4, unsigned int a5,
                                                     unsigned int a6, unsigned int a7,
                                                     unsigned int a8, unsigned int a9,
                                                     unsigned int a10, unsigned int a11,
                                                     unsigned int a12, unsigned int a13)
{
    self->manager = 0;
    if (!fn_0060a2f0(&a1)) {
        void* p = fn_006a0920(48);
        fn_00419010(p, &a1);
        self->storage = p;
        self->manager = reinterpret_cast<const void*>(((int)&g_0080ee30));
    } else {
        self->manager = 0;
    }
    return self;
}

#include <new>

// INFERRED: the code is a boost::function-style copy. A vtable pointer sits at +0
// and its manager(in, out, op) is called with op 0 (clone) on the functor buffer at +8.
struct FnVTable {
    void (__cdecl *manager)(const void* in, void* out, int op);
};

struct FnBase {
    const FnVTable* vtable;
    int pad;
    char buffer[16];

    FnBase() : vtable(0) {}
    ~FnBase() {}  // INFERRED: nontrivial destructor, which explains the SEH frame in the original
    FnBase(const FnBase& o) : vtable(0)
    {
        if (o.vtable) {
            vtable = o.vtable;
            o.vtable->manager(&o.buffer[0], &buffer[0], 0);
        }
    }
};

// INFERRED: class with a vptr, one unknown field at +4, and the function holder at +8.
struct Fn42b010Obj {
    int unknown4;
    FnBase fn;

    explicit Fn42b010Obj(const FnBase* f) : fn(*f) {}
    virtual ~Fn42b010Obj() {}
};

extern "C" Fn42b010Obj* __fastcall fn_0042b010(Fn42b010Obj* self, int unusedEdx, const FnBase* f)
{
    return new (self) Fn42b010Obj(f);
}

// INFERRED: cdecl with 4 stack args; ecx at the call is leftover arg3, not a real this.
extern "C" int __fastcall fn_0046a010(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, float a6);

extern "C" int fn_0046a100(int a1, int a2, int a3, int a4)
{
    return fn_0046a010((void*)a3, 0, a1, a2, a3, a4, 6, 0.0f);
}

// INFERRED: no headers describe the objects involved, so the interfaces are
// declared as minimal COM-style vtables. The calls are made through the
// vtable slots seen in the disassembly.

namespace ATL {
    void __stdcall AtlThrowImpl(long hr);
}

// INFERRED: the two data addresses (0x81f038, 0x850114) look like GUIDs/IIDs.
struct FakeGuid { unsigned long d1; unsigned short d2, d3; unsigned char d4[8]; };
extern "C" const FakeGuid g_data_0081f038;
extern "C" const FakeGuid g_data_00850114;

// INFERRED: interface held at this+0x174, slot 3 is a QueryService-like call.
struct IFirst {
    virtual long __stdcall s0() = 0;
    virtual long __stdcall s1() = 0;
    virtual long __stdcall s2() = 0;
    virtual long __stdcall Query(const FakeGuid* id, void** out, int extra) = 0;
};

struct SetupBlock {
    unsigned long cb;
    unsigned long a;
    unsigned long b;
    unsigned long c;
    unsigned long flags;
};

// INFERRED: interface stored at this+0x17c; slot 11 takes an id, slot 6 takes (int, struct*).
struct ISecond {
    virtual long __stdcall s0() = 0;
    virtual long __stdcall s1() = 0;
    virtual long __stdcall s2() = 0;
    virtual long __stdcall s3() = 0;
    virtual long __stdcall s4() = 0;
    virtual long __stdcall s5() = 0;
    virtual long __stdcall Configure(int flag, SetupBlock* blk) = 0;
    virtual long __stdcall s7() = 0;
    virtual long __stdcall s8() = 0;
    virtual long __stdcall s9() = 0;
    virtual long __stdcall s10() = 0;
    virtual long __stdcall SetId(const FakeGuid* id) = 0;
};

extern "C" void __fastcall fn_004675e0(void* self, int unusedEdx)
{
    char* base = (char*)self;
    IFirst* first = *(IFirst**)(base + 0x174);
    ISecond** slot = (ISecond**)(base + 0x17c);

    long hr = first->Query(&g_data_0081f038, (void**)slot, 0);
    if (hr < 0)
        ATL::AtlThrowImpl(hr);

    hr = (*slot)->SetId(&g_data_00850114);
    if (hr < 0)
        ATL::AtlThrowImpl(hr);

    ISecond* second = *slot;
    SetupBlock blk;
    blk.cb = 0x14;
    blk.a = 0x10;
    blk.b = 0;
    blk.c = 0;
    blk.flags = 0x800;
    hr = second->Configure(1, &blk);
    if (hr < 0)
        ATL::AtlThrowImpl(hr);
}

// INFERRED: unnamed getter returning dword member at +0x5c
extern "C" int __fastcall fn_00469080(char* self, int unusedEdx)
{
    return *(int*)(self + 0x5c);
}

namespace G3D {
// INFERRED: minimal Vector2 layout (x, y floats) from the [eax]/[eax+4] accesses
class Vector2 {
public:
    float x, y;
    static const Vector2& zero();
};
}

extern "C" void fn_004692f0(const G3D::Vector2* a, G3D::Vector2* b, G3D::Vector2* c)
{
    // INFERRED: arg roles from stack slots esp+4, esp+8, esp+0xc
    const G3D::Vector2& z = G3D::Vector2::zero();
    b->x = z.x;
    b->y = z.y;
    c->x = a->x + c->x;
    c->y = a->y + c->y;
}

// INFERRED: the 256-dword table at 0x96dff0 is followed directly by the
// init flag at 0x96e3f0, so a struct is used to keep that layout.
static struct KeyMapData {
    int table[256];
    unsigned char inited;
} g_keyMap;

// INFERRED: the target takes one int key, builds the lazily initialised
// key-code translation table on first call, and returns table[key].
extern "C" int fn_00469360(int key)
{
    if (!g_keyMap.inited) {
        int* t = g_keyMap.table;
        for (int i = 0; i < 256; ++i)
            t[i] = 0;
        t[1] = 0x1b;
        t[2] = 0x31; t[3] = 0x32; t[4] = 0x33; t[5] = 0x34; t[6] = 0x35;
        t[7] = 0x36; t[8] = 0x37; t[9] = 0x38; t[10] = 0x39; t[11] = 0x30;
        t[12] = 0x2d; t[13] = 0x3d; t[14] = 8; t[15] = 9;
        t[16] = 0x71; t[17] = 0x77; t[18] = 0x65; t[19] = 0x72; t[20] = 0x74;
        t[21] = 0x79; t[22] = 0x75; t[23] = 0x69; t[24] = 0x6f; t[25] = 0x70;
        t[26] = 0x5b; t[27] = 0x5d; t[28] = 0xd; t[29] = 0x132;
        t[30] = 0x61; t[31] = 0x73; t[32] = 0x64; t[33] = 0x66; t[34] = 0x67;
        t[35] = 0x68; t[36] = 0x6a; t[37] = 0x6b; t[38] = 0x6c; t[39] = 0x3b;
        t[40] = 0x27; t[41] = 0x60; t[42] = 0x130;
        t[43] = 0x5c;
        t[86] = 0x5c;
        t[44] = 0x7a; t[45] = 0x78; t[46] = 0x63; t[47] = 0x76; t[48] = 0x62;
        t[49] = 0x6e; t[50] = 0x6d; t[51] = 0x2c; t[52] = 0x2e; t[53] = 0x2f;
        t[54] = 0x12f; t[55] = 0x10c; t[56] = 0x134; t[57] = 0x20; t[58] = 0x12d;
        t[59] = 0x11a; t[60] = 0x11b; t[61] = 0x11c; t[62] = 0x11d; t[63] = 0x11e;
        t[64] = 0x11f; t[65] = 0x120; t[66] = 0x121; t[67] = 0x122; t[68] = 0x123;
        t[69] = 0x12c; t[70] = 0x12e; t[71] = 0x107; t[72] = 0x108; t[73] = 0x109;
        t[74] = 0x10d; t[75] = 0x104; t[76] = 0x105; t[77] = 0x106; t[78] = 0x10e;
        t[79] = 0x101; t[80] = 0x102; t[81] = 0x103; t[82] = 0x100; t[83] = 0x10a;
        t[87] = 0x124; t[88] = 0x125;
        t[100] = 0x126; t[101] = 0x127; t[102] = 0x128;
        t[141] = 0x110;
        t[156] = 0x10f; t[157] = 0x131;
        t[181] = 0x10b;
        t[183] = 0x13d; t[184] = 0x133;
        t[197] = 0x13;
        t[199] = 0x116; t[200] = 0x111; t[201] = 0x118;
        t[203] = 0x114;
        t[205] = 0x113;
        t[207] = 0x117; t[208] = 0x112; t[209] = 0x119; t[210] = 0x115;
        t[211] = 0x7f;
        t[219] = 0x136; t[220] = 0x135; t[221] = 0x13f;
        int result = t[key];
        g_keyMap.inited = 1;
        return result;
    }
    return g_keyMap.table[key];
}
