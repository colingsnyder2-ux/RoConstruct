// =============================================================================
// AutoRecover_005d2990.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005d2990.cpp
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
extern "C" char g_0083bd70[];
extern "C" void* __cdecl fn_005d2760(void);

struct Local_005d2990_Mfp {
    int a, b, c;
};

struct Local_005d2990_Ref {
    int* _Ref;
    explicit Local_005d2990_Ref(int* p) : _Ref(p) {}
};

struct Local_005d2990_AutoPtr {
    int* _Myptr;
    explicit Local_005d2990_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005d2990_AutoPtr(Local_005d2990_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005d2990_AutoPtr(Local_005d2990_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005d2990_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005d2990_Ref(p);
    }
    ~Local_005d2990_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005d2990_AutoPtr __cdecl fn_005d2280(Local_005d2990_Mfp getter, Local_005d2990_Mfp setter);

struct Local_005d2990_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005d2990_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005d2990(
    Local_005d2990_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005d2990_Mfp getter, Local_005d2990_Mfp setter,
    int flags)
{
    self->init(fn_005d2760(), name, category, fn_005d2280(getter, setter), flags);
    *(void**)self = g_0083bd70;
    return self;
}
