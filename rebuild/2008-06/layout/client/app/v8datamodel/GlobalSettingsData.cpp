// =============================================================================
// GlobalSettingsData.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GlobalSettingsData.cpp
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

namespace RBX
{
	bool distributedPhysics = false;      // 00974e61 (.bss)
	bool throttleAt30Fps = true;          // 00946790 (.data, initial 1)
	double profilerBucketTimeSpan = 0.01; // 0094f638 (.data)
	double profilerWindow = 3.0;          // 0094f640 (.data)
	long instanceCount = 0;               // 0096df94 (.bss)
	bool shadowsEnabled = false;          // 0096de64 (.bss; INFERRED name, ViewBase2008.h)
	int spatialHashLevels = 4;            // 009625a8 (.data, initial 4; INFERRED name, SpatialHash2008.h)
	int renderMode = 0;                   // INFERRED: address unknown, zero-initialised

	namespace HUMAN
	{
		float freefallYawLimitGain = 120000.0f; // 00962aa8 (.data; analog name, HumanoidStates2.cpp)
	}

	namespace ViewNew
	{
		bool useBevels = true;      // 009413c0 (.data, initial 1)
		bool buildingBevel = false; // 0097275c (.bss)
		float currentBevel = 0.0f;  // 00972758 (.bss)
	}

	namespace RenderNew
	{
		bool shadeGroupCreated = false; // INFERRED: address unknown, zero-initialised
	}
}
