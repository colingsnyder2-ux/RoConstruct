// =============================================================================
// Lighting__LightingRecovery_005e22c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Lighting__LightingRecovery_005e22c0.cpp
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

#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Sky.h"
#include "util/RunStateOwner.h"

namespace RBX
{
	// INFERRED: descriptor names and the "Appearance" category follow the donor Lighting pattern; the binary's
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftTop(
		"ColorShift_Top",
		"Appearance",
		&Lighting::getColorShiftTop,
		&Lighting::setColorShiftTop,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftBottom(
		"ColorShift_Bottom",
		"Appearance",
		&Lighting::getColorShiftBottom,
		&Lighting::setColorShiftBottom,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_Ambient(
		"Ambient",
		"Appearance",
		&Lighting::getAmbient,
		&Lighting::setAmbient,
		Reflection::PropertyDescriptor::STANDARD);

	void Lighting::setColorShiftTop(G3D::Color3 value)
	{
		if (value != colorShiftTop)
		{
			colorShiftTop = value;

			raisePropertyChanged(desc_ColorShiftTop);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::setColorShiftBottom(G3D::Color3 value)
	{
		if (value != colorShiftBottom)
		{
			colorShiftBottom = value;

			raisePropertyChanged(desc_ColorShiftBottom);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::setAmbient(G3D::Color3 value)
	{
		if (value != ambient)
		{
			ambient = value;

			raisePropertyChanged(desc_Ambient);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}
}
