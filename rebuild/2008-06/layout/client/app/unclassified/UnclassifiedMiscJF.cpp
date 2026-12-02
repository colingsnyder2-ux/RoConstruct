// =============================================================================
// AutoRecover_005411e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005411e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this looks like a destructor body. It destroys a Wml ConvexHull3<float>::Triangle
// member at offset 0xc, then runs the base/cleanup helper fn_00540370 on the object.
// The original SEH frame (try level 0 then -1) comes from the member's unwind registration.
// This file does not reproduce that frame.

extern "C" void __fastcall fn_00540e20(void* self, int unusedEdx); // ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ
extern "C" int __fastcall fn_00540370(void* self, int unusedEdx);

extern "C" void __fastcall fn_005411e0(void* self, int unusedEdx)
{
    fn_00540e20(static_cast<char*>(self) + 0xc, 0);
    fn_00540370(self, 0);
}
