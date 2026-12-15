// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 0043cfa0 = XTP property-grid item ctor (base ctor 0043a070 at +0x10c, vtables 008144e4/00814484/00814478, ctx at +0x12c). SEH not reproduced.
#include <string>
extern "C" {
extern char g_008144e4[], g_00814484[], g_00814478[];
void __fastcall fn_00713510(void* self, int edx, const char* s, int a, int b);
void __fastcall fn_0043a070(void* self, int edx, void* a, void* b);
void __fastcall fn_007120e0(void* self, int edx, int flag);
void* __fastcall fn_0043cfa0(char* self, int edx, char* a, void* b) {
    fn_00713510(self, 0, ((std::string*)(*(char**)(a + 4) + 4))->c_str(), 0, 0);
    char* base = self + 0x10c;
    fn_0043a070(base, 0, a, b);
    *(int*)(self + 0xfc) = 1;
    *(void**)self = g_008144e4;
    *(void**)(self + 0x20) = g_00814484;
    *(void**)base = g_00814478;
    *(void**)(self + 0x12c) = a;
    unsigned char f = ((unsigned char (__fastcall*)(void*, int))(*(void***)a)[1])(a, 0);
    fn_007120e0(self, 0, f);
    return self;
}
}
#pragma comment(linker, "/alternatename:_fn_0043cfa0=@fn_0043cfa0@8")
#pragma comment(linker, "/alternatename:_func_0043cfa0=@fn_0043cfa0@8")
#pragma comment(linker, "/alternatename:@func_0043cfa0@8=@fn_0043cfa0@8")
