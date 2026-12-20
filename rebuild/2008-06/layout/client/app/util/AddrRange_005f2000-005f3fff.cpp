// =============================================================================
// AddrRange_005f2000-005f3fff.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/AddrRange_005f2000-005f3fff.cpp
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

// INFERRED: the owning class is unknown. The visible code calls virtual slot
// 0x3c (index 15) with argument 1 inside a try block (EH state 0). The
// remainder is reconstructed as a boost::iostreams-style close sequence:
// close(in), close(out), each guarded by try/catch(...), then a flag byte at
// +0x41 is cleared and the dword at +0x54 is zeroed.
struct SelfLayout {
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void slot9() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15(int which) = 0;   // vtable +0x3c

	char pad04[0x41 - 0x04];              // 0x04..0x40
	char flag41;                          // INFERRED: 0x41
	char pad42[0x54 - 0x42];              // 0x42..0x53
	int volatile field54;                 // INFERRED: volatile only keeps the store after the flag test (codegen analog, not proven original)                          // INFERRED: 0x54
};

extern "C" void __fastcall fn_005f24c0(SelfLayout* self, int unusedEdx)
{
	try {
		self->slot15(1);
	} catch (...) {
	}
	// INFERRED: second close call with "out" mode
	try {
		self->slot15(2);
	} catch (...) {
	}
	// INFERRED: post-close state reset
	if (self->flag41)
		self->flag41 = 0;
	self->field54 = 0;
}
