// =============================================================================
// TemplatesMiscC.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/templates/TemplatesMiscC.cpp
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

// 2008-06 native CRobloxWnd::RenderStatsItem unit (inactive): the render statistics item that CRobloxWnd
// (0045f7b0) parents under the Stats service, and the Stats::TypedStatsItem<G3D::Stopwatch> / <int> template
// instances its constructor binds (original COMDATs 0045c250..0045f730 in the CRobloxWnd unit). Evidence in
// native-headers/RenderStatsItem2008/RenderStatsItem2008.h. Verified by tests/record_native_render_stats_item2008.py.
#include "RenderStatsItem2008/RenderStatsItem2008.h"
#include <GLG3D/Texture.h>
#include <GLG3D/VARArea.h>
#include <GLG3D/DXCaps.h>

#ifndef NATIVE_RENDERSTATSITEM_PENDING
// Without the RenderStatsItem constructor (it needs CRobloxWnd::RenderStatsItem in CRobloxView.h) the bound-item
// instances it uses are requested explicitly; in the pending build they are implicit instances of the constructor's
// createBoundChildItem<G3D::Stopwatch> / <int> calls.
namespace RBX
{
	namespace Stats
	{
		// Batch 52: /I{headers}/boost-function-pod-vtable on the flags line inlines function0::assign_to (has_empty_target
		// 0060a2f0, stored vtable 00819ce4 at +0x158), so both 194 B constructors are now byte-identical to 0045ecc0 /
		// 0045eef0 (relocs masked; no exact lost). They stay unbound: twin bodies with placeholder registry names.
		template class TypedStatsItem<G3D::Stopwatch>; // vtable 0081a08c, ctor 0045ecc0, update 0045ee30
		template class TypedStatsItem<int>;            // vtable 0081a154, ctor 0045eef0, update 0045eff0
		template Item* Item::createBoundChildItem<G3D::Stopwatch>(const char*, const G3D::Stopwatch&); // 0045f120
		template Item* Item::createBoundChildItem<int>(const char*, const int&);                       // 0045f230
	}
	template boost::shared_ptr<Stats::TypedStatsItem<G3D::Stopwatch> >
		Creatable<Instance>::create<Stats::TypedStatsItem<G3D::Stopwatch>, const G3D::Stopwatch*>(const G3D::Stopwatch*); // 0045f020
	template boost::shared_ptr<Stats::TypedStatsItem<int> >
		Creatable<Instance>::create<Stats::TypedStatsItem<int>, const int*>(const int*);                                     // 0045f0a0
}
#else

CRobloxWnd::RenderStatsItem::RenderStatsItem(RenderStats* renderStats)
	: renderStats(renderStats)
{
	createBoundChildItem("2D CPU Render", renderStats->render2D);
	Item* cpu = createBoundChildItem("3D CPU Total", renderStats->cpuRenderTotal);
	cpu->createBoundChildItem("CPU Shadow", renderStats->cpuShadow);
	cpu->createBoundChildItem("computeProxyArrays", renderStats->computeProxyArrays);
	cpu->createBoundChildItem("Sort", renderStats->sort);
	cpu->createBoundChildItem("Proxy count", renderStats->diffuseProxyCount);
	Item* triangles = cpu->createBoundChildItem("Total Triangles", renderStats->totalTriangles);
	triangles->createBoundChildItem("Ambient + Unshadowed", renderStats->unshadowedTriangles);
	triangles->createBoundChildItem("Mark Shadows", renderStats->markShadowsTriangles);
	triangles->createBoundChildItem("Shadowed Light", renderStats->shadowedLightTriangles);
	createBoundChildItem("SwapBuffer", renderStats->swapBuffer);

	aggregation = createChildItem("Aggregation");
	aggregation->createBoundChildItem("Total Chunks", RenderStats::chunkCount);
	aggregation->createBoundChildItem("Aggregated Chunks", RenderStats::aggregatedChunkCount);
	aggregation->createBoundChildItem("AggregateChunks", RenderStats::aggregateChunkCount);

	Item* memory = createChildItem("Memory");
	textureMemory = memory->createChildItem("Tex");
	varMemory = memory->createChildItem("VAR");
	videoMemory = memory->createChildItem("Video");

	Item* changes = createChildItem("State Changes");
	majorChanges = changes->createChildItem("Major");
	minorChanges = changes->createChildItem("Minor");
}

