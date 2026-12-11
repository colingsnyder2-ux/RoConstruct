// =============================================================================
// Unit_0057b630.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_0057b630.cpp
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

struct Value {
    int first;
    int second;
    Value(const Value&);
    ~Value();
};

extern Value __cdecl func_00618a40(int);

struct Dispatcher {
    void func_0057b570(void*, Value, int);
};

extern Dispatcher dispatcher;

struct VirtualPart {
    virtual void invoke(int);
};

struct DataModel {
    char padding[0x1f0];
    VirtualPart part;

    void func_0053e2a0(int, int);
    void func_0057b630(int, int*);
};

void DataModel::func_0057b630(int a, int* b)
{
    func_0053e2a0(a, reinterpret_cast<int>(b));
    part.invoke(1);
    int value = *b;
    void* object = reinterpret_cast<char*>(this) + 0x14;
    dispatcher.func_0057b570(object, func_00618a40(a), value);
}
