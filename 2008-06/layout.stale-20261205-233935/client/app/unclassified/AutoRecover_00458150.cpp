// =============================================================================
// AutoRecover_00458150.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00458150.cpp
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

// INFERRED: no class headers were available, so the vendor types are declared minimally below.
// INFERRED: fn_00457ff0 is the non-deleting destructor of CXTPHeapObjectT<CXTPReportRows,...>; it takes `this` in ecx.
// INFERRED: g_0097e10c is the allocator's counter and g_0097e114 is its "use heap allocator" flag.
// INFERRED: the target is defined as a C-linkage function because the class cannot be reproduced without its headers.
#include <stddef.h>

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long* p);

struct CXTPReportRowAllocatorData;

template<class T>
struct CXTPHeapAllocatorT
{
    static void Free_mem(void* p);
};

extern volatile long g_0097e10c;
extern int g_0097e114;

struct CXTPHeapObjectRows;

extern "C" void __fastcall fn_00457ff0(CXTPHeapObjectRows* self);

extern "C" void* __fastcall fn_00458150(CXTPHeapObjectRows* self, int unusedEdx, unsigned int flags)
{
    fn_00457ff0(self);
    if (flags & 1)
    {
        // inlined CXTPHeapObjectT::operator delete
        if (g_0097e114)
        {
            CXTPHeapAllocatorT<CXTPReportRowAllocatorData>::Free_mem(self);
            return self;
        }
        InterlockedDecrement(&g_0097e10c);
        ::operator delete((void*)self);
    }
    return self;
}
