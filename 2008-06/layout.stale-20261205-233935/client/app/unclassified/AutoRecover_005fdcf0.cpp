// =============================================================================
// AutoRecover_005fdcf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005fdcf0.cpp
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

extern "C" void* fn_006a0920(unsigned int size);

struct Local_005fdcf0_Base {};
struct Local_005fdcf0_Obj : virtual public Local_005fdcf0_Base {};

typedef int (Local_005fdcf0_Obj::*Local_005fdcf0_GetFn)() const;
typedef void (Local_005fdcf0_Obj::*Local_005fdcf0_SetFn)(int);

struct Local_005fdcf0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_005fdcf0_GetSetImpl : public Local_005fdcf0_GetSet {
    Local_005fdcf0_GetFn get;
    Local_005fdcf0_SetFn set;

    Local_005fdcf0_GetSetImpl(Local_005fdcf0_GetFn g, Local_005fdcf0_SetFn s)
        : Local_005fdcf0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_005fdcf0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_005fdcf0_Obj*)o)->*set)(v); }
};

struct Local_005fdcf0_AutoPtr {
    Local_005fdcf0_GetSet* _Myptr;
    Local_005fdcf0_AutoPtr* set(Local_005fdcf0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_005fdcf0_AutoPtr* fn_005fdcf0(Local_005fdcf0_AutoPtr* __restrict out, Local_005fdcf0_GetFn get, Local_005fdcf0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_005fdcf0_GetSetImpl(get, set));
}
