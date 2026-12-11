// =============================================================================
// ContentProvider__WF_range_0055db60_0055db60_0055db60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__WF_range_0055db60_0055db60_0055db60.cpp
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

struct Table {
    void (__cdecl *manage)(void *, void *, int);
};

struct Argument {
    unsigned char prefix[8];
    Table *table;
    unsigned char padding[4];
    unsigned char data[24];

    ~Argument();
};

inline Argument::~Argument()
{
    if (table) {
        void (__cdecl *fn)(void *, void *, int) = table->manage;
        if (fn)
            fn(data, data, 1);
    }
}

struct S {
    Table *table;
    unsigned char padding[4];
    unsigned char data[24];

    S *sub_0055db60(Argument arg);
};

S *S::sub_0055db60(Argument arg)
{
    table = 0;
    if (arg.table) {
        table = arg.table;
        table->manage(arg.data, data, 0);
    }
    return this;
}
