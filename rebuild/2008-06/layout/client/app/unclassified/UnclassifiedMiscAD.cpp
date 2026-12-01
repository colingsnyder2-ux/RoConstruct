// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
// no real header is included to avoid inlining TypedPropertyDescriptor<T> ctor.
void __cdecl operator delete(void*) throw();
extern "C" char g_0083d654[];
extern "C" void* __cdecl fn_005c0860(void);

struct Local_005da7e0_Mfp {
    int a, b, c;
};

struct Local_005da7e0_Ref {
    int* _Ref;
    explicit Local_005da7e0_Ref(int* p) : _Ref(p) {}
};

struct Local_005da7e0_AutoPtr {
    int* _Myptr;
    explicit Local_005da7e0_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005da7e0_AutoPtr(Local_005da7e0_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005da7e0_AutoPtr(Local_005da7e0_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005da7e0_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005da7e0_Ref(p);
    }
    ~Local_005da7e0_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005da7e0_AutoPtr __cdecl fn_005d8230(Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter);

struct Local_005da7e0_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005da7e0_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005da7e0(
    Local_005da7e0_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter,
    int flags)
{
    self->init(fn_005c0860(), name, category, fn_005d8230(getter, setter), flags);
    *(void**)self = g_0083d654;
    return self;
}

// INFERRED: 12-byte pointer-to-member representation (fn, this-adjust, vbtable index)
// passed by value for the getter and the setter.
struct MemFnRep {
    void* fn;
    int adj;
    int vbIndex;
};

// INFERRED: accessor code addresses in the original exe (never called here, only referenced).
extern "C" void fn_005d8b10(void);
extern "C" void fn_005dc600(void);

extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx, const char* name, const char* category,
                                      MemFnRep getter, MemFnRep setter, int flag);

namespace RBX {

// INFERRED: property descriptor object constructed in place; layout unknown.
struct PropTorsoDesc {
    char storage[64];
    __forceinline PropTorsoDesc() {
        MemFnRep getter = { (void*)&fn_005d8b10, (int)0xfffffeb4, 0 };
        MemFnRep setter = { (void*)&fn_005dc600, (int)0xfffffeb4, 0 };
        fn_005da4e0(this, (int)0xfffffeb4, "Torso", "Data", getter, setter, 1);
    }
    ~PropTorsoDesc() {}
};

PropTorsoDesc propTorso;

} // namespace RBX

// INFERRED: the caller pushes four stack args and pops 0x10 afterwards, so the callee is plain cdecl.
extern "C" void __cdecl fn_005a0a30(int a1, int a2, int a3, int a4);

// INFERRED: unknown global at 0x94b840 (likely a vtable); its address is stored into *b.
extern "C" char g_0094b840[];

extern "C" void __cdecl fn_005a1260(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a0a30(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094b840;
}

// INFERRED: the supplied __fastcall declaration for fn_005a0a90 does not fit the
// disassembly. The caller pushes 4 stack arguments and pops them itself
// (add esp, 0x10) without setting ecx, so this is declared as plain __cdecl.
extern "C" int __cdecl fn_005a0a90(int a1, int a2, int a3, int a4);

// INFERRED: the value stored at [b] is a vtable-like data address in the original exe.
extern "C" int g_0094b8c8[];

extern "C" void __cdecl fn_005a12a0(int a, int b, int c)
{
    if (c != 3)
    {
        // The low byte is zeroed and the upper bytes of the stack slot are
        // reused from c, then passed as the 4th argument.
        char zero = 0;
        fn_005a0a90(a, b, c, *(int*)&zero);
        return;
    }
    *(void**)b = (void*)g_0094b8c8;
}

struct Flag
{
    bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0094b940[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_005a0af0(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_005a12e0(const void* source, void* destination, int operation)
{
    if (operation != 3)
    {
        Flag flag = { false };
        fn_005a0af0(source, destination, operation, flag);
    }
    else
    {
        *static_cast<const void**>(destination) = g_0094b940;
    }
}

// INFERRED: the disassembly pushes four stack args and the caller pops them
// (add esp,0x10), with no ecx setup, so the callee is declared cdecl here,
// as in the verified analog, rather than as the fastcall helper form.
extern "C" void __cdecl fn_005a0400(int a1, int a2, int a3, int a4);

// INFERRED: the value stored at 0x94ba80 is the address of an unknown global
// (probably a vtable), so it is declared as an extern symbol.
extern "C" char g_0094ba80[];

extern "C" void __cdecl fn_005a1380(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a0400(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094ba80;
}
