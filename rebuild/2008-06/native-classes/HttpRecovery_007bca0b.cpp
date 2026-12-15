// native-flags: /O1 /Ob2 /Oy- /GF /GS- /EHsc /MD /hotpatch /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 007bca0b (42 B, ret 8): statically linked MFC 9.0 helper (CSpinButtonCtrl range) that stores a flag byte
// (+0x14) and a code-page value (+0x44) in the current AFX_MODULE_STATE and, when the flag is 0, switches the CRT to
// the system ANSI multibyte code page (_setmbcp(_MB_CP_ANSI = -3)); always returns TRUE. Function-map says
// util/http.cpp; it is MFC library code. Names/layout INFERRED from the body.
#include <mbctype.h>
struct Fn007bca0bModuleState {
    char pad0[0x14];
    unsigned char mbEnabled;
    char pad1[0x44 - 0x15];
    int codePage;
};
Fn007bca0bModuleState* __stdcall Fn007bca0bGetModuleState();   // 006a0926 AfxGetModuleState (static thunk, direct call)
int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage)
{
    Fn007bca0bModuleState* state = Fn007bca0bGetModuleState();
    state->mbEnabled = enabled;
    state->codePage = codePage;
    if (!enabled)
        _setmbcp(_MB_CP_ANSI);
    return 1;
}
