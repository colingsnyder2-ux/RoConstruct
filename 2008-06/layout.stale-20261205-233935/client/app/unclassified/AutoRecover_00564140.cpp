// =============================================================================
// AutoRecover_00564140.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00564140.cpp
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

// INFERRED: no class header was available. The target is the this-adjusting
// thunk: it subtracts 0x14 from this, then jumps to the primary vector deleting
// destructor. MSVC emits such a thunk when a class overrides a virtual
// destructor that comes from a secondary base at offset 20. The layout below
// is a minimal local reconstruction that makes the compiler generate that thunk.

namespace RBX
{

// INFERRED: primary base, 20 bytes (vptr + 16 bytes of data)
struct DebugSettingsPrimaryBase {
    virtual void primaryVirtual() {}
    char pad[16];
};

// INFERRED: secondary base at offset 20 with the virtual destructor
struct DebugSettingsSecondaryBase {
    virtual ~DebugSettingsSecondaryBase() {}
};

class DebugSettings : public DebugSettingsPrimaryBase, public DebugSettingsSecondaryBase {
public:
    DebugSettings();
    virtual ~DebugSettings();
    virtual void primaryVirtual() {}
};

DebugSettings::~DebugSettings() {}

// The out-of-line constructor forces the vtable to be emitted, and with it
// the `adjustor{20}' vector deleting destructor thunk.
DebugSettings::DebugSettings() {}

} // namespace RBX
