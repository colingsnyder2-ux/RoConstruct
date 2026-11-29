// =============================================================================
// AutoRecover_004024a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004024a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

struct LogicErrorDerived;

// std::logic_error::logic_error(const std::string&), __thiscall, 1 stack arg
extern "C" LogicErrorDerived* __fastcall fn_00402420(LogicErrorDerived* self, int unusedEdx, const void* msg);

// INFERRED: vtable of the derived exception class (unknown global, address-named)
extern "C" char g_0080b128[];

extern "C" LogicErrorDerived* __fastcall fn_004024a0(LogicErrorDerived* self, int unusedEdx, const void* msg)
{
    fn_00402420(self, 0, msg);
    *(const void**)self = g_0080b128;
    return self;
}
