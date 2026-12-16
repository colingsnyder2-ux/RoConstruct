// =============================================================================
// Stopgap3_006a0920.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap3_006a0920.cpp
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

#include <new>

extern "C" void* __cdecl fn_006a0920_c(unsigned size) { return ::operator new(size); }
// callers declare it __fastcall(self, edx, size): only the stack arg is the size
extern "C" void* __fastcall fn_006a0920_fc(void*, int, unsigned size) { return ::operator new(size); }

// INFERRED: identity rotation + zero translation, matching the default-constructed static at 0x9771e0.
extern "C" void* __cdecl fn_005bb320_c() {
	static float frame[12] = { 1,0,0, 0,1,0, 0,0,1, 0,0,0 };
	return frame;
}

// _fn_006a0920 is bound to the real ??2@YAPAXI@Z (mfc90 operator new) by canonical.rsp; the alias to this stopgap conflicted.
#pragma comment(linker, "/alternatename:@fn_006a0920@12=@fn_006a0920_fc@12")
#pragma comment(linker, "/alternatename:?G1_func_005bb320@@YAXXZ=_fn_005bb320_c")
