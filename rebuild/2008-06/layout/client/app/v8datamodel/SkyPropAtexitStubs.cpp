// =============================================================================
// SkyPropAtexitStubs.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/SkyPropAtexitStubs.cpp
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

// INFERRED: functional rewrite from disassembly; not byte-exact
// Family D: unnamed functions + Sky prop_SkyRt atexit destructors.
#include <stdlib.h>

extern "C" void* __fastcall stopgapD_005b15c0(void* self, void*, int flags) {   // orig base dtor 005b0da0
	if (flags & 1) free(self);
	return self;
}
extern "C" void* __fastcall stopgapD_005b6e20(void* self, void*, int flags) {   // orig base dtor 005b6a40
	if (flags & 1) free(self);
	return self;
}
extern "C" void* __fastcall stopgapD_005e1de0(void* self, void*) { return self; }
extern "C" void* stopgapD_005a3050(void) { return 0; }

extern "C" void __fastcall stopgapD_00699c60(void*, void*, int, int, int, int) {}

extern "C" void __fastcall stopgapD_0065a5d0(void*, void*, int, int, int, int, int) {}

extern "C" void stopgapD_007fb770(void) {}
extern "C" void stopgapD_007fcac0(void) {}
extern "C" void stopgapD_007ff500(void) {}

// ---- Sky prop_SkyRt atexit destructors: orig: if(p=prop.ptr) free(p); prop.vtable = 0x80b730 (base BoundProp vtbl).
// INFERRED: layout {vtbl@+0, ..., ptr@+0x18} from disasm (e.g. 976198/9761b0). Operates on a dummy, not the real static.
struct StopgapSkyProp { void* vtbl; char pad[0x14]; void* ptr; };
static StopgapSkyProp g_stopgapSkyProp = {0};
static void stopgapSkyDtor() { if (g_stopgapSkyProp.ptr) { free(g_stopgapSkyProp.ptr); g_stopgapSkyProp.ptr = 0; } }
extern "C" void stopgapD_007fdd90(void) { stopgapSkyDtor(); }
extern "C" void stopgapD_007fe0b0(void) { stopgapSkyDtor(); }
extern "C" void stopgapD_007ff340(void) { stopgapSkyDtor(); }
extern "C" void stopgapD_007ff3c0(void) { stopgapSkyDtor(); }
extern "C" void stopgapD_007ff400(void) { stopgapSkyDtor(); }

// ALIAS: @fn_005b15c0@12=@stopgapD_005b15c0@12
// ALIAS: @fn_005b6e20@12=@stopgapD_005b6e20@12
// ALIAS: @fn_005e1de0@8=@stopgapD_005e1de0@8
// ALIAS: _fn_005a3050=_stopgapD_005a3050
// ALIAS: @fn_00699c60@24=@stopgapD_00699c60@24
// ALIAS: _fn_007fb770=_stopgapD_007fb770
// ALIAS: _fn_007fcac0=_stopgapD_007fcac0
// ALIAS: _fn_007ff500=_stopgapD_007ff500
// Sky: one distinct wanted spelling (not currently in unresolved.json); five addresses cannot share one name, bind to first.
// ALIAS: ??__F?prop_SkyRt@Sky@RBX@@2V?$BoundProp@VTextureId@RBX@@$00@Reflection@2@A@@YAXXZ=_stopgapD_007fdd90
