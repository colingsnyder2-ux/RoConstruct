// =============================================================================
// AutoRecover_00548f80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00548f80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" int __fastcall fn_0054aca0(void* self, int unusedEdx, double a1);
extern "C" int __fastcall fn_0054ae90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e6030(void* self, int unusedEdx, int tex);

// INFERRED: arg1 is the sret slot (ReferenceCountedPointer<Texture>*), arg2 is a float widened to double for the first callee.
extern "C" void* __fastcall fn_00548f80(void* self, int unusedEdx, void* ret, float f)
{
    int a = fn_0054aca0(self, 0, (double)f);
    int b = fn_0054ae90((char*)self + 0xc, 0, a);
    int q = fn_00540e80((void*)b, 0);
    fn_004e6030(ret, 0, q);
    return ret;
}
