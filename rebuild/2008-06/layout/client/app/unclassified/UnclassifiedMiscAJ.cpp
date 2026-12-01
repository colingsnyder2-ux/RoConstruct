// INFERRED: table at 0x96e3f8 (0x143 dwords) and init flag at 0x96e904 are file-local statics.
static int g_table[0x143];
static bool g_init;

extern "C" int fn_004697e0(int index)
{
    if (g_init)
        return g_table[index];

    for (int i = 0; i < 0x143; i++)
        g_table[i] = 0;
    g_table[27] = 1;
    g_table[49] = 2;
    g_table[50] = 3;
    g_table[51] = 4;
    g_table[52] = 5;
    g_table[53] = 6;
    g_table[54] = 7;
    g_table[55] = 8;
    g_table[56] = 9;
    g_table[57] = 10;
    g_table[48] = 11;
    g_table[45] = 12;
    g_table[61] = 13;
    g_table[8] = 14;
    g_table[9] = 15;
    g_table[113] = 16;
    g_table[119] = 17;
    g_table[101] = 18;
    g_table[114] = 19;
    g_table[116] = 20;
    g_table[121] = 21;
    g_table[117] = 22;
    g_table[105] = 23;
    g_table[111] = 24;
    g_table[112] = 25;
    g_table[91] = 26;
    g_table[93] = 27;
    g_table[13] = 28;
    g_table[306] = 29;
    g_table[97] = 30;
    g_table[115] = 31;
    g_table[100] = 32;
    g_table[102] = 33;
    g_table[103] = 34;
    g_table[104] = 35;
    g_table[106] = 36;
    g_table[107] = 37;
    g_table[108] = 38;
    g_table[59] = 39;
    g_table[39] = 40;
    g_table[96] = 41;
    g_table[304] = 42;
    g_table[92] = 0x56;
    g_table[122] = 44;
    g_table[120] = 45;
    g_table[99] = 46;
    g_table[118] = 47;
    g_table[98] = 48;
    g_table[110] = 49;
    g_table[109] = 50;
    g_table[44] = 51;
    g_table[46] = 52;
    g_table[47] = 53;
    g_table[303] = 54;
    g_table[268] = 55;
    g_table[308] = 56;
    g_table[32] = 57;
    g_table[301] = 58;
    g_table[282] = 59;
    g_table[283] = 60;
    g_table[284] = 61;
    g_table[285] = 62;
    g_table[286] = 63;
    g_table[287] = 64;
    g_table[288] = 65;
    g_table[289] = 66;
    g_table[290] = 67;
    g_table[291] = 68;
    g_table[300] = 69;
    g_table[302] = 70;
    g_table[263] = 71;
    g_table[264] = 72;
    g_table[265] = 73;
    g_table[269] = 74;
    g_table[260] = 75;
    g_init = true;
    g_table[261] = 76;
    g_table[262] = 77;
    g_table[270] = 78;
    g_table[257] = 79;
    g_table[258] = 80;
    g_table[259] = 81;
    g_table[256] = 82;
    g_table[266] = 83;
    g_table[292] = 0x57;
    g_table[293] = 0x58;
    g_table[294] = 0x64;
    g_table[295] = 0x65;
    g_table[296] = 0x66;
    g_table[272] = 0x8d;
    g_table[271] = 0x9c;
    g_table[305] = 0x9d;
    g_table[267] = 0xb5;
    g_table[317] = 0xb7;
    g_table[307] = 0xb8;
    g_table[19] = 0xc5;
    g_table[278] = 0xc7;
    g_table[273] = 0xc8;
    g_table[280] = 0xc9;
    g_table[276] = 0xcb;
    g_table[275] = 0xcd;
    g_table[279] = 0xcf;
    g_table[274] = 0xd0;
    g_table[281] = 0xd1;
    g_table[277] = 0xd2;
    g_table[127] = 0xd3;
    g_table[310] = 0xdb;
    g_table[309] = 0xdc;
    g_table[319] = 0xdd;
    return g_table[index];
}

