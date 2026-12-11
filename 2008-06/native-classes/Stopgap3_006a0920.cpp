// STOPGAP: functional rewrite, not exact. 006a0920 = jmp [IAT 0x803f24] = mfc90 ordinal 798 = ??2@YAPAXI@Z (operator new);
// 005bb320 = jmp 005bb2c0, a function-local static getter (identity CoordinateFrame, 48 bytes) returning its address.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>

extern "C" void* __cdecl fn_006a0920_c(unsigned size) { return ::operator new(size); }
// callers declare it __fastcall(self, edx, size): only the stack arg is the size
extern "C" void* __fastcall fn_006a0920_fc(void*, int, unsigned size) { return ::operator new(size); }

// INFERRED: identity rotation + zero translation, matching the default-constructed static at 0x9771e0.
extern "C" void* __cdecl fn_005bb320_c() {
    static float frame[12] = { 1,0,0, 0,1,0, 0,0,1, 0,0,0 };
    return frame;
}

// _fn_006a0920 is bound to the real ??2@YAPAXI@Z (mfc90 operator new) by canonical.rsp; the alias to this stopgap conflicted.
#pragma comment(linker, "/alternatename:@fn_006a0920@12=@fn_006a0920_fc@12")
#pragma comment(linker, "/alternatename:?G1_func_005bb320@@YAXXZ=_fn_005bb320_c")
