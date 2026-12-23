// =============================================================================
// DerivedException.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/DerivedException.cpp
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

#include "lua/LuaBridge.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

#include <string>
#include <new>
#include <stdlib.h>
#include <exception>
#include <afxwin.h>

// INFERRED: global std::string at 0x97da68 holding "q0adorn"; storage defined elsewhere
extern std::string g_0097dad4;

// INFERRED: atexit destructor stub for g_0097dad4 at 0x801470
extern "C" void __cdecl fn_00801450(void);

extern "C" void __cdecl fn_007f8fb0(void)
{
	new (&g_0097dad4) std::string("q0adorn");
	atexit(fn_00801450);
}

// INFERRED: derived std::exception subclass with no extra members; its dtor sets the vtable and tail-jumps to ~exception.
struct DerivedException : public std::exception {
	virtual ~DerivedException() {}
};

extern "C" void __fastcall fn_00568410(DerivedException* self, int unusedEdx)
{
	self->DerivedException::~DerivedException();
}

// INFERRED: file-local layout; offsets taken from the disassembly (multiple-inheritance vptrs at 0, 0x20, 0x10c).
struct Local_0043d6c0 {
	char pad[0x130];
	int field130;
	int field134;
	int field138;
};

extern "C" void __fastcall fn_0043c020(Local_0043d6c0* self, int unusedEdx, int a, int b);

extern "C" Local_0043d6c0* __fastcall fn_0043d6c0(Local_0043d6c0* self, int unusedEdx, int a, int b) {
	// edx passed through untouched: the original callee is plain __thiscall, so no edx setup is emitted.
	fn_0043c020(self, unusedEdx, a, b);
	self->field138 = 0;
	self->field134 = 0;
	self->field130 = 0;
	*(int*)self = 0x81497c;
	*(int*)((char*)self + 0x20) = 0x81491c;
	*(int*)((char*)self + 0x10c) = 0x814914;
	return self;
}

// INFERRED: sign(v) is 1 / -1 / 0; the constant at 0x81c3b8 is taken as -1.0f.
// INFERRED: signature (float* out, const float* in, int n) from the cdecl stack args.
static inline float signOf(float v)
{
	return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f);
}

extern "C" float* fn_004672e0(float* out, const float* in, int n)
{
	out[0] = in[0];
	out[1] = in[1];
	out[0] += signOf(in[0]) * (float)n;
	out[1] += signOf(in[1]) * (float)n;
	return out;
}

// INFERRED: object with a vtable; slot 5 (+0x14) is a bool(int key) query (e.g. isKeyDown).
struct KeyQuery {
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual bool isKeyDown(int key);
};

extern "C" bool __fastcall fn_004674a0(KeyQuery* self, int unusedEdx)
{
	return self->isKeyDown(0x77) || self->isKeyDown(0x73) ||
		self->isKeyDown(0x61) || self->isKeyDown(0x64) ||
		self->isKeyDown(0x111) || self->isKeyDown(0x112) ||
		self->isKeyDown(0x114) || self->isKeyDown(0x113);
}

int keep_CComCtlWrapperRecovery_00422000() {
	CComCtlWrapper w;
	CComCtlWrapper::ImageList_EndDrag_Type (CComCtlWrapper::*p0)() = &CComCtlWrapper::GetProcAddress_ImageList_EndDrag;
	CComCtlWrapper::ImageList_DragEnter_Type (CComCtlWrapper::*p1)() = &CComCtlWrapper::GetProcAddress_ImageList_DragEnter;
	CComCtlWrapper::ImageList_DragLeave_Type (CComCtlWrapper::*p2)() = &CComCtlWrapper::GetProcAddress_ImageList_DragLeave;
	CComCtlWrapper::ImageList_DragMove_Type (CComCtlWrapper::*p3)() = &CComCtlWrapper::GetProcAddress_ImageList_DragMove;
	CComCtlWrapper::ImageList_DragShowNolock_Type (CComCtlWrapper::*p4)() = &CComCtlWrapper::GetProcAddress_ImageList_DragShowNolock;
	(w.*p0)();
	(w.*p1)();
	(w.*p2)();
	(w.*p3)();
	(w.*p4)();
	return 0;
}
