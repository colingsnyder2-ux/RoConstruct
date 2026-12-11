// =============================================================================
// JointsService__analog_004afc70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/JointsService__analog_004afc70.cpp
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

extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

__forceinline void addReference(volatile long *count)
{
    _InterlockedExchangeAdd(count, 1);
}

struct Control {
    void *vtable;
    volatile long references;
};

struct Shared {
    void *object;
    Control *control;

    Shared(const Shared &);
    ~Shared();
};

__forceinline Shared::Shared(const Shared &other)
    : object(other.object), control(other.control)
{
    if (control)
        addReference(&control->references);
}

struct InsertResult {
    void *node;
    void *container;
    bool inserted;
};

struct Tree {
    InsertResult insert(void *const &);
};

struct Owner {
    char padding[0x2c90];
    Tree tree;
};

struct Base {
    Owner *owner;

    Base(Owner *);
};

__forceinline Base::Base(Owner *value)
    : owner(value)
{
}

struct S : Base {
    Shared shared;

    virtual ~S();
    S(Owner *, const Shared &);
};

S::S(Owner *value, const Shared &source)
    : Base(value), shared(source)
{
    void *object = source.object;
    value->tree.insert(object);
}
