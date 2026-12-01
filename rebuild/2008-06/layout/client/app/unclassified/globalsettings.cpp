// =============================================================================
// AutoRecover_00568600.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00568600.cpp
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

// INFERRED: shared_ptr-style control block (vtable, use count, weak count, ptr) built from
// INFERRED: arg2 is the empty Creatable<Instance>::Deleter, passed by value and unused here.
extern "C" void* fn_006a0920(unsigned int size);

struct SpCountedDeleter {
    virtual void dispose();
    int useCount;
    int weakCount;
    void* ptr;
    SpCountedDeleter(void* p) : useCount(1), weakCount(1), ptr(p) {}
    void* operator new(unsigned int size) { return fn_006a0920(size); }
};

struct DeleterTag { };

struct SharedHolder {
    SpCountedDeleter* pn;
    SharedHolder(void* p, DeleterTag d) {
        pn = 0;
        pn = new SpCountedDeleter(p);
    }
};
