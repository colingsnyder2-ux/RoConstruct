// =============================================================================
// AutoRecover_00552ff0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552ff0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: layout from offsets only (+0xc input, +0x10 result)
struct Fn552ff0Obj {
    int pad0[3];
    int f0c;
    int f10;
};

extern "C" unsigned char __fastcall fn_00553160(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005531e0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00542500(void* self, int unusedEdx);

extern "C" void __fastcall fn_00552ff0(Fn552ff0Obj* self, int unusedEdx, int a1, int a2)
{
    if (fn_00553160(self, 0, a1)) {
        try {
            self->f10 = fn_005531e0(self, 0, self->f0c, a1, a2);
        } catch (...) {
            fn_00542500(self, 0);
            throw;
        }
    }
}
