// =============================================================================
// DebugSettings__DebugSettingsProfiler.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DebugSettings__DebugSettingsProfiler.cpp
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

#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Workspace.h"
#include <algorithm>

namespace RBX
{
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords;      // 009746a8
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle;        // 009746fc
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics;   // 009745f8

	// INFERRED: process-wide settings read by these accessors; no header declares them and their owners are unnamed.
	extern bool distributedPhysics;
	extern bool throttleAt30Fps;
	extern double profilerWindow;
	extern double profilerBucketTimeSpan;

	double DebugSettings::getProfilerWindow() const
	{
		return profilerWindow;
	}

	double DebugSettings::getProfilerBucketTimeSpan() const
	{
		return profilerBucketTimeSpan;
	}

	bool DebugSettings::getDistributedPhysics() const
	{
		return distributedPhysics;
	}

	bool DebugSettings::get30FpsThrottle() const
	{
		return throttleAt30Fps;
	}

	void DebugSettings::setProfilerWindow(double value)
	{
		profilerWindow = std::max(value, 0.001);
	}

	void DebugSettings::setProfilerBucketTimeSpan(double value)
	{
		profilerBucketTimeSpan = std::max(value, 0.001);
	}

	void DebugSettings::setShowWorldCoordinateFrames(bool value)
	{
		if (value != Workspace::showWorldCoord)
		{
			Workspace::showWorldCoord = value;
			raisePropertyChanged(prop_ShowWorldCoords);
		}
	}

	void DebugSettings::setDistributedPhysics(bool value)
	{
		if (value != distributedPhysics)
		{
			distributedPhysics = value;
			raisePropertyChanged(prop_DistributedPhysics);
		}
	}

	void DebugSettings::set30FpsThrottle(bool value)
	{
		if (value != throttleAt30Fps)
		{
			throttleAt30Fps = value;
			raisePropertyChanged(prop_30FpsThrottle);
		}
	}
}
