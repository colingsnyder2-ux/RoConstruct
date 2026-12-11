// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];
extern "C" void __fastcall fn_004f0840(void* self);

struct HideGuard {
    void* s; unsigned* pf;
    __forceinline HideGuard(void* p, unsigned* f):s(p),pf(f){*(void**)p=g_0826fec;}
    __forceinline ~HideGuard(){*(void**)s=g_0826e94; if (*pf&1) ::operator delete(s);}
};
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    HideGuard g(self, &flags);
    fn_004f0840(self);
    return self;
}
