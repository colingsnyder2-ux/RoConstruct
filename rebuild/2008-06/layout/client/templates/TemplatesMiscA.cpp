// =============================================================================
// TemplatesMiscA.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/templates/TemplatesMiscA.cpp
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

// Derived std::logic_error-style exception ctor: base ctor, then store derived vtable.
struct LogicErrorDerived;

// std::logic_error::logic_error(const std::string&), __thiscall, 1 stack arg
extern "C" LogicErrorDerived* __fastcall fn_00402420(LogicErrorDerived* self, int unusedEdx, const void* msg);

// INFERRED: vtable of the derived exception class (unknown global, address-named)
extern "C" char g_0080b128[];

extern "C" LogicErrorDerived* __fastcall fn_004024a0(LogicErrorDerived* self, int unusedEdx, const void* msg)
{
    fn_00402420(self, 0, msg);
    *(const void**)self = g_0080b128;
    return self;
}
