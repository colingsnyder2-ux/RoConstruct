// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R2 007fbae0: atexit destructor stub of the global at 00970c94: destroy member at +0x18 (fn_004199e0, EH-covered), then reset first word
// of the object at 00970c7c-ish to base vtable 0x80b730. Same family as Stopgap_007fca80.cpp.
// INFERRED: layout of the global (0x970c94 member, 0x970c7c vptr) from the disassembly only.
extern char g_00970c7c[];
extern "C" char g_0080b730[];
struct Member_00970c94 { ~Member_00970c94(); char d[8]; };
struct Desc_00970c7c { void* vptr; char pad[0x14]; Member_00970c94 m; };
extern Desc_00970c7c g_00970c7c_obj;
extern "C" void __cdecl fn_007fbae0()
{
    g_00970c7c_obj.m.~Member_00970c94();
    g_00970c7c_obj.vptr = g_0080b730;
}
