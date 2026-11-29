// =============================================================================
// AutoRecover_00427620.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00427620.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>

// INFERRED: object layout is a 4-byte leading field (likely a vtable pointer or id) followed by a std::string at offset 4.
struct Local_00427620 {
    int header;
    std::string str;
};

// INFERRED: the original reads its object pointer from ecx and ends in a plain ret.
// The ABI checker classifies it as __cdecl, so it is declared __cdecl here.
// Source cannot express an ecx-only argument in a cdecl function, so the pointer is a normal parameter.
extern "C" void __fastcall fn_00427620(Local_00427620* self, int)
{
    self->str.~basic_string();
}
