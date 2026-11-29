// =============================================================================
// AutoRecover_004ab950.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004ab950.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: The destination receives the adjusted object pointer in ECX.
extern "C" void __fastcall fn_004ab8c0(void* self);

// INFERRED: A cdecl parameter supplies the object pointer; this cannot reproduce
// the original thunk's direct use of the incoming ECX register.
extern "C" void __fastcall fn_004ab950(void* self)
{
    fn_004ab8c0(static_cast<char*>(self) + 4);
}
