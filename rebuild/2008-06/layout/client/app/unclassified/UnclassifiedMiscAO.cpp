// INFERRED: this looks like boost::iostreams stream_buffer<basic_null_device<char,output>>
// close-style code. The function calls vtable slot 15 (+0x3c) with 1, then with 2,
// each inside try/catch(...) { }. It then clears a flag byte at +0x44 and zeroes the
// dword at +0x58. The class layout below is a guess.
struct NullStreamBuf
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void close_impl(int which); // vtable + 0x3c

    char pad[0x44 - sizeof(void*)];
    volatile char flag;     // +0x44
    char pad2[0x58 - 0x45];
    int field58;            // +0x58
};

extern "C" void __fastcall fn_005f3d80(NullStreamBuf* self, int unusedEdx)
{
    // INFERRED: two independent try/catch(...) blocks, then state reset
    try
    {
        self->close_impl(1);
    }
    catch (...)
    {
    }
    try
    {
        self->close_impl(2);
    }
    catch (...)
    {
    }
    if (self->flag)
        self->flag = 0;
    self->field58 = 0;
}

// INFERRED: the target appears to be a boost::iostreams streambuf close routine.
// It calls virtual slot 15 (vtable +0x3c) with 1 and then with 2. Each call is in
// its own try/catch(...) that swallows exceptions. It then resets an optional-like
// member (storage at +0x40, "initialized" flag at +0x48 within it) and clears the
// int at +0x9c.

// INFERRED: destructor of the value held in the optional at +0x40. Its real address
// is unknown because the call target was masked. It is declared with only the
// object pointer so that edx is not loaded at the call site, as in the original.
extern "C" void __fastcall fn_005f7000(void* inner);

struct OptionalLike {
    char storage[0x48];   // 0x40..0x88
    bool initialized;     // 0x88

    void reset()
    {
        if (initialized) {
            fn_005f7000(this);
            initialized = false;
        }
    }
};

struct Obj15 {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15(int which) = 0;

    char pad1[0x3c];      // 0x04..0x40
    OptionalLike opt;     // 0x40..0x89
    char pad2[0x13];      // 0x89..0x9c
    int  state;           // 0x9c
};

extern "C" void __fastcall fn_005f7340(Obj15* self, int unusedEdx)
{
    try {
        self->slot15(1);
    } catch (...) {
    }
    try {
        self->slot15(2);
    } catch (...) {
    }
    self->opt.reset();
    self->state = 0;
}

// INFERRED: Likely boost::iostreams indirect_streambuf::close() (from filtering_stream).
// The visible code calls virtual slot 0x3c with argument 1 inside a try block.
// Everything after that jump is not in the excerpt. It is reconstructed as close(out)
// in a second try block, then a reset of an optional member and of a flags word.
// The class layout is a guess.

struct OptStorage005f7510 {
    char data[0x58];
    bool initialized; // object +0x98
};

struct FnObj005f7510 {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void closeSide(int which); // vtable offset 0x3c
    char pad[0x40 - 4];
    OptStorage005f7510 opt;            // +0x40
    char pad2[0xb0 - 0x40 - sizeof(OptStorage005f7510)];
    int flags;                         // +0xb0
};

extern "C" void __fastcall fn_005f7510(FnObj005f7510* self, int unusedEdx)
{
    try {
        self->closeSide(1);
    } catch (...) {
    }
    // INFERRED: the remainder of the function is not visible in the disassembly excerpt.
    try {
        self->closeSide(2);
    } catch (...) {
    }
    // INFERRED: reset of the optional member (storage assumed trivially destructible).
    if (self->opt.initialized) {
        self->opt.initialized = false;
    }
    self->flags = 0;
}

#include <string>
#include <algorithm>

// INFERRED: original is std::transform(begin, end, begin, op) with a cdecl wrapper.
extern "C" void fn_0064fd00(std::string* s, int (*op)(int))
{
    std::transform(s->begin(), s->end(), s->begin(), op);
}

// INFERRED: layout taken from the disassembly: vtable at +0, heap handle at +4, owns-heap flag at +8.
struct HeapHolder {
    void* m_vtable;
    void* m_heap;
    char  m_ownsHeap;
};

// INFERRED: unknown global at 0x00871f58 (a vtable) stored into the object's first dword.
extern "C" char g_00871f58[];

extern "C" __declspec(dllimport) int __stdcall HeapDestroy(void* hHeap);

extern "C" void __fastcall fn_007a5d12(HeapHolder* self, int unusedEdx)
{
    self->m_vtable = g_00871f58;
    if (self->m_ownsHeap != 0) {
        void* h = self->m_heap;
        if (h != 0) {
            HeapDestroy(h);
        }
    }
}

#include <windows.h>
#include <intrin.h>

// INFERRED: ATL thunk pool init (atlthunk.obj, _InitThunkPool).
extern "C" void* g_0097f308;
extern "C" FARPROC g_0097f30c;
extern "C" FARPROC g_0097f310;

extern "C" BOOL fn_007a5f56(void)
{
    if (IsProcessorFeaturePresent(12) == FALSE)
    {
        g_0097f308 = (void*)1;
        return TRUE;
    }

    HMODULE hKernel = LoadLibraryA("kernel32.dll");
    if (hKernel != NULL)
    {
        g_0097f30c = GetProcAddress(hKernel, "InterlockedPushEntrySList");
        g_0097f310 = GetProcAddress(hKernel, "InterlockedPopEntrySList");
    }

    if (g_0097f30c == NULL || g_0097f310 == NULL)
        return FALSE;

    // INFERRED: &NtCurrentTeb()->ProcessEnvironmentBlock->AtlThunkSListPtr32
    void* volatile* pHeader = (void* volatile*)(*(char**)((char*)__readfsdword(0x18) + 0x30) + 0x34);
    void* pool = *pHeader;
    if (pool == NULL)
    {
        LONG* block = (LONG*)HeapAlloc(GetProcessHeap(), 0, 8);
        if (block == NULL)
            return FALSE;
        block[0] = 0;
        block[1] = 0;
        if (InterlockedCompareExchange((volatile LONG*)pHeader, (LONG)block, 0) != 0)
            HeapFree(GetProcessHeap(), 0, block);
        pool = *pHeader;
    }
    g_0097f308 = pool;
    return TRUE;
}

// INFERRED: the two 12-byte by-value arguments are virtual-inheritance style
// member-function-pointer triples {code address, adjustment, index}.
struct RbxMemberPtr
{
    void* fn;
    int adj;
    int idx;
};

// INFERRED: getter / setter thunks referenced by address only.
extern "C" void fn_005dc480();
extern "C" void fn_005d8c10();

// INFERRED: the callee takes (name, category, setter, getter, flag) after 'this'.
extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      RbxMemberPtr setter, RbxMemberPtr getter,
                                      int flag);

namespace RBX {

// INFERRED: the property descriptor type is unknown; this stand-in has a non-trivial
// destructor so the compiler emits the atexit registration.
struct PropLeftLegType
{
    char storage[0x40]; // INFERRED: size unknown
    PropLeftLegType()
    {
        RbxMemberPtr getter = { (void*)&fn_005dc480, -332, 0 };
        RbxMemberPtr setter = { (void*)&fn_005d8c10, -332, 0 };
        fn_005da4e0(this, 0, "LeftLeg", "Data", setter, getter, 1);
    }
    ~PropLeftLegType(); // INFERRED: defined elsewhere (0x7ff2e0 stub calls it)
};

PropLeftLegType propLeftLeg;

}
