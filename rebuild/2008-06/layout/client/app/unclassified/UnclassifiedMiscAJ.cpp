// INFERRED: unnamed getter returning dword member at +0x5c
extern "C" int __fastcall fn_00469080(char* self, int unusedEdx)
{
    return *(int*)(self + 0x5c);
}

#include <windows.h>
#include <new>

// INFERRED: no class header is available, so the object is accessed through raw offsets.

extern "C" int  __fastcall fn_005ceaa0(void* self, int unusedEdx);                 // UserInputBase::UserInputBase
extern "C" int  __fastcall fn_004328c0(void* self, int unusedEdx);                 // ATL::CCriticalSection::CCriticalSection
extern "C" void* __fastcall fn_006a14a8(void* wnd, int unusedEdx);                 // CWnd::GetTopLevelFrame
extern "C" void* __fastcall fn_006a0974(void* wnd, int unusedEdx);                 // CWnd::GetParentFrame
extern "C" void fn_00618a40(void* out, void* p);                                   // shared_from<...>
extern "C" void* __fastcall fn_004530f0(void* sp, int unusedEdx);                  // ServiceProvider::create<RunService>
// 0x69fbd0 is the import thunk for dinput8!DirectInput8Create (jmp [IAT]); original call passes 5 args (hinst, 0x800, IID at 0x81f028, out, 0)
extern "C" __declspec(dllimport) long __stdcall DirectInput8Create(void* hinst, unsigned long version, const void* riid, void** out, void* outer);
// IID_IDirectInput8A = BF798030-483A-4DA2-AA99-5D64ED369700 (the exe's 0x81f028 data)
static const unsigned char kIID_IDirectInput8A[16] = {0x30,0x80,0x79,0xBF,0x3A,0x48,0xA2,0x4D,0xAA,0x99,0x5D,0x64,0xED,0x36,0x97,0x00};
extern "C" void __stdcall fn_00401000(long hr);                                    // ATL::AtlThrowImpl
extern "C" int  __fastcall fn_00467550(void* self, int unusedEdx);
extern "C" int  __fastcall fn_004675e0(void* self, int unusedEdx);
extern "C" void __fastcall fn_004218a0(void* notifier, int unusedEdx, void* listener); // Notifier::addListener

#pragma pack(push, 1)
struct Accel6 { char c[6]; };
#pragma pack(pop)

typedef HACCEL (__thiscall *GetAccelFn)(void* thisFrame);

extern "C" void* __fastcall fn_004690f0(void* selfv, int unusedEdx, void* wnd, void* serviceProvider)
{
    char* self = (char*)selfv;

    fn_005ceaa0(self, 0);
    *(void**)(self + 0x00) = (void*)0x0081c404;
    *(void**)(self + 0x28) = (void*)0x0081c3f8;
    *(void**)(self + 0x2c) = (void*)0x0081c3ec;
    fn_004328c0(self + 0x34, 0);

    *(DWORD*)(self + 0x50) = 0;
    *(DWORD*)(self + 0x54) = 0;
    *(BYTE*)(self + 0x58) = 0;
    *(BYTE*)(self + 0x59) = 0;
    *(DWORD*)(self + 0x5c) = 0;
    *(float*)(self + 0x60) = 0.0f;
    *(float*)(self + 0x64) = 0.0f;
    *(DWORD*)(self + 0x168) = 0;
    *(void**)(self + 0x16c) = wnd;

    char* top = (char*)fn_006a14a8(wnd, 0);
    *(DWORD*)(self + 0x170) = top ? *(DWORD*)(top + 0x20) : 0;
    *(DWORD*)(self + 0x174) = 0;
    *(DWORD*)(self + 0x178) = 0;
    *(DWORD*)(self + 0x17c) = 0;

    fn_00618a40(self + 0x180, serviceProvider);
    void* runService = serviceProvider ? fn_004530f0(serviceProvider, 0) : 0;
    fn_00618a40(self + 0x188, runService);

    *(BYTE*)(self + 0x190) = 0;
    *(BYTE*)(self + 0x191) = 0;
    *(BYTE*)(self + 0x192) = 0;
    *(BYTE*)(self + 0x193) = 0;

    void* frame = fn_006a0974(*(void**)(self + 0x16c), 0);
    *(void**)(self + 0x4c) = frame;
    while (frame)
    {
        GetAccelFn getAccel = (GetAccelFn)(*(void***)frame)[0x188 / 4];
        int count = CopyAcceleratorTableA(getAccel(frame), 0, 0);
        *(int*)(self + 0x54) = count;
        if (count != 0)
        {
            Accel6* buf = new Accel6[(unsigned)count];
            void* f = *(void**)(self + 0x4c);
            *(Accel6**)(self + 0x50) = buf;
            GetAccelFn g = (GetAccelFn)(*(void***)f)[0x188 / 4];
            CopyAcceleratorTableA(g(f), (LPACCEL)buf, *(int*)(self + 0x54));
            break;
        }
        frame = fn_006a0974(*(void**)(self + 0x4c), 0);
        *(void**)(self + 0x4c) = frame;
    }

    memset(self + 0x68, 0, 0x100);

    int hr = DirectInput8Create(GetModuleHandleA(0), 0x800, kIID_IDirectInput8A, (void**)(self + 0x174), 0);
    if (hr < 0)
        fn_00401000(hr);

    fn_00467550(self, 0);
    fn_004675e0(self, 0);

    char* rs = *(char**)(self + 0x188);
    if (rs)
        fn_004218a0(rs + 0x130, 0, self + 0x2c);
    rs = *(char**)(self + 0x188);
    if (rs)
        fn_004218a0(rs + 0x170, 0, self + 0x28);

    return self;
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
