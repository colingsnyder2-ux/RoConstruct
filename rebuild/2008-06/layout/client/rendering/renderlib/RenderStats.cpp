// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/RenderStats.h"
#include "v8datamodel/Stats.h"
#include <G3D/Stopwatch.h>

RenderStats::RenderStats()
{
}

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

int RenderStats::chunkCount = 0;
int RenderStats::aggregatedChunkCount = 0;
int RenderStats::aggregateChunkCount = 0;
