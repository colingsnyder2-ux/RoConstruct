// =============================================================================
// AutoRecover_007f6330.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6330.cpp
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

// INFERRED: the two 12-byte by-value arguments are virtual-inheritance style
// member-function-pointer triples {code address, adjustment, index}.
struct RbxMemberPtr
{
    void* fn;
    int adj;
    int idx;
};

// INFERRED: getter / setter thunks referenced by address only.
extern "C" void fn_005dc480();
extern "C" void fn_005d8c10();

// INFERRED: the callee takes (name, category, setter, getter, flag) after 'this'.
extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      RbxMemberPtr setter, RbxMemberPtr getter,
                                      int flag);

namespace RBX
{

// INFERRED: the property descriptor type is unknown; this stand-in has a non-trivial
// destructor so the compiler emits the atexit registration.
struct PropLeftLegType
{
    char storage[0x40]; // INFERRED: size unknown
    PropLeftLegType()
    {
        RbxMemberPtr getter = { (void*)&fn_005dc480, -332, 0 };
        RbxMemberPtr setter = { (void*)&fn_005d8c10, -332, 0 };
        fn_005da4e0(this, 0, "LeftLeg", "Data", setter, getter, 1);
    }
    ~PropLeftLegType(); // INFERRED: defined elsewhere (0x7ff2e0 stub calls it)
};

PropLeftLegType propLeftLeg;

}
