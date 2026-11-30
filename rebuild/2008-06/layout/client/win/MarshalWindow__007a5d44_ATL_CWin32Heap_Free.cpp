// =============================================================================
// MarshalWindow__007a5d44_ATL_CWin32Heap_Free.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/MarshalWindow__007a5d44_ATL_CWin32Heap_Free.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: CWin32Heap::Free matches the binary at 007a5d44

// Force reference to CWin32Heap::Free to pull it from the archive
#include <atlbase.h>
#include <atlmem.h>

void reference_CWin32Heap_Free()
{
    ATL::CWin32Heap heap(0, 0, 0);
    void* p = heap.Allocate(16);
    if (p)
    {
        heap.Free(p);  // This should pull Free from atls.lib
    }
}
