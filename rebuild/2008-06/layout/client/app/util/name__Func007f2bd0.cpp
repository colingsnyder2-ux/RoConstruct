// =============================================================================
// name__Func007f2bd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/name__Func007f2bd0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <cstddef>

namespace RBX
{
namespace RenderBase
{
// INFERRED: free function 00553f90 (AggregateChunk) used by 007f2bd0.
int AggregateChunk(const char* name, int size);
}
}

void func_007f2bd0()
{
    *(volatile int*)0x00973ec4 = RBX::RenderBase::AggregateChunk((const char*)0x0080f7cc, 0xbb8);
}
