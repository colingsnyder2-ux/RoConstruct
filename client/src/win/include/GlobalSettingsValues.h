// GlobalSettingsValues.h
// Declares process-wide physics, profiling, and rendering setting flags.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
namespace RBX
{
	extern bool distributedPhysics;
	extern bool throttleAt30Fps;
	extern double profilerBucketTimeSpan;
	extern double profilerWindow;
	extern long instanceCount;
	extern bool shadowsEnabled; // INFERRED name
	extern int renderMode; // INFERRED name
	namespace ViewNew
	{
		extern bool useBevels;
		extern bool buildingBevel; // INFERRED name
		extern float currentBevel; // INFERRED name
	}
	namespace RenderNew
	{
		extern bool shadeGroupCreated; // INFERRED name
	}
}
