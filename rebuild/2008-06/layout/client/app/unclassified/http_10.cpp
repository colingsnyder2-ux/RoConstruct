// =============================================================================
// WF_ATL_CWin32Heap_007a5d12.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/WF_ATL_CWin32Heap_007a5d12.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <atlbase.h>
#include <atlmem.h>

// The real ATL header defines CWin32Heap inline, so this file includes it and
// forces emission of its members, including the vtable and destructor.
void ForceCWin32Heap()
{
    ATL::CWin32Heap heap(0, 0, 0);
    void* p = heap.Allocate(16);
    p = heap.Reallocate(p, 32);
    heap.GetSize(p);
    heap.Free(p);
}
