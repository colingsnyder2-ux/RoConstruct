// =============================================================================
// AutoRecover_005ca170.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ca170.cpp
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

// INFERRED: no class header was available. The target is a compiler-generated
// adjustor thunk (this -= 16, then jump to the real vector deleting destructor).
// To make MSVC emit it, SoundServiceStatsItem needs a secondary polymorphic base
// at offset 16 whose virtual destructor it overrides. The layout below is a guess.

struct SoundStatsPrimaryBase {
    virtual ~SoundStatsPrimaryBase() {}
    int pad[3]; // INFERRED: fills the primary base to 16 bytes so the second base sits at +16
};

struct SoundStatsSecondaryBase {
    virtual ~SoundStatsSecondaryBase() {}
};

class SoundServiceStatsItem : public SoundStatsPrimaryBase, public SoundStatsSecondaryBase {
public:
    SoundServiceStatsItem();
    virtual ~SoundServiceStatsItem();
    int value; // INFERRED
};

// Out-of-line definitions force the vtable and the destructor thunks to be emitted.
SoundServiceStatsItem::SoundServiceStatsItem()
    : value(0)
{
}

SoundServiceStatsItem::~SoundServiceStatsItem()
{
}
