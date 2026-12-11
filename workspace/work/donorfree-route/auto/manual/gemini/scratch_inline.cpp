// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" void __fastcall fn_005107a0(void* self, int unusedEdx);
extern "C" void __fastcall fn_005cc120(void* self, int unusedEdx);
extern "C" char g_x[];

struct S {
    void* object;
    void* volatile control;
    __forceinline ~S() { if (control) { fn_005107a0(control, 0); } }
};

struct M {
    char pad[0xac];
    __forceinline ~M() { fn_005107a0(this, 0); }
};

struct Q {
    char pad[0x1c8];
    __forceinline ~Q() { fn_005cc120(this, 0); }
};

struct T {
    Q base;      // occupies 0..0x1c8, dtor calls fn_005cc120
    M m;
    char pad[0xa8];
    S s;
    __forceinline ~T() { *(void**)this = g_x; }
};

extern "C" void __fastcall fn_005cdbf0(T* self, int unusedEdx)
{
    self->~T();
}
