// =============================================================================
// AutoRecover_00678510.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00678510.cpp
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
#include <objbase.h>

// INFERRED: globals at 0x97db4c (result) / 0x97db50 (initialized flag); GUIDs at 0x81e448 / 0x81e458.
extern void* g_cachedResult;
extern bool g_cachedInit;
extern const CLSID g_clsid;
extern const IID g_iid;

// INFERRED: COM interface, only vtable slots 0x48, 0x5c and Release(2) are used.
struct IUnknownLike {
    void** vtbl;
};

extern "C" void* fn_00678510()
{
    if (!g_cachedInit) {
        IUnknownLike* obj = 0;
        void* out = 0;
        CoInitialize(0);
        if (CoCreateInstance(g_clsid, 0, CLSCTX_INPROC_SERVER, g_iid, (void**)&obj) >= 0) {
            ((HRESULT (__stdcall*)(IUnknownLike*, int))obj->vtbl[0x48 / 4])(obj, 0);
            DWORD flags = 0x10004000;
            if (((HRESULT (__stdcall*)(IUnknownLike*, DWORD*, void**, void**))obj->vtbl[0x5c / 4])(obj, &flags, &g_cachedResult, &out) < 0) {
                g_cachedResult = 0;
                out = 0;
            }
            ((ULONG (__stdcall*)(IUnknownLike*))obj->vtbl[8 / 4])(obj);
        }
        CoUninitialize();
        g_cachedInit = true;
    }
    return g_cachedResult;
}
