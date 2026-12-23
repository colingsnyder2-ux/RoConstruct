// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
