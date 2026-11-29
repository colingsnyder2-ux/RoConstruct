// =============================================================================
// AutoRecover_005a2c80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a2c80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no Workspace header was available, so the real class-member name
// INFERRED: because the thunk's own code is a bare `jmp` with no `ret`, its ABI

extern "C" void* fn_005a3050(void* self, unsigned int flags);

extern "C" void* fn_005a2c80(void* self, unsigned int flags)
{
    return fn_005a3050((char*)self - 16, flags);
}
