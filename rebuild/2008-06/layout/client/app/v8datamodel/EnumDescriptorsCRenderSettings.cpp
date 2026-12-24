// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 004471e0, FrameRateManagerMode 00447380, AntialiasingMode 00447500, BevelMode 00447680, ShadowMode 00447800, and
// SurfaceType 0064d750. Names and values are read from each body's EnumDescriptor ctor 0056c590 / addPair 0064d530 pushes
// (Name::declare 00553f90 then a map slot set to 1, i.e. nameToEnumLegacy). Flags line copied from ControllerEnums.cpp.
#include "CRenderSettings.h"
#include "util/SurfaceType.h"
#include "reflection/enumconverter.h"
#include "RenderStatsItem2008/RenderStatsItem2008.h"
#include <GLG3D/Texture.h>
#include <GLG3D/VARArea.h>
#include <GLG3D/DXCaps.h>

namespace RBX
{
	namespace Reflection
	{
		// 00447060
		template<>
		EnumDesc<CRenderSettings::AASamples>::EnumDesc()
		    : EnumDescriptor("AASamples", typeid(CRenderSettings::AASamples))
		{
			addPair(CRenderSettings::NONE, "None");
			addPair(CRenderSettings::AA4, "4");
			addPair(CRenderSettings::AA8, "8");
		}

		// 004471e0
		template<>
		EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc()
		    : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
		{
			addPair(CRenderSettings::AutoGraphicsMode, "Automatic");
			addPair(CRenderSettings::Direct3D11, "OpenGL stable");
			addPair(CRenderSettings::Direct3D9, "Direct3D experimental");
			addPair(CRenderSettings::OpenGL, "OpenGL experimental");
			addPair(CRenderSettings::NoGraphics, "No Graphics");
		}

		// 00447380
		template<>
		EnumDesc<CRenderSettings::FrameRateManagerMode>::EnumDesc()
		    : EnumDescriptor("Framerate Manager", typeid(CRenderSettings::FrameRateManagerMode))
		{
			addPair(CRenderSettings::FrameRateManagerAuto, "Automatic");
			addPair(CRenderSettings::FrameRateManagerOn, "On");
			addPair(CRenderSettings::FrameRateManagerOff, "Off");
		}

		// 00447500: Off is added before On.
		template<>
		EnumDesc<CRenderSettings::AntialiasingMode>::EnumDesc()
		    : EnumDescriptor("Antialiasing", typeid(CRenderSettings::AntialiasingMode))
		{
			addPair(CRenderSettings::AntialiasingAuto, "Automatic");
			addPair(CRenderSettings::AntialiasingOff, "Off");
			addPair(CRenderSettings::AntialiasingOn, "On");
		}

		// 00447680
		template<>
		EnumDesc<CRenderSettings::BevelMode>::EnumDesc() : EnumDescriptor("Bevels", typeid(CRenderSettings::BevelMode))
		{
			addPair(CRenderSettings::BevelModeAuto, "Automatic");
			addPair(CRenderSettings::BevelModeOn, "On");
			addPair(CRenderSettings::BevelModeOff, "Off");
		}

		// 00447800
		template<>
		EnumDesc<CRenderSettings::ShadowMode>::EnumDesc()
		    : EnumDescriptor("Shadow", typeid(CRenderSettings::ShadowMode))
		{
			addPair(CRenderSettings::ShadowModeAuto, "Automatic");
			addPair(CRenderSettings::ShadowModeOn, "On");
			addPair(CRenderSettings::ShadowModeOff, "Off");
		}

		// 0064d750
		template<>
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

// Without the RenderStatsItem constructor (it needs CRobloxWnd::RenderStatsItem in CRobloxView.h) the bound-item
// instances it uses are requested explicitly; in the pending build they are implicit instances of the constructor's
// createBoundChildItem<G3D::Stopwatch> / <int> calls.
namespace RBX
{
	namespace Stats
	{
		template class TypedStatsItem<G3D::Stopwatch>; // vtable 0081a08c, ctor 0045ecc0, update 0045ee30
		template class TypedStatsItem<int>;            // vtable 0081a154, ctor 0045eef0, update 0045eff0
		template Item* Item::createBoundChildItem<G3D::Stopwatch>(const char*, const G3D::Stopwatch&); // 0045f120
		template Item* Item::createBoundChildItem<int>(const char*, const int&);                       // 0045f230
	}

	template boost::shared_ptr<Stats::TypedStatsItem<G3D::Stopwatch> > Creatable<Instance>::create<
	    Stats::TypedStatsItem<G3D::Stopwatch>, const G3D::Stopwatch*>(const G3D::Stopwatch*); // 0045f020
	template boost::shared_ptr<Stats::TypedStatsItem<int> > Creatable<Instance>::create<Stats::TypedStatsItem<int>,
	    const int*>(const int*); // 0045f0a0
}

template class boost::_bi::list1<boost::_bi::value<G3D::Stopwatch const*> >;
template class boost::_bi::list1<boost::_bi::value<int const*> >;
template class boost::_bi::value<G3D::Stopwatch const*>;
template class boost::_bi::value<int const*>;
template class boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> >;
template class boost::function0<int, std::allocator<boost::function_base> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<int> >;
