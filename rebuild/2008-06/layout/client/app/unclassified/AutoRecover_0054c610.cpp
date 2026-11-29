// =============================================================================
// AutoRecover_0054c610.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054c610.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the disassembly pushes only one argument to fn_00543640, so it is declared
// with one parameter here instead of the two in the supplied declaration.
extern "C" int fn_00543640(int a1);
extern "C" int fn_0054c630(int a1);

extern "C" int fn_0054c610(int a1)
{
    return fn_0054c630(fn_00543640(a1));
}
