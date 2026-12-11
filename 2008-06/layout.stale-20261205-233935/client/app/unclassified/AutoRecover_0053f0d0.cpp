// =============================================================================
// AutoRecover_0053f0d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f0d0.cpp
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

#include <new>

// INFERRED: no class header was available, so the layout below is reconstructed from the disassembly.
// The unknown callees are declared with the fn_<addr> convention.
extern "C" int __fastcall fn_004d6f60(void* self, int unusedEdx, int arg); // chain_client<...> ctor
extern "C" int __fastcall fn_00540800(void* self, int unusedEdx);          // std::set<int> ctor
extern "C" int __fastcall fn_00540a80(void* self, int unusedEdx);

// INFERRED: the destructors are only declared. They are needed so the compiler emits the
// SEH unwind states 0, 1 and 2 seen in the disassembly.
struct ChainClientBase {
    ChainClientBase(int arg) { fn_004d6f60(this, 0, arg); }
    virtual ~ChainClientBase();
    int field4; // INFERRED: second dword of the base
};

struct IntSetMember {  // INFERRED: 0x20 bytes at +8
    char data[0x20];
    IntSetMember() { fn_00540800(this, 0); }
    ~IntSetMember();
};

struct SubMember {     // INFERRED: 0x20 bytes each at +0x28 and +0x48
    char data[0x20];
    SubMember() { fn_00540a80(this, 0); }
    ~SubMember();
};

struct DerivedClient : public ChainClientBase {
    IntSetMember set;
    SubMember a;
    SubMember b;
    DerivedClient(int arg) : ChainClientBase(arg) {}
    virtual ~DerivedClient();
};

extern "C" DerivedClient* __fastcall fn_0053f0d0(DerivedClient* self, int unusedEdx, int arg)
{
    return new (self) DerivedClient(arg);
}
