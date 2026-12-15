// STOPGAP: functional rewrite from disassembly; not byte-exact
// Family D: unnamed functions + Sky prop_SkyRt atexit destructors.
#include <stdlib.h>

// ---- scalar deleting destructors (orig: thiscall; push esi; call baseDtor; if(flags&1) free(this); return this; ret 4)
// STOPGAP: base dtors (005b0da0, 005b6a40) not called: not recovered. Fastcall w/ dummy edx == same ABI as thiscall+1 stack arg.
extern "C" void* __fastcall stopgapD_005b15c0(void* self, void*, int flags) {   // orig base dtor 005b0da0
    if (flags & 1) free(self);
    return self;
}
extern "C" void* __fastcall stopgapD_005b6e20(void* self, void*, int flags) {   // orig base dtor 005b6a40
    if (flags & 1) free(self);
    return self;
}
// wanted @fn_005e1de0@8: two-arg fastcall decoration; orig is (this, flags) thiscall deleting dtor (base 005e1d60).
// STOPGAP-NULL: decoration has no stack arg slot for flags, so no free; returns self.
extern "C" void* __fastcall stopgapD_005e1de0(void* self, void*) { return self; }
// wanted _fn_005a3050 (cdecl): orig is thiscall deleting dtor of RBX::Workspace-unit class (base 005a28c0).
// STOPGAP-NULL: does nothing, returns 0.
extern "C" void* stopgapD_005a3050(void) { return 0; }

// ---- STOPGAP-NULL: wanted @fn_00699c60@24. Orig: std::vector<12-byte Vec3>::_Insert_n(pos, count, const Vec3& val)
// (EH frame, grows/relocates buffer via 0068d4b0/68e350/693eb0 helpers; begin=[this+0xc], end=[this+0x10], cap=[this+0x14]).
extern "C" void __fastcall stopgapD_00699c60(void*, void*, int, int, int, int) {}

// ---- STOPGAP-NULL: 0065a5d0 (RBX::BallBallContact unit, not an unresolved name). Orig: iterates a 3D integer box
// ([ax,ay,az]..[bx,by,bz]) and for cells inside/outside two other boxes dispatches to 0065a220 / 659890+65a080. Unbound.
extern "C" void __fastcall stopgapD_0065a5d0(void*, void*, int, int, int, int, int) {}

// ---- STOPGAP-NULL: static initializers. Orig: SEH frame, call ctor 004199e0 on global (007fb770: 0x96fcb8,
// 007fcac0: 0x973cb8, 007ff500: 0x97a360), then store vtable 0x80b730 at 0x96fca0 / 0x973ca0 / 0x97a348. Not constructed here.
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
