// =============================================================================
// AutoRecover_005450f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005450f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: both callees pop one stack arg at the call site (add esp,4), so they are declared with one cdecl arg.
extern "C" int* fn_0054c630(int a1);
extern "C" char* fn_00542e00(int a1);

// INFERRED: node is a pointer-sized handle. fn_0054c630 returns a pointer to its next link.
extern "C" int fn_005450f0(int node)
{
    while (*fn_00542e00(*fn_0054c630(node)) == 0)
        node = *fn_0054c630(node);
    return node;
}
