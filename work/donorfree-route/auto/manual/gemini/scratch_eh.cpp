// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" void __fastcall fn_005107a0(void* self, int unusedEdx);
extern "C" void __fastcall fn_005cc120(void* self, int unusedEdx);
extern "C" char g_x[];

struct BaseGuard {
    void* s;
    __forceinline ~BaseGuard() { fn_005cc120(s, 0); }
};
struct MemberGuard {
    void* s;
    __forceinline ~MemberGuard() { fn_005107a0(s, 0); }
};
struct SharedGuard {
    void* s;
    __forceinline ~SharedGuard() { void* p = *(void**)((char*)s + 4); if (p) fn_005107a0(p, 0); }
};

extern "C" void __fastcall fn_005cdbf0(void* self, int unusedEdx)
{
    BaseGuard bg = { self };
    MemberGuard mg = { self };
    *(void**)self = g_x;
    SharedGuard sg = { self };
    (void)bg; (void)mg; (void)sg;
}
