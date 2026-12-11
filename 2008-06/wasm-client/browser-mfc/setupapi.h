#pragma once
#include "atlbase.h"
// SetupAPI device enumeration used by DebugSettings::gfxcard 005634b0. No device tree in the browser:
// BrowserMfcCompat.cpp returns INVALID_HANDLE_VALUE / FALSE (the API failure results).
typedef void* HDEVINFO;
struct SP_CLASSIMAGELIST_DATA { DWORD cbSize; void* ImageList; ULONG_PTR Reserved; };
struct SP_DEVINFO_DATA { DWORD cbSize; GUID ClassGuid; DWORD DevInst; ULONG_PTR Reserved; };
#define DIGCF_PRESENT 0x00000002
#define DIGCF_ALLCLASSES 0x00000004
#define DIGCF_PROFILE 0x00000008
#define SPDRP_DEVICEDESC 0x00000000
#define SPDRP_CLASS 0x00000007
#define SPDRP_DRIVER 0x00000009
#define SPDRP_FRIENDLYNAME 0x0000000C
HDEVINFO SetupDiGetClassDevsA(const GUID* classGuid, LPCSTR enumerator, HWND parent, DWORD flags);
BOOL SetupDiEnumDeviceInfo(HDEVINFO devices, DWORD index, SP_DEVINFO_DATA* data);
BOOL SetupDiGetDeviceRegistryPropertyA(HDEVINFO devices, SP_DEVINFO_DATA* data, DWORD property, DWORD* type, PBYTE buffer, DWORD size, DWORD* required);
BOOL SetupDiGetClassImageList(SP_CLASSIMAGELIST_DATA* data);
BOOL SetupDiDestroyClassImageList(SP_CLASSIMAGELIST_DATA* data);
BOOL SetupDiGetClassImageIndex(SP_CLASSIMAGELIST_DATA* data, const GUID* classGuid, int* index);
BOOL SetupDiGetClassDescriptionA(const GUID* classGuid, CHAR* description, DWORD size, DWORD* required);
