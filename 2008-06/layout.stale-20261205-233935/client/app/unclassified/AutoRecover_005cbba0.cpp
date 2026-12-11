// =============================================================================
// AutoRecover_005cbba0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005cbba0.cpp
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

// INFERRED: no class headers were provided. This is a minimal local hierarchy
// where ControllerService has a primary base of 20 bytes (vptr + 16 bytes)
// and a secondary polymorphic base at offset 20 with a virtual destructor.
// The compiler then emits the `vector deleting destructor'`adjustor{20}'
// thunk (sub ecx,0x14 ; jmp real vector deleting dtor) for the secondary
// base's vtable slot. An out-of-line constructor is defined so the vtables
// (and therefore the deleting destructor and its adjustor thunk) are emitted.

namespace RBX
{

class ControllerServicePrimaryBase {
public:
    virtual ~ControllerServicePrimaryBase() {}
    int pad[4];
};

class ControllerServiceSecondaryBase {
public:
    virtual ~ControllerServiceSecondaryBase() {}
};

class ControllerService : public ControllerServicePrimaryBase,
                          public ControllerServiceSecondaryBase {
public:
    ControllerService();
    virtual ~ControllerService();
};

// INFERRED: constructor present only to force vtable emission in this TU.
ControllerService::ControllerService()
{
}

ControllerService::~ControllerService()
{
}

} // namespace RBX
