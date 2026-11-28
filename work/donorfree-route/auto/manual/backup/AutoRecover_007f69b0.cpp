// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: global SignalDesc object at 0x97a88c is opaque (declared as a byte array); constructor and atexit are extern.
extern "C" char g_0097a88c[];
extern "C" void __fastcall fn_005e1490(void* self, int unusedEdx, const char* a, const char* b);
extern "C" void fn_007ff8c0(void);
extern "C" int __cdecl fn_006a17af(void (*f)(void));

extern "C" void fn_007f69b0(void)
{
    fn_005e1490(g_0097a88c, 0, "LightingChanged", "skyboxChanged");
    fn_006a17af(fn_007ff8c0);
}
