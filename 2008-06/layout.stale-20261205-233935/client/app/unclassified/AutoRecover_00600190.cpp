// =============================================================================
// AutoRecover_00600190.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00600190.cpp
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

namespace RBX
{

// INFERRED: no class headers were available, so these are minimal stand-ins.
// The target is the compiler-generated thunk
// `DescribedCreatable<Tool,BackpackItem,&sTool>::`vector deleting destructor'`adjustor{20}'.
// It does `sub ecx,14h` and jumps to the primary vector deleting destructor.

// INFERRED: the primary base is 20 bytes (vfptr + 16 bytes) with no virtual destructor.
class Local_00600190_Base0 {
public:
    virtual void describe() {}
    int pad[4];
};

// INFERRED: the secondary base at offset 20 owns the virtual destructor.
class Local_00600190_Base1 {
public:
    virtual ~Local_00600190_Base1() {}
    int x;
};

// INFERRED: stand-in for BackpackItem.
class BackpackItem : public Local_00600190_Base0, public Local_00600190_Base1 {
public:
    BackpackItem() : y(0) {}
    virtual ~BackpackItem() {}
    int y;
};

// INFERRED: stand-in for Tool.
class Tool : public BackpackItem {
public:
    Tool() {}
    virtual ~Tool() {}
};

extern const char* const sTool;
const char* const sTool = "Tool";

template<class T, class Base, const char* const* Name>
class DescribedCreatable : public Base {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

// Explicit instantiation emits the vftables and the adjustor{20} thunk.
template class DescribedCreatable<Tool, BackpackItem, &sTool>;

}
