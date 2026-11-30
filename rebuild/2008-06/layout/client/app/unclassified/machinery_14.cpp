// =============================================================================
// AutoRecover_00541c70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00541c70.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

struct TreeSelf;
struct TreeOut;

// INFERRED: types opaque; names from callee conventions in the disassembly.
extern "C" void* __fastcall fn_00543580(TreeSelf* self, int unusedEdx, TreeSelf* arg1, int arg2);
extern "C" void __fastcall fn_0054e320(TreeOut* self, int unusedEdx, void* arg1);

extern "C" TreeOut* __fastcall fn_00541c70(TreeSelf* self, int unusedEdx, TreeOut* out, int key)
{
    fn_0054e320(out, 0, fn_00543580(self, 0, self, key));
    return out;
}
