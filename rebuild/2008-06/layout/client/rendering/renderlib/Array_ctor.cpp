// =============================================================================
// Array_ctor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Array_ctor.cpp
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

#include <stdlib.h>
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

extern "C" int __fastcall fn_0054d390(void* self, int unusedEdx, int a1, int a2);

// INFERRED: constructor-like wrapper (returns this) that forwards two zero args to fn_0054d390
extern "C" void* __fastcall fn_0054bec0(void* self, int unusedEdx)
{
	fn_0054d390(self, 0, 0, 0);
	return self;
}

// INFERRED: object has an int field at +4; unknown class, so a plain struct stands in.
struct Obj54bf90 {
	int unk0;
	int field4;
};

extern "C" int __fastcall fn_0054d430(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d660(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054bf90(Obj54bf90* self, int unusedEdx)
{
	fn_0054d430(self, 0, self->field4 + 1, 0);
	fn_0054d660(self, 0);
}

// INFERRED: object's first dword is a base pointer to an array of 16-byte elements; returns &base[index].
// The two dead "xor/jne" loops in the original look like a stripped assert/debug macro; not reproduced.
struct Array16 {
	char* base;
};

extern "C" char* __fastcall fn_0054bfc0(Array16* self, int unusedEdx, int index)
{
	return (char*)(index << 4) + (int)self->base;
}

// The CRT import is declared locally because the headers did not provide it.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: the target is a checked-iterator dereference (_SECURE_SCL style),
// i.e. operator* / operator-> on a vector-like iterator.
// The iterator holds a pointer at +4.
struct CheckedIter {
	void* proxy;        // +0
	unsigned char* ptr; // +4
};

// INFERRED: the callee takes no stack args in the actual call (no pushes in the
// disassembly), so it is declared with none. It most likely returns a bool, such
// as a "has container" check.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);

// INFERRED: returns a container-like pointer whose field at +0x10 is the end pointer.
struct ContainerLike {
	int pad[4];
	unsigned char* end; // +0x10
};
extern "C" ContainerLike* __fastcall fn_00402400(void* self, int unusedEdx);

// INFERRED: callee is std::_Iterator_base_aux::_Same_container (thiscall, 1 stack arg, bool return);
// declared with the fn_ convention. The element pointer is passed as "this" and the third
// argument is passed as the single stack argument.
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, int arg);

// INFERRED: a find-if style loop over 4-byte elements; returns the first element for which the
// callee returns true, or `last`.

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: no class header was found. The object has a data pointer at +0xC,
// and 0x546320 (labelled ConvexBody::getPolygonCount) is likely an identical
// size() routine folded together with it.
struct ElemContainer {
	int pad0;
	int pad1;
	int pad2;
	unsigned* first; // +0xC
};

extern "C" unsigned __fastcall fn_00546320(ElemContainer* self, int unusedEdx);

// INFERRED: this looks like a checked vector<T>::operator[] returning &first[index] for a 4-byte element.

// INFERRED: layout from disassembly only; +8 is an embedded allocator-like sub-object, +0xc/+0x10/+0x14 are begin/cur/end of a dword buffer.
// INFERRED: fn_00542a30 is called with no pushed args in the disassembly, so it is declared with none (max-size query).
extern "C" unsigned __fastcall fn_00542a30(void* self, int unusedEdx);
extern "C" int fn_00553270(void);
extern "C" unsigned* __fastcall fn_00542de0(void* self, int unusedEdx, unsigned a1);

struct Buf553 {
	char pad[8];
	char sub[4];      // +8
	unsigned* begin;  // +0xc
	unsigned* cur;    // +0x10
	unsigned* end;    // +0x14
};

extern "C" bool __fastcall fn_005530e0(Buf553* self, int unusedEdx, unsigned count)
{
	self->begin = 0;
	self->cur = 0;
	self->end = 0;
	if (count == 0)
		return false;
	if (fn_00542a30(self, 0) < count) {
		fn_00553270();
	} else {
		self->begin = fn_00542de0(self->sub, 0, count);
		self->cur = self->begin;
		self->end = self->begin + count;
	}
	return true;
}

// INFERRED: unnamed class; self+0xc is forwarded as arg1, self as arg2, result is the stack arg returned.
extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

extern "C" void* __fastcall fn_00553850(void* self, int unusedEdx, void* out)
{
	fn_005444a0(out, 0, *(int*)((char*)self + 0xc), (int)self);
	return out;
}
