// =============================================================================
// W1_Unit005c91b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/W1_Unit005c91b0.cpp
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

void * __cdecl operator new(unsigned int);

struct Deleter {
    void operator()(void *) const;
};

struct ControlBlock {
    int strong;
    int weak;
    void *pointer;
    Deleter deleter;

    ControlBlock(void *, Deleter);
    virtual ~ControlBlock();
    virtual void dispose();
    virtual void destroy();
    virtual void *get_deleter(const void *);
};

inline ControlBlock::ControlBlock(void *p, Deleter d)
    : strong(1), weak(1), pointer(p), deleter(d)
{
}

struct SharedCount {
    ControlBlock *control;
    SharedCount(void *, Deleter);
};

SharedCount::SharedCount(void *p, Deleter d)
    : control(0)
{
    try {
        control = new ControlBlock(p, d);
    } catch (...) {
        d(p);
        throw;
    }
}
