// 2008-06 native EnumDesc<T>::EnumDesc() for the seven enums the donor-free link found without a definition (the boot
// probe work/donorfree-route/make_stubs.py + boot.py hit them first): CRenderSettings AASamples 00447060, GraphicsMode
// 004471e0, FrameRateManagerMode 00447380, AntialiasingMode 00447500, BevelMode 00447680, ShadowMode 00447800, and
// SurfaceType 0064d750. Names and values are read from each body's EnumDescriptor ctor 0056c590 / addPair 0064d530 pushes
// (work/donorfree-route/enum_ctors.py lists every such body in the exe). SurfaceType ends with the legacy name "Bumps" -> 1
// (Name::declare 00553f90 then a map slot set to 1, i.e. nameToEnumLegacy). Flags line copied from ControllerEnums.cpp.
#include "CRenderSettings.h"
#include "util/SurfaceType.h"
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// 00447060
template <>
EnumDesc<CRenderSettings::AASamples>::EnumDesc() : EnumDescriptor("AASamples", typeid(CRenderSettings::AASamples))
{
	addPair(CRenderSettings::NONE, "None");
	addPair(CRenderSettings::AA4, "4");
	addPair(CRenderSettings::AA8, "8");
}

// 004471e0
template <>
EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc() : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
{
	addPair(CRenderSettings::AutoGraphicsMode, "Automatic");
	addPair(CRenderSettings::Direct3D11, "OpenGL stable");
	addPair(CRenderSettings::Direct3D9, "Direct3D experimental");
	addPair(CRenderSettings::OpenGL, "OpenGL experimental");
	addPair(CRenderSettings::NoGraphics, "No Graphics");
}

// 00447380
template <>
EnumDesc<CRenderSettings::FrameRateManagerMode>::EnumDesc() : EnumDescriptor("Framerate Manager", typeid(CRenderSettings::FrameRateManagerMode))
{
	addPair(CRenderSettings::FrameRateManagerAuto, "Automatic");
	addPair(CRenderSettings::FrameRateManagerOn, "On");
	addPair(CRenderSettings::FrameRateManagerOff, "Off");
}

// 00447500: Off is added before On.
template <>
EnumDesc<CRenderSettings::AntialiasingMode>::EnumDesc() : EnumDescriptor("Antialiasing", typeid(CRenderSettings::AntialiasingMode))
{
	addPair(CRenderSettings::AntialiasingAuto, "Automatic");
	addPair(CRenderSettings::AntialiasingOff, "Off");
	addPair(CRenderSettings::AntialiasingOn, "On");
}

// 00447680
template <>
EnumDesc<CRenderSettings::BevelMode>::EnumDesc() : EnumDescriptor("Bevels", typeid(CRenderSettings::BevelMode))
{
	addPair(CRenderSettings::BevelModeAuto, "Automatic");
	addPair(CRenderSettings::BevelModeOn, "On");
	addPair(CRenderSettings::BevelModeOff, "Off");
}

// 00447800
template <>
EnumDesc<CRenderSettings::ShadowMode>::EnumDesc() : EnumDescriptor("Shadow", typeid(CRenderSettings::ShadowMode))
{
	addPair(CRenderSettings::ShadowModeAuto, "Automatic");
	addPair(CRenderSettings::ShadowModeOn, "On");
	addPair(CRenderSettings::ShadowModeOff, "Off");
}

// 0064d750
template <>
EnumDesc<SurfaceType>::EnumDesc() : EnumDescriptor("SurfaceType", typeid(SurfaceType))
{
	addPair(NO_SURFACE, "Smooth");
	addPair(GLUE, "Glue");
	addPair(WELD, "Weld");
	addPair(STUDS, "Studs");
	addPair(INLET, "Inlet");
	addPair(SPAWN_deprecated, "Spawn");
	addPair(ROTATE, "Hinge");
	addPair(ROTATE_V, "Motor");
	addPair(ROTATE_P, "SteppingMotor");
	addLegacyName("Bumps", GLUE);
}

}
}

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
		// Batch 52: /I{headers}/variants/boost-function-pod-vtable on the flags line inlines function0::assign_to (has_empty_target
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
