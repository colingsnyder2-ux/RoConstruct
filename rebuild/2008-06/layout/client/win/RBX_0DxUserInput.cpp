// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"
#include <windows.h>
#include <new>

// INFERRED: no class header is available, so the object is accessed through raw offsets.

extern "C" int  __fastcall fn_005ceaa0(void* self, int unusedEdx);                 // UserInputBase::UserInputBase
extern "C" int  __fastcall fn_004328c0(void* self, int unusedEdx);                 // ATL::CCriticalSection::CCriticalSection
extern "C" void* __fastcall fn_006a14a8(void* wnd, int unusedEdx);                 // CWnd::GetTopLevelFrame
extern "C" void* __fastcall fn_006a0974(void* wnd, int unusedEdx);                 // CWnd::GetParentFrame
extern "C" void fn_00618a40(void* out, void* p);                                   // shared_from<...>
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
    void* runService = serviceProvider ? ((RBX::ServiceProvider*)serviceProvider)->create<RBX::RunService>() : 0;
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
