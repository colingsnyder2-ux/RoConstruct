// =============================================================================
// RenderStats.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/RenderStats.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/RenderStats.h"
#include "v8datamodel/Stats.h"
#include <G3D/Stopwatch.h>

RenderStats::RenderStats()
{
}

// ---- merged from RenderStats_createChildItems.cpp ----
extern "C" {
void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg);
}

#define F(o) (*(void**)((char*)self + (o)))
#define VT(o, a) (*(unsigned*)((char*)self + (o)) = (a))

void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg)
{
    fn_0045ebe0(self, 0);
    VT(0x00, 0x81a32c);
    VT(0x10, 0x81a31c);
    VT(0x14, 0x81a314);
    VT(0x20, 0x81a30c);
    VT(0x24, 0x81a2fc);
    VT(0x44, 0x81a2ec);
    VT(0x64, 0x81a2dc);
    VT(0x84, 0x81a2cc);
    VT(0xa4, 0x81a2bc);
    VT(0xc4, 0x81a2ac);
    F(0x170) = arg;

    ((RBX::Stats::Item*)self)->createBoundChildItem("2D CPU Render", *(const G3D::Stopwatch*)(arg));
    void* t = ((RBX::Stats::Item*)self)->createBoundChildItem("3D CPU Total", *(const G3D::Stopwatch*)(arg + 0x108));
    t = ((RBX::Stats::Item*)t)->createBoundChildItem("CPU Shadow", *(const G3D::Stopwatch*)(arg + 0x160));
    ((RBX::Stats::Item*)t)->createBoundChildItem("computeProxyArrays", *(const G3D::Stopwatch*)(arg + 0x1b8));
    ((RBX::Stats::Item*)t)->createBoundChildItem("Sort", *(const G3D::Stopwatch*)(arg + 0xb0));
    ((RBX::Stats::Item*)t)->createBoundChildItem("Proxy count", *(const int*)(arg + 0x220));
    t = ((RBX::Stats::Item*)t)->createBoundChildItem("Total Triangles", *(const int*)(arg + 0x228));
    ((RBX::Stats::Item*)t)->createBoundChildItem("Ambient + Unshadowed", *(const int*)(arg + 0x234));
    ((RBX::Stats::Item*)t)->createBoundChildItem("Mark Shadows", *(const int*)(arg + 0x22c));
    ((RBX::Stats::Item*)t)->createBoundChildItem("Shadowed Light", *(const int*)(arg + 0x230));
    ((RBX::Stats::Item*)self)->createBoundChildItem("SwapBuffer", *(const G3D::Stopwatch*)(arg + 0x58));

    void* agg = ((RBX::Stats::Item*)self)->createChildItem("Aggregation");
    F(0x158) = agg;
    ((RBX::Stats::Item*)agg)->createBoundChildItem("Total Chunks", *(const int*)((void*)0x97288c));
    ((RBX::Stats::Item*)(F(0x158)))->createBoundChildItem("Aggregated Chunks", *(const int*)((void*)0x972890));
    ((RBX::Stats::Item*)(F(0x158)))->createBoundChildItem("AggregateChunks", *(const int*)((void*)0x972894));

    void* mem = ((RBX::Stats::Item*)self)->createChildItem("Memory");
    F(0x15c) = ((RBX::Stats::Item*)mem)->createChildItem("Tex");
    F(0x160) = ((RBX::Stats::Item*)mem)->createChildItem("VAR");
    F(0x164) = ((RBX::Stats::Item*)mem)->createChildItem("Video");

    void* sc = ((RBX::Stats::Item*)self)->createChildItem("State Changes");
    F(0x168) = ((RBX::Stats::Item*)sc)->createChildItem("Major");
    F(0x16c) = ((RBX::Stats::Item*)sc)->createChildItem("Minor");
    return self;
}
