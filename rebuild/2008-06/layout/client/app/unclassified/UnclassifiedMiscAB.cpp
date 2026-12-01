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

// 2008-06 007a60ea (43 B, ret 4): bounds-checked element address of a 16-bit-element array (data +0, count +4); an
// out-of-range index raises STATUS_ARRAY_BOUNDS_EXCEEDED (0xC000008C) non-continuable. Function-map attributes it to
// util/http.cpp, but it is a statically linked ATL/XTP array helper (CXTIconHandle range). Names INFERRED from the body.
struct Fn007a60eaArray16 {
    short* data;
    int count;
    short* elementAt(int index);
};
short* Fn007a60eaArray16::elementAt(int index)
{
    if (index >= 0 && index < count)
        return &data[index];
    RaiseException(0xC000008C, EXCEPTION_NONCONTINUABLE, 0, 0);
    __assume(0);   // INFERRED: target ends right after the RaiseException call (no epilogue)
}
