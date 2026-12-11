// =============================================================================
// AutoRecover_007a5f56.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007a5f56.cpp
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
