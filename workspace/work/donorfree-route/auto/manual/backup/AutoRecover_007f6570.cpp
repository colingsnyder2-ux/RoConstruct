// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" int __fastcall fn_005da8b0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);

extern "C" void fn_007ff3c0();
extern "C" int __cdecl atexit(void (__cdecl *)(void));

// INFERRED: unknown code addresses used as callbacks (getter/setter)
extern "C" void fn_005d7520();
extern "C" void fn_005dc270();

// INFERRED: global object being initialized
extern "C" char g_0097a26c[];

extern "C" void fn_007f6570()
{
    fn_005da8b0(g_0097a26c, 0,
        (int)"Jump", (int)"Control",
        (int)&fn_005d7520, -332, 0,
        (int)&fn_005dc270, -332, 0,
        4);
    atexit((void (__cdecl *)(void))fn_007ff3c0);
}
