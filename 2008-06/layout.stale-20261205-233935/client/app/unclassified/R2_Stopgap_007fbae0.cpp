// =============================================================================
// R2_Stopgap_007fbae0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/R2_Stopgap_007fbae0.cpp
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

// INFERRED: layout of the global (0x970c94 member, 0x970c7c vptr) from the disassembly only.
extern char g_00970c7c[];
extern "C" char g_0080b730[];
struct Member_00970c94 { ~Member_00970c94(); char d[8]; };
struct Desc_00970c7c { void* vptr; char pad[0x14]; Member_00970c94 m; };
extern Desc_00970c7c g_00970c7c_obj;
extern "C" void __cdecl fn_007fbae0()
{
    g_00970c7c_obj.m.~Member_00970c94();
    g_00970c7c_obj.vptr = g_0080b730;
}
