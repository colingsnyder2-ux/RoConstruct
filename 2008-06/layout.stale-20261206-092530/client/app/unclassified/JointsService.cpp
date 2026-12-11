// =============================================================================
// AutoRecover_004afb60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004afb60.cpp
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

// INFERRED: no class header is available. The target is a compiler-generated
// `vector deleting destructor'`adjustor{20}' thunk (sub ecx,0x14 ; jmp primary).
// C++ source cannot define it directly. Instead the class layout is modelled so
// that MSVC emits it: JointsService has a 20-byte primary base (vptr + 16 bytes)
// and a polymorphic secondary base at offset 0x14 with a virtual destructor.
// The thunk is emitted along with the vtable, and the constructor below forces
// the vtable to be emitted.

namespace RBX
{

// INFERRED: primary base, 20 bytes (vptr + 4 ints)
struct JointsServicePrimaryBase {
    int pad[4];
    virtual ~JointsServicePrimaryBase() {}
};

// INFERRED: secondary base located at offset 20 with a virtual destructor
struct JointsServiceSecondaryBase {
    virtual ~JointsServiceSecondaryBase() {}
};

class JointsService : public JointsServicePrimaryBase, public JointsServiceSecondaryBase {
public:
    JointsService();
    virtual ~JointsService();
    int field;
};

JointsService::JointsService()
    : field(0)
{
}

JointsService::~JointsService()
{
}

} // namespace RBX
