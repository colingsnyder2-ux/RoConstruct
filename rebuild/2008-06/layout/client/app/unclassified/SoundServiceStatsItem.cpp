// =============================================================================
// AutoRecover_0045f720.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045f720.cpp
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

// INFERRED: no class headers were provided. The target is a compiler-generated
// vector-deleting-destructor adjustor thunk (this -= 20; jmp real dtor).
// It has no source-level name, so I reproduce the class layout that makes MSVC
// emit it: a primary base of 20 bytes, and a second base at offset 20 that
// declares the virtual destructor, overridden by SoundServiceStatsItem.

struct StatsItemPrimaryBase {
    virtual void primaryVirtual();
    int pad[4];                      // vptr (4) + 16 = 20 bytes
};

struct StatsItemSecondBase {         // lives at offset 20
    virtual ~StatsItemSecondBase();
    int value;
};

struct SoundServiceStatsItem : public StatsItemPrimaryBase, public StatsItemSecondBase {
    SoundServiceStatsItem();
    virtual ~SoundServiceStatsItem();
    virtual void primaryVirtual();
    int extra;
};

void StatsItemPrimaryBase::primaryVirtual() {}
StatsItemSecondBase::~StatsItemSecondBase() {}
SoundServiceStatsItem::SoundServiceStatsItem() : extra(0) {}
SoundServiceStatsItem::~SoundServiceStatsItem() {}
void SoundServiceStatsItem::primaryVirtual() {}

// Forces the vftable for the second base, and with it the
// `vector deleting destructor'`adjustor{20}' thunk, to be emitted.
SoundServiceStatsItem* createSoundServiceStatsItem()
{
    return new SoundServiceStatsItem();
}