// 0045f570 (slot 16). Measured (batch 29) against a scratch CRobloxView.h copy carrying `class RenderStatsItem;` in
// CRobloxWnd: byte-identical (relocs masked) with /fp:fast (line 1; without it the float ratio is spilled to memory
// and 1.0f / 100.0f become double constants, 452 vs 423 B); the constructor 0045f340 and create<> 0045f730 are
// identical in the same build.
void CRobloxWnd::RenderStatsItem::update()
{
	int chunks = RenderStats::chunkCount;
	if (chunks == 0)
	{
		aggregation->setValue(0, "n/a");
	}
	else if (RenderStats::aggregateChunkCount == 0)
	{
		aggregation->formatValue(0, "%.0f%%, %.2g", 0.0, 1.0);
	}
	else
	{
		float before = chunks;
		float after = RenderStats::aggregateChunkCount - RenderStats::aggregatedChunkCount + chunks;
		float ratio = (before - after) / (before - 1.0f);
		aggregation->formatValue(ratio, "%.0f%%, %.2g", 100.0f * ratio, before / after);
	}

	majorChanges->formatValue(renderStats->majorGLStateChanges, "%d/%d", renderStats->majorGLStateChanges, renderStats->majorStateChanges);
	minorChanges->formatValue(renderStats->minorGLStateChanges, "%d/%d", renderStats->minorGLStateChanges, renderStats->minorStateChanges);

	textureMemory->formatMem(G3D::Texture::sizeOfAllTexturesInMemory());
	varMemory->formatMem(G3D::VARArea::sizeOfAllVARAreasInMemory());
	videoMemory->formatMem(G3D::DXCaps::videoMemorySize());
}

// Creatable<Instance>::create<RenderStatsItem> 0045f730: in the original an implicit instance of the call in
// CRobloxWnd 0045faf8 (maintainer-owned unit), requested explicitly here.
template boost::shared_ptr<CRobloxWnd::RenderStatsItem>
	RBX::Creatable<RBX::Instance>::create<CRobloxWnd::RenderStatsItem, RenderStats*>(RenderStats*);

#endif

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::_bi::list1<boost::_bi::value<G3D::Stopwatch const *> >;
template class boost::_bi::list1<boost::_bi::value<int const *> >;
template class boost::_bi::value<G3D::Stopwatch const *>;
template class boost::_bi::value<int const *>;
template class boost::function0<G3D::Stopwatch,std::allocator<boost::function_base> >;
template class boost::function0<int,std::allocator<boost::function_base> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<int> >;

// INFERRED: no class headers were provided, so the layout is reconstructed from the disassembly offsets.
// Unwind state numbers and exact byte output have not been checked against the original.

struct type_info;

struct GraphicsModeDesc {
    void* vtbl;          // 0x00 (set after the EnumDescriptor base ctor)
    char  base[0x2c];    // EnumDescriptor base remainder
    char  mapA[0x20];    // 0x30 std::map-like tree
    char  mapB[0x20];    // 0x50 std::map-like tree
    char  lists[5][0x18];// 0x70, 0x88, 0xa0, 0xb8, 0xd0
};

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const type_info* ti);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" char g_00815ed4[];     // vtable
extern "C" const type_info g_00931434; // INFERRED: typeid(GraphicsMode)

// INFERRED: 5 small list-like members, each with a 4-byte sentinel node pointing back at the owner
static inline void initList(char* p)
{
    int* node = (int*)fn_006a0920(4);
    int* head;
    if (node != 0) {
        *node = (int)p;
        head = node;
    } else {
        head = 0;
    }
    int* L = (int*)p;
    L[0]  = (int)head;
    L[3]  = 0;
    L[4]  = 0;
    L[5]  = 0;
}

extern "C" GraphicsModeDesc* __fastcall fn_004471e0(GraphicsModeDesc* self, int unusedEdx)
{
    char t1, t2;
    fn_0056c590(self, 0, "GraphicsMode", &g_00931434);
    self->vtbl = g_00815ed4;
    fn_00446110(self->mapA, 0, &t2, &t1);
    fn_00446110(self->mapB, 0, &t2, &t1);
    for (int i = 0; i < 5; ++i)
        initList(self->lists[i]);
    fn_0064d530(self, 0, 1, "Automatic");
    fn_0064d530(self, 0, 2, "OpenGL stable");
    fn_0064d530(self, 0, 3, "Direct3D experimental");
    fn_0064d530(self, 0, 4, "OpenGL experimental");
    fn_0064d530(self, 0, 5, "No Graphics");
    return self;
}
