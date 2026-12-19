// =============================================================================
// AutoRecover_004afbf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/JointsService__AutoRecover_004afbf0.cpp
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

// INFERRED: no header for RBX::JointsService exists. The target is the compiler-generated
// adjustor{16} thunk for the vector deleting destructor (sub ecx,16 ; jmp primary deleting dtor).
// INFERRED: the real class hierarchy is unknown; only the 16-byte offset of the second
// polymorphic base is taken from the thunk.

namespace RBX
{

struct JointsServicePrimaryBase {
    virtual ~JointsServicePrimaryBase() {}
    int pad[3]; // INFERRED: fills the first 16 bytes (vptr + 12 bytes)
};

struct JointsServiceSecondaryBase {
    virtual ~JointsServiceSecondaryBase() {}
};

class JointsService : public JointsServicePrimaryBase, public JointsServiceSecondaryBase {
public:
    JointsService();
    virtual ~JointsService();
};

// Defining the constructor forces emission of the vtable, and with it the
// `vector deleting destructor'`adjustor{16}' thunk for the secondary base.
// dd: definition dropped, defined in DataModelInitialize.obj: JointsService::JointsService() {}
// dd: definition dropped, defined in DataModelInitialize.obj: JointsService::~JointsService() {}


} // namespace RBX
