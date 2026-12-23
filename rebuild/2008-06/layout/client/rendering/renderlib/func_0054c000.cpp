// =============================================================================
// func_0054c000.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/func_0054c000.cpp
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

extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

// INFERRED: __thiscall, ecx = this; passes (this->field10, this) to helper with ecx = arg1, returns arg1.
extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, int arg1)
{
	int field10 = *(int*)((char*)self + 0x10);
	fn_005444a0((void*)arg1, 0, field10, (int)self);
	return arg1;
}

// INFERRED: identity function, returns first stack arg

// INFERRED: returns arg + 4 (pointer to a sub-object at offset 4); target is unnamed so fixed fn_ name is used.

// INFERRED: unnamed class; callee takes 3 stack args per the convention note,
// but the target pushes only one (field at +0x18), so the others are unused here.
struct Fn54cec0Obj {
	char pad[0x18];
	int field18;
};

extern "C" char *fn_00541da0(char* self);

extern "C" int __fastcall fn_0054cec0(Fn54cec0Obj* self, int unusedEdx)
{
	// INFERRED: the callee is a plain cdecl-style call with one pushed arg and
	// caller-cleanup (add esp, 4), so it is declared separately here.
	return ((int (__cdecl*)(int))fn_00541da0)(self->field18);
}
