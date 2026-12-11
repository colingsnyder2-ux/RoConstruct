// =============================================================================
// Unit_005a4bd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_005a4bd0.cpp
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

extern "C" void* (__cdecl * const malloc)(unsigned int);

struct Buffer {
    char data[24];
};

typedef void (__cdecl *Manager)(const Buffer*, Buffer*, int);

struct Table {
    Manager manager;
};

struct Function {
    Table* table;
    unsigned int reserved;
    Buffer buffer;

    Function(const Function&);
    ~Function();
};

__forceinline Function::Function(const Function& other) : table(0) {
    if (other.table) {
        table = other.table;
        other.table->manager(&other.buffer, &buffer, 0);
    }
}

__forceinline Function::~Function() {
    if (table) {
        Manager manager = table->manager;
        if (manager)
            manager(&buffer, &buffer, 1);
    }
}

struct Tag {};

struct Object {
    char storage[0x178];

    Object(Function);
    static void* __cdecl operator new(unsigned int);
    static void __cdecl operator delete(void*);
};

__forceinline void* __cdecl Object::operator new(unsigned int size) {
    return malloc(size);
}

struct Result {
    Object* pointer;
    void* control;

    Result(Object*, Tag);
    ~Result();
};

Result __cdecl f(Function function) {
    return Result(new Object(function), Tag());
}
