// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// PARKED: 90.16; original loads return-slot ptr into esi at entry (ours after first dtor); same as 00430bf0; flags/return forms tried
// 00501590 RBX::Render::getCPUMake hand-written unit (body from AppUnit500Profiler.cpp, own includes)
#include <string>
#include <G3D/RegistryUtil.h>
#include <windows.h>

namespace RBX { namespace Render {
std::string getCPUMake()
{
	std::string cpu_name;
	bool ok = G3D::RegistryUtil::readString("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString", cpu_name);
	if (ok) return cpu_name;
	return "?";
}
} }
