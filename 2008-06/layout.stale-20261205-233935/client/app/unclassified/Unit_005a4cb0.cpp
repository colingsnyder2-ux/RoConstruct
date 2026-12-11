// =============================================================================
// Unit_005a4cb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_005a4cb0.cpp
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

typedef unsigned int size_t;

extern "C" void *(__cdecl *allocate_memory)(size_t);

struct Function
{
    typedef void (__cdecl *Manager)(void *, void *, int);

    Manager *manager;
    unsigned int reserved;
    unsigned char storage[24];

    Function(const Function &);
    ~Function();
};

inline Function::Function(const Function &other)
{
    manager = 0;
    if (other.manager)
    {
        manager = other.manager;
        (*other.manager)((void *)other.storage, storage, 0);
    }
}

inline Function::~Function()
{
    if (manager)
    {
        Manager operation = *manager;
        if (operation)
            operation(storage, storage, 1);
    }
}

struct Object
{
    unsigned char storage[0x178];

    Object(Function);
    static void *operator new(size_t);
    static void operator delete(void *);
};

inline void *Object::operator new(size_t size)
{
    return allocate_memory(size);
}

struct Empty
{
};

struct Result
{
    Object *pointer;
    void *control;

    Result(Object *, Empty);
    ~Result();
};

Result create(Function function)
{
    return Result(new Object(function), Empty());
}
