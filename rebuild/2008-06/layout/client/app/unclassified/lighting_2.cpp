// =============================================================================
// AutoRecover_004adb60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004adb60.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdlib.h>

// INFERRED: Creatable<Instance>::create-style helper returning a shared_ptr by hidden pointer (cdecl).
// 0x5e1a40: RBX::Lighting::Lighting()
extern "C" void* __fastcall fn_005e1a40(void* self, int unusedEdx);
// 0x4ad470: boost::shared_ptr<...>::shared_ptr(p, Creatable<Instance>::Deleter)
extern "C" void* __fastcall fn_004ad470(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_004adb60(void* ret)
{
    int deleter = 0; // INFERRED: one-byte Deleter flag, zero-initialised
    void* mem = malloc(0x2e0);
    void* obj = 0;
    if (mem)
        obj = fn_005e1a40(mem, 0);
    fn_004ad470(ret, 0, obj, deleter);
    return ret;
}
