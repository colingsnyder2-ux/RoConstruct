// =============================================================================
// X3_StaticInitThunks.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/X3_StaticInitThunks.cpp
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

// INFERRED: Outer layout (vptr at +0, Inner member at +0x18) from asm: ctor on 0x96fcb8, store to 0x96fca0 after it.
struct Inner { Inner(); };
extern char vtbl_80b730[];
struct Outer { void *vp; char pad[0x14]; Inner in; __forceinline Outer() { vp = vtbl_80b730; } };
Outer g_a;
Outer g_b;
Outer g_c;
Outer g_d;
