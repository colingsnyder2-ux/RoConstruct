// =============================================================================
// AutoRecover_005ef660.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ef660.cpp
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

// INFERRED: The target is a compiler-generated adjustor thunk: it subtracts 0x14 from
// `this` and jumps to FaceInstance's vector deleting destructor. No class headers were
// provided, so the thunk cannot be written directly. Instead this file declares a
// minimal layout in which FaceInstance has a primary base followed by a secondary
// polymorphic base at offset 20. With that layout MSVC emits
// `??_EFaceInstance@RBX@@WBE@AEPAXI@Z` itself.
// The bases, field sizes and names are guesses.

namespace RBX
{

struct PrimaryBase {           // INFERRED: vptr + 16 bytes of data = 20 bytes
    int pad[4];
    virtual ~PrimaryBase() {}
};

struct SecondaryBase {         // INFERRED: sits at offset 20 in FaceInstance
    virtual ~SecondaryBase() {}
};

class FaceInstance : public PrimaryBase, public SecondaryBase {
public:
    FaceInstance();
    virtual ~FaceInstance() {}
};

// Out-of-line constructor: forces the vtable to be emitted, and with it the
// adjustor{20} deleting-destructor thunk.
FaceInstance::FaceInstance() {}

} // namespace RBX
