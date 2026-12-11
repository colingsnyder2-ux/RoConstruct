// =============================================================================
// AutoRecover_004690f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004690f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
extern "C" __declspec(dllimport) long __stdcall DirectInput8Create(
    void* hinst,
    unsigned long version,
    const void* riid,
    void** out,
    void* outer);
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
