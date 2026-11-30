// =============================================================================
// AutoRecover_00501590.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00501590.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>
#include <G3D/RegistryUtil.h>

namespace RBX { namespace Render {

static __declspec(noinline) std::string getCPUMake()
{
	std::string cpuName;
	if (G3D::RegistryUtil::readString(
		"HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString",
		cpuName))
	{
		return cpuName;
	}
	else
	{
		// INFERRED: fallback literal at 0x819e10 is not shown in the disassembly; "Unknown" is a guess.
		return "Unknown";
	}
}

} }

// INFERRED: thin caller so MSVC compiles static getCPUMake with internal-linkage IPA matching RenderSpecData.cpp.
std::string Local_00501590_keep()
{
	return RBX::Render::getCPUMake();
}
