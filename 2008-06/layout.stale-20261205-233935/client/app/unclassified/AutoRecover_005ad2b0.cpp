// =============================================================================
// AutoRecover_005ad2b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ad2b0.cpp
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

extern "C" char g_0080bc18[];
extern "C" char g_008344e0[];
extern "C" void* __cdecl fn_005ad200(void);

struct Local_005ad2b0_Mfp {
    int fn;
    int delta;
};

struct Local_005ad2b0_GetSet {
    void* vtbl;
    void* desc;
    int member;
    int pad;
    Local_005ad2b0_Mfp changed;
    Local_005ad2b0_GetSet(void* d, int m, Local_005ad2b0_Mfp c)
        : vtbl(g_008344e0), desc(d), member(m), changed(c) {}
};

struct Local_005ad2b0_Ref {
    Local_005ad2b0_GetSet* _Ref;
    explicit Local_005ad2b0_Ref(Local_005ad2b0_GetSet* p) : _Ref(p) {}
};

struct Local_005ad2b0_AutoPtr {
    Local_005ad2b0_GetSet* _Myptr;
    explicit Local_005ad2b0_AutoPtr(Local_005ad2b0_GetSet* p = 0) throw() : _Myptr(p) {}
    Local_005ad2b0_AutoPtr(Local_005ad2b0_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005ad2b0_AutoPtr(Local_005ad2b0_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005ad2b0_Ref() throw() {
        Local_005ad2b0_GetSet* p = _Myptr;
        _Myptr = 0;
        return Local_005ad2b0_Ref(p);
    }
    ~Local_005ad2b0_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
    void reset(Local_005ad2b0_GetSet* p = 0) {
        if (p != _Myptr) {
            if (_Myptr != 0)
                delete _Myptr;
        }
        _Myptr = p;
    }
};

struct Local_005ad2b0_Base {
    char pad[0x14];
    Local_005ad2b0_AutoPtr getset;
    Local_005ad2b0_Base(void* cd, const char* name, const char* category,
        Local_005ad2b0_AutoPtr gs, int flags);
    virtual ~Local_005ad2b0_Base();
};

struct Local_005ad2b0 : public Local_005ad2b0_Base {
    static void* operator new(unsigned int, void* p) throw() { return p; }
    __forceinline Local_005ad2b0(const char* name, const char* category,
        int member, Local_005ad2b0_Mfp changed, int flags)
        : Local_005ad2b0_Base(fn_005ad200(), name, category,
            Local_005ad2b0_AutoPtr(), flags)
    {
        *(void**)this = g_0080bc18;
        getset.reset(new Local_005ad2b0_GetSet(this, member, changed));
    }
};

extern "C" void* __fastcall fn_005ad2b0(
    void* self, int unusedEdx,
    const char* name, const char* category,
    int member, Local_005ad2b0_Mfp changed, int flags)
{
    __assume(self != 0);
    return new (self) Local_005ad2b0(name, category, member, changed, flags);
}
