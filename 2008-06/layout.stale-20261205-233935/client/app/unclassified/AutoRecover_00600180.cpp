// =============================================================================
// AutoRecover_00600180.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00600180.cpp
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

// INFERRED: no class headers were provided. The target is the compiler-generated
// adjustor{16} thunk (this -= 16; jmp vector deleting destructor) for the secondary-base
// vtable slot of DescribedCreatable<Tool,BackpackItem,&sTool>.
// The classes are modelled locally: a 16-byte primary base (BackpackItem) plus a
// second polymorphic base at offset 16.

namespace RBX
{

extern const char* const sTool;
const char* const sTool = "Tool";

// INFERRED: primary base, 16 bytes (vptr + 3 ints)
class BackpackItem {
public:
    BackpackItem() : a(0), b(0), c(0) {}
    virtual ~BackpackItem() {}
private:
    int a, b, c;
};

// INFERRED: secondary base at offset 16 with a virtual destructor
class Local_00600180 {
public:
    virtual ~Local_00600180() {}
};

class Tool;

template<class T, class Base, const char* const* Name>
class DescribedCreatable : public Base, public Local_00600180 {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

class Tool : public DescribedCreatable<Tool, BackpackItem, &sTool> {
};

template class DescribedCreatable<Tool, BackpackItem, &sTool>;

} // namespace RBX