// INFERRED: arg type unknown; raw byte offsets used, flag bits all test 0x80.
extern "C" unsigned int fn_00469f50(const unsigned char* p)
{
    unsigned int r = 0;
    if (p[0x2a] & 0x80) r = 1;
    if (p[0x36] & 0x80) r |= 2;
    if (p[0x1d] & 0x80) r |= 0x40;
    if (p[0x9d] & 0x80) r |= 0x80;
    unsigned char m = p[0x38] & 0x80;
    if (m) r |= 0x100;
    if (m) r |= 0x200;
    return r;
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00937010[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_00491690(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00937010)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: type_info object at 0x946340 for the Tuple type.
extern "C" const char g_00946340[];

// INFERRED: file-local stand-in for RBX::Reflection::Type; ctor (0x56bd90) and dtor
// (reached through the atexit stub at 0x7fd2e0) are external.
struct Local_0056d020
{
    unsigned char data[16];
    Local_0056d020(const char* name, const void* typeInfo);
    ~Local_0056d020();
};

extern "C" const Local_0056d020* fn_0056d020()
{
    static Local_0056d020 instance("Tuple", g_00946340);
    return &instance;
}

// INFERRED: no Sky.h / BoundProp header shown, so layout is local: vptr, 0x18 bytes of base fields, owned pointer at +0x1c.
// INFERRED: the dtor deletes the owned pointer, then resets the vptr to the base vtable (inlined base dtor).
struct PropDescriptorBase {
    int pad[6];
    virtual ~PropDescriptorBase() {}
};

struct BoundPropTextureId : PropDescriptorBase {
    void* owned;
    virtual ~BoundPropTextureId() {
        if (owned)
            operator delete(owned);
    }
};

static BoundPropTextureId prop_SkyRt;

extern "C" void fn_00800210()
{
    prop_SkyRt.~BoundPropTextureId();
}

extern "C" char g_0080b730[];   // INFERRED: unnamed global at 0x0080b730 in the original
// INFERRED: static BoundProp<TextureId,1> destructor frees a heap pointer member
// (global at 0x97be78), then resets a vtable pointer (global at 0x97be5c = ((int)&g_0080b730)).
// Modeled as raw globals since the BoundProp layout is not available here.
extern "C" void fn_006a067a(void* p);

struct BoundPropTexLayout {
    void* vtbl;                 // at 0x97be5c
    char pad[0x18 - 4];
    void* heapPtr;              // at 0x97be78
};

extern BoundPropTexLayout g_prop_SkyRt;

static void __cdecl dtor_prop_SkyRt()
{
    if (g_prop_SkyRt.heapPtr)
        fn_006a067a(g_prop_SkyRt.heapPtr);
    g_prop_SkyRt.vtbl = (void*)((int)&g_0080b730);
}

#include <windows.h>

// INFERRED: RBX::VistaAPIs::~VistaAPIs (util/FileSystem.cpp); HMODULE handle at offset +4.
extern "C" void __fastcall fn_005a7770(void* self, int unusedEdx)
{
    HMODULE hModule = *reinterpret_cast<HMODULE*>(static_cast<char*>(self) + 4);
    if (hModule)
        FreeLibrary(hModule);
}

extern "C" void* fn_006a0920(unsigned int size);

struct Local_006188e0_Base {};
struct Local_006188e0_Obj : virtual public Local_006188e0_Base {};

typedef int (Local_006188e0_Obj::*Local_006188e0_GetFn)() const;
typedef void (Local_006188e0_Obj::*Local_006188e0_SetFn)(int);

struct Local_006188e0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_006188e0_GetSetImpl : public Local_006188e0_GetSet {
    Local_006188e0_GetFn get;
    Local_006188e0_SetFn set;

    Local_006188e0_GetSetImpl(Local_006188e0_GetFn g, Local_006188e0_SetFn s)
        : Local_006188e0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_006188e0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_006188e0_Obj*)o)->*set)(v); }
};

struct Local_006188e0_AutoPtr {
    Local_006188e0_GetSet* _Myptr;
    Local_006188e0_AutoPtr* set(Local_006188e0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_006188e0_AutoPtr* fn_006188e0(Local_006188e0_AutoPtr* __restrict out, Local_006188e0_GetFn get, Local_006188e0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_006188e0_GetSetImpl(get, set));
}
