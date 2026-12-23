// =============================================================================
// MemberAddressGetters.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/MemberAddressGetters.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 004117b0 / 0045aef0 / 005834b0 are anonymous member-address getters (lea eax,[ecx+N]; ret);
extern "C" {
	void* __fastcall fn_004117b0(char* self, int edx) { return self + 0x110; }
	void* __fastcall fn_0045aef0(char* self, int edx) { return self + 0x1a4; }
	void* __fastcall fn_005834b0(char* self, int edx) { return self + 0x1b0; }
	float __fastcall fn_004d6fe0(char* self, int edx) { return *(float*)(self + 0x288); }
	void  __fastcall fn_004d6f80(char* self, int edx, float* out) {
		out[0] = *(float*)(self + 0x270);
		out[1] = *(float*)(self + 0x274);
		out[2] = *(float*)(self + 0x278);
	}
}
