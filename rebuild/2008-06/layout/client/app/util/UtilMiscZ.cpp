// =============================================================================
// Http__007a5d44_ATL_CWin32Heap_Free.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Http__007a5d44_ATL_CWin32Heap_Free.cpp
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
