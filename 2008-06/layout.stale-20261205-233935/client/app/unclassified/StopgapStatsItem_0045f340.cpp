// =============================================================================
// StopgapStatsItem_0045f340.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/StopgapStatsItem_0045f340.cpp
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

#define Base Base_0045f340
#define StatsItem StatsItem_0045f340
struct Base {
    Base();
    ~Base();
};

struct StatsItem : Base {
    char padding[0x174];
    StatsItem(char* stats);
    StatsItem* addTime(const char*, void*);
    StatsItem* addCount(const char*, void*);
    StatsItem* addGroup(const char*);
};

extern char vt0, vt10, vt14, vt20, vt24, vt44, vt64, vt84, vta4, vtc4;
extern int aggregateChunkCount, aggregatedChunkCount, chunkCount;

StatsItem::StatsItem(char* stats)
{
    *(void**)((char*)this + 0x00) = &vt0;
    *(void**)((char*)this + 0x10) = &vt10;
    *(void**)((char*)this + 0x14) = &vt14;
    *(void**)((char*)this + 0x20) = &vt20;
    *(void**)((char*)this + 0x24) = &vt24;
    *(void**)((char*)this + 0x44) = &vt44;
    *(void**)((char*)this + 0x64) = &vt64;
    *(void**)((char*)this + 0x84) = &vt84;
    *(void**)((char*)this + 0xa4) = &vta4;
    *(void**)((char*)this + 0xc4) = &vtc4;
    *(char**)((char*)this + 0x170) = stats;

    addTime("2D CPU Render", stats);
    StatsItem* cpu = addTime("3D CPU Total", stats + 0x108);
    cpu->addTime("CPU Shadow", stats + 0x160);
    cpu->addTime("computeProxyArrays", stats + 0x1b8);
    cpu->addTime("Sort", stats + 0xb0);
    cpu->addCount("Proxy count", stats + 0x220);
    cpu = cpu->addCount("Total Triangles", stats + 0x228);
    cpu->addCount("Ambient + Unshadowed", stats + 0x234);
    cpu->addCount("Mark Shadows", stats + 0x22c);
    cpu->addCount("Shadowed Light", stats + 0x230);
    addTime("SwapBuffer", stats + 0x58);

    *(StatsItem**)((char*)this + 0x158) = addGroup("Aggregation");
    (*(StatsItem**)((char*)this + 0x158))->addCount("Total Chunks", &chunkCount);
    (*(StatsItem**)((char*)this + 0x158))->addCount("Aggregated Chunks", &aggregatedChunkCount);
    (*(StatsItem**)((char*)this + 0x158))->addCount("AggregateChunks", &aggregateChunkCount);

    StatsItem* memory = addGroup("Memory");
    *(StatsItem**)((char*)this + 0x15c) = memory->addGroup("Tex");
    *(StatsItem**)((char*)this + 0x160) = memory->addGroup("VAR");
    *(StatsItem**)((char*)this + 0x164) = memory->addGroup("Video");

    StatsItem* changes = addGroup("State Changes");
    *(StatsItem**)((char*)this + 0x168) = changes->addGroup("Major");
    *(StatsItem**)((char*)this + 0x16c) = changes->addGroup("Minor");
}
