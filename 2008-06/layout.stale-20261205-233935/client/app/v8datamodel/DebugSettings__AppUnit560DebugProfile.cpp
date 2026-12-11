// =============================================================================
// DebugSettings__AppUnit560DebugProfile.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DebugSettings__AppUnit560DebugProfile.cpp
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
#include "AppUnit500/RenderSpecData.h"
#include <G3D/RegistryUtil.h>
#include <G3D/format.h>
#include <windows.h>
#include <setupapi.h>
#include <cstring>
namespace RBX
{
std::string DebugSettings::gfxcard() const     // 005634b0
	{
		DISPLAY_DEVICEA display;
		memset(&display, 0, sizeof(display));
		display.cb = sizeof(display);
		EnumDisplayDevicesA(NULL, 0, &display, 0);
		SP_CLASSIMAGELIST_DATA images;
		memset(&images, 0, sizeof(images));
		SetupDiDestroyClassImageList(&images);
		images = SP_CLASSIMAGELIST_DATA();
		images.cbSize = sizeof(images);
		SetupDiGetClassImageList(&images);
		SP_DEVINFO_DATA device = {0};
		char name[64] = {0};
		HDEVINFO devices = SetupDiGetClassDevsA(NULL, NULL, NULL, DIGCF_PROFILE | DIGCF_ALLCLASSES | DIGCF_PRESENT);
		if (devices == INVALID_HANDLE_VALUE)
			return "";
		short index = 0;
		device.cbSize = sizeof(device);
		while (SetupDiEnumDeviceInfo(devices, index, &device))
		{
			char className[MAX_PATH] = "";
			int imageIndex = 0;
			DWORD required;
			if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_CLASS, NULL, reinterpret_cast<PBYTE>(className), MAX_PATH - 1, NULL)
				&& SetupDiGetClassImageIndex(&images, &device.ClassGuid, &imageIndex)
				&& SetupDiGetClassDescriptionA(&device.ClassGuid, className, MAX_PATH, &required))
			{
				if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_FRIENDLYNAME, NULL, reinterpret_cast<PBYTE>(name), 63, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
				else if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_DEVICEDESC, NULL, reinterpret_cast<PBYTE>(name), 63, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
			}
			++index;
		}
		std::string driverKey("unknown");
		char driver[64] = {0};
		device.cbSize = sizeof(device);
		if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_DRIVER, NULL, reinterpret_cast<PBYTE>(driver), 63, NULL))
			driverKey = driver;
		std::string version("?");
		G3D::RegistryUtil::readString(
			"HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Class\\" + driverKey + "\\DriverVersion",
			version);
		return std::string(display.DeviceString) + " drv=" + version;
	}
}

namespace RBX
{
std::string DebugSettings::systemProductName() const // 00563370
	{
		std::string name;
		if (G3D::RegistryUtil::readString("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS\\SystemProductName", name))
			return name;
		else
			return "?";
	}
}

namespace RBX
{
int DebugSettings::osPlatformId() const        // 00563330
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return osvi.dwPlatformId;
	}
}

namespace RBX
{
std::string DebugSettings::osVer() const       // 005632c0
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return G3D::format("%d.%d.%d.%d", osvi.dwOSVersionInfoSize, osvi.dwMajorVersion, osvi.dwMinorVersion, osvi.dwBuildNumber);
	}
}
