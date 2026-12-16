// =============================================================================
// Stopgap2_00412cf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/Stopgap2_00412cf0.cpp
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

// INFERRED: 00412cf0 = factory: p = operator new(0xf0); run the MFC window-class base ctor (006a0e24, an mfc90 import thunk named
#include <new>
extern "C" {
	void __fastcall fn_006a0e24(void* self, int edx);
	extern char g_0080e684[];
	extern char g_0081a39c[];
	void* __cdecl fn_00412cf0() {
		void* p = ::operator new(0xf0);
		if (!p) return 0;
		fn_006a0e24(p, 0);
		*(void**)p = g_0080e684;
		return p;
	}
	void* __cdecl fn_0045fe10() { return g_0081a39c; }
}
#pragma comment(linker, "/alternatename:@fn_006a0e24@8=??0CMDIChildWnd@@QAE@XZ")
#pragma comment(linker, "/alternatename:@fn_00412cf0@4=_fn_00412cf0")
#pragma comment(linker, "/alternatename:@fn_00412cf0@8=_fn_00412cf0")
#pragma comment(linker, "/alternatename:@fn_0045fe10@4=_fn_0045fe10")
#pragma comment(linker, "/alternatename:@fn_0045fe10@8=_fn_0045fe10")
