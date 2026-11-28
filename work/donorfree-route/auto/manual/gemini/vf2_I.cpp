// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];
extern "C" void __fastcall fn_004f0840(void* self);

typedef void (__cdecl* DeleteFn)(void*);
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    struct HideGuard {
        void* s;
        __forceinline HideGuard(void* p):s(p){*(void**)p=g_0826fec;}
        __forceinline ~HideGuard(){*(void**)s=g_0826e94;}
    } g(self);
    fn_004f0840(self);
    DeleteFn d = &operator delete;
    if (flags&1) d(self);
    return self;
}
