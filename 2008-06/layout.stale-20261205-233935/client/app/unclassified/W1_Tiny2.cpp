// =============================================================================
// W1_Tiny2.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/W1_Tiny2.cpp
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

#include <stdlib.h>
struct D1 { D1() {} virtual ~D1(); void operator delete(void* p) { free(p); } };
D1* make_d1() { return new D1; }
struct D2 { D2() {} virtual ~D2(); void operator delete(void* p) { free(p); } };
D2* make_d2() { return new D2; }
struct Wnd_006fa530 { char pad[0xe4]; void* m_e4; };
Wnd_006fa530* ext_006fa3b0();
void* f_006fa530() { return ext_006fa3b0()->m_e4; }
