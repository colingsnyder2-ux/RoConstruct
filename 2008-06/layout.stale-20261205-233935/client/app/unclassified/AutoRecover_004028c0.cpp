// =============================================================================
// AutoRecover_004028c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004028c0.cpp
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

// INFERRED: layout of CComPolyObject<CAxHostWindow>: vptr at +0, m_dwRef at +4,
// virtual slot 3 (+0xc) is the deleting destructor (after QueryInterface/AddRef/Release).
struct PolyObj {
    virtual long __stdcall QueryInterface_(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef_();
    virtual unsigned long __stdcall Release_();
    virtual ~PolyObj();
    long m_dwRef;
};

// INFERRED: CComSingleThreadModel::Decrement works through a long* (hides the
// non-null knowledge of the object pointer so the delete keeps its null test).
static inline long Decrement(long* p)
{
    return --(*p);
}

extern "C" unsigned long __stdcall fn_004028c0(PolyObj* self)
{
    unsigned long l = (unsigned long)Decrement(&self->m_dwRef);
    if (l == 0)
        delete self;
    return l;
}
