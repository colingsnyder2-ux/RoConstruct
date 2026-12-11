// =============================================================================
// AutoRecover_005fe930.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005fe930.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
void __cdecl operator delete(void*) throw();
extern "C" char g_00841b18[];
extern "C" void* __cdecl fn_005c3810(void);

struct Local_005fe930_Mfp {
    int a, b, c;
};

struct Local_005fe930_Ref {
    int* _Ref;
    explicit Local_005fe930_Ref(int* p) : _Ref(p) {}
};

struct Local_005fe930_AutoPtr {
    int* _Myptr;
    explicit Local_005fe930_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005fe930_AutoPtr(Local_005fe930_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005fe930_AutoPtr(Local_005fe930_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005fe930_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005fe930_Ref(p);
    }
    ~Local_005fe930_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005fe930_AutoPtr __cdecl fn_005fdd50(Local_005fe930_Mfp getter, Local_005fe930_Mfp setter);

struct Local_005fe930_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005fe930_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005fe930(
    Local_005fe930_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005fe930_Mfp getter, Local_005fe930_Mfp setter,
    int flags)
{
    self->init(fn_005c3810(), name, category, fn_005fdd50(getter, setter), flags);
    *(void**)self = g_00841b18;
    return self;
}
