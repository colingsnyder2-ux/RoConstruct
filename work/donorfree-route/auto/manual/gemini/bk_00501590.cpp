// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <G3D/RegistryUtil.h>

namespace RBX { namespace Render {

std::string getCPUMake()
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
