// =============================================================================
// machinery__EnumDescCtors2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/templates/machinery__EnumDescCtors2008.cpp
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

#include "CRenderSettings.h"
#include "util/SurfaceType.h"
#include "reflection/enumconverter.h"

namespace RBX
{
namespace Reflection
{

template <>
EnumDesc<CRenderSettings::AASamples>::EnumDesc() : EnumDescriptor("AASamples", typeid(CRenderSettings::AASamples))
{
	addPair(CRenderSettings::NONE, "None");
	addPair(CRenderSettings::AA4, "4");
	addPair(CRenderSettings::AA8, "8");
}

template <>
EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc() : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
{
	addPair(CRenderSettings::AutoGraphicsMode, "Automatic");
	addPair(CRenderSettings::Direct3D11, "OpenGL stable");
	addPair(CRenderSettings::Direct3D9, "Direct3D experimental");
	addPair(CRenderSettings::OpenGL, "OpenGL experimental");
	addPair(CRenderSettings::NoGraphics, "No Graphics");
}

template <>
EnumDesc<CRenderSettings::FrameRateManagerMode>::EnumDesc() : EnumDescriptor("Framerate Manager", typeid(CRenderSettings::FrameRateManagerMode))
{
	addPair(CRenderSettings::FrameRateManagerAuto, "Automatic");
	addPair(CRenderSettings::FrameRateManagerOn, "On");
	addPair(CRenderSettings::FrameRateManagerOff, "Off");
}

template <>
EnumDesc<CRenderSettings::AntialiasingMode>::EnumDesc() : EnumDescriptor("Antialiasing", typeid(CRenderSettings::AntialiasingMode))
{
	addPair(CRenderSettings::AntialiasingAuto, "Automatic");
	addPair(CRenderSettings::AntialiasingOff, "Off");
	addPair(CRenderSettings::AntialiasingOn, "On");
}

template <>
EnumDesc<CRenderSettings::BevelMode>::EnumDesc() : EnumDescriptor("Bevels", typeid(CRenderSettings::BevelMode))
{
	addPair(CRenderSettings::BevelModeAuto, "Automatic");
	addPair(CRenderSettings::BevelModeOn, "On");
	addPair(CRenderSettings::BevelModeOff, "Off");
}

template <>
EnumDesc<CRenderSettings::ShadowMode>::EnumDesc() : EnumDescriptor("Shadow", typeid(CRenderSettings::ShadowMode))
{
	addPair(CRenderSettings::ShadowModeAuto, "Automatic");
	addPair(CRenderSettings::ShadowModeOn, "On");
	addPair(CRenderSettings::ShadowModeOff, "Off");
}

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
