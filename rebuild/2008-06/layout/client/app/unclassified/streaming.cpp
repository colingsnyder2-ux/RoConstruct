// =============================================================================
// AutoRecover_00449440.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00449440.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: global at 0x96d358 caches a value read from this+0x130 on first call
extern "C" void* g_fn_00449440_cache;
void* g_fn_00449440_cache;

struct Fn00449440Self {
    char pad[0x130];
    void* cached;
};

extern "C" void __fastcall fn_00449440(Fn00449440Self* self, int unusedEdx)
{
    if (!g_fn_00449440_cache)
        g_fn_00449440_cache = self->cached;
}
