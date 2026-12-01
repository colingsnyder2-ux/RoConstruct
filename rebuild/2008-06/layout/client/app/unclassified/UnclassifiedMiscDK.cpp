#include <new>

// INFERRED: func_006a0920 is called with one argument (push 4 / add esp,4) and behaves like operator new.
extern "C" void* fn_006a0920(unsigned int size);

namespace boost { namespace signals { namespace detail {

struct slot_base {
    struct data_t {
        // INFERRED: heap block of 4 bytes holding a back-pointer to the owning data_t.
        struct Holder {
            void* owner;
            Holder(void* o) : owner(o) {}
            static void* operator new(unsigned int sz) {
                return fn_006a0920(sz);
            }
            static void operator delete(void* p) {
                ::operator delete(p);
            }
        };

        // INFERRED: stand-in for std::vector<const trackable*> bound_objects (0xc..0x14).
        struct Vec {
            void* first;
            void* last;
            void* end;
            Vec() : first(0), last(0), end(0) {}
        };

        Holder* holder;      // 0x00
        int     pad4;        // 0x04
        int     pad8;        // 0x08
        Vec     bound;       // 0x0c
        int     pad18;       // 0x18
        int     f1c;         // 0x1c
        int     f20;         // 0x20
        bool    f24;         // 0x24

        data_t();
    };
};

// INFERRED: the new-expression is evaluated first (member 0), then the remaining members are cleared.
slot_base::data_t::data_t()
    : holder(new Holder(this)), bound(), f1c(0), f20(0), f24(false)
{
}

}}} // namespace boost::signals::detail

// INFERRED: boost::shared_ptr<T> ctor(T* p): sp_counted_base_impl<T*, checked_deleter<T>> with use=1, weak=1, ptr at +0xc.
extern "C" void* fn_006a0920(unsigned size); // operator new, cdecl (only 1 arg is actually used)

struct CountedBase {
    int use;
    int weak;
    void* ptr;
    virtual ~CountedBase() {}
    virtual void dispose() {}
    virtual void destroy() {}
};

struct SharedPtrHolder {
    CountedBase* pn;
};

extern "C" SharedPtrHolder* __fastcall fn_0041ae30(SharedPtrHolder* self, int unusedEdx, void* p)
{
    self->pn = 0;
    CountedBase* c = (CountedBase*)fn_006a0920(0x10);
    if (c) {
        c->use = 1;
        c->weak = 1;
        c->ptr = p;
    }
    self->pn = c;
    return self;
}

// INFERRED: args are 4 float-vector pointers (cdecl, 4 stack args); only the y/[+4] slot is used.
// INFERRED: real callee takes 6 stack dwords (a,b,c,d,6,0.0f); the 9-arg convention hint is wrong.
extern "C" void fn_0046a010(float* a, float* b, float* c, float* d, int n, float z);
// INFERRED: constants at 0x819bac and 0x81c434 are read-only floats.
extern "C" const float g_00819bac;
extern "C" const float g_0081c434;

extern "C" void fn_0046a130(float* a, float* b, float* c, float* d)
{
    float t = a[1] + c[1];
    fn_0046a010(a, b, c, d, 6, 0.0f);
    b[1] = 0.0f;
    c[1] = t;
    float v = -(d[1] * g_00819bac - g_0081c434);
    if (v > c[1])
        c[1] = v;
}

#include <windows.h>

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

// INFERRED: table of 0x143 ints at 0x96e908 followed by init flag at 0x96ee14; lazy-init key map.
static int g_table[0x143];
static bool g_inited;

extern "C" int fn_00469c60(int idx)
{
    if (!g_inited) {
        for (int i = 0; i < 0x143; i++) g_table[i] = 0;
        g_table[13] = 0xd;
        g_table[271] = 0xd;
        g_table[316] = 0x2a;
        g_table[317] = 0x2c;
        g_table[27] = 0x1b;
        g_table[8] = 8;
        g_table[9] = 9;
        g_table[306] = 0xa2;
        g_table[304] = 0xa0;
        g_table[92] = 0xe2;
        g_table[303] = 0xa1;
        g_table[268] = 0x6a;
        g_table[308] = 0xa4;
        g_table[32] = 0x20;
        g_table[301] = 0x14;
        g_table[282] = 0x70;
        g_table[283] = 0x71;
        g_table[284] = 0x72;
        g_table[285] = 0x73;
        g_table[286] = 0x74;
        g_table[287] = 0x75;
        g_table[288] = 0x76;
        g_table[289] = 0x77;
        g_table[290] = 0x78;
        g_table[291] = 0x79;
        g_table[300] = 0x90;
        g_table[302] = 0x91;
        g_table[263] = 0x67;
        g_table[264] = 0x68;
        g_table[265] = 0x69;
        g_table[269] = 0x6d;
        g_table[260] = 0x64;
        g_table[261] = 0x65;
        g_table[262] = 0x66;
        g_table[270] = 0x6b;
        g_table[257] = 0x61;
        g_table[258] = 0x62;
        g_table[259] = 0x63;
        g_table[256] = 0x60;
        g_table[266] = 0x6e;
        g_table[292] = 0x7a;
        g_table[293] = 0x7b;
        g_table[294] = 0x7c;
        g_table[295] = 0x7d;
        g_table[296] = 0x7e;
        g_table[305] = 0xa3;
        g_table[267] = 0x6f;
        g_table[307] = 0xa5;
        g_table[278] = 0x24;
        g_table[273] = 0x26;
        g_table[280] = 0x21;
        g_table[276] = 0x25;
        g_table[275] = 0x27;
        g_table[279] = 0x23;
        g_table[274] = 0x28;
        g_table[281] = 0x22;
        g_table[277] = 0x2d;
        g_table[127] = 0x2e;
        g_table[310] = 0x5b;
        g_table[309] = 0x5c;
        g_table[319] = 0x5d;
        int r = g_table[idx];
        g_inited = true;
        return r;
    }
    return g_table[idx];
}

// INFERRED: BoundProp<TextureId,1> object at 0x97bf20 (vptr at +0, owned pointer at +0x18);
// the dtor deletes the pointer and resets the vptr to the base vtable at 0x80b730.
// INFERRED: globals are modelled as raw extern slots because no native header declares the object.

extern void* g_0097bf20;
extern void* g_0097bf38;
extern char g_0080b730[];

extern "C" void fn_00800310(void)
{
    if (g_0097bf38)
        ::operator delete(g_0097bf38);
    g_0097bf20 = g_0080b730;
}

// 0062c0c0 ?remove@?$list@PAVFlagStand@RBX@@V?$allocator@PAVFlagStand@RBX@@@std@@@std@@QAEXABQAVFlagStand@RBX@@@Z:
// explicit member instantiation of std::list<FlagStand*>::remove (150 B). Identity: registry decorated name
// (identity-closure, unique body); the body sits in the FlagStandService object range (0062c0c0..0062c2e0, next to
// FindClosestEmptyStandForFlag 0062c2e0) and erases through the pointer-list erase 005888f0. The list is
// FlagStandService::flagStands (v8datamodel/FlagStandService.h); UnregisterFlagStand calls remove.
#include <list>

namespace RBX { class FlagStand; }

template void std::list<RBX::FlagStand *, std::allocator<RBX::FlagStand *> >::remove(RBX::FlagStand * const &); // 0062c0c0
