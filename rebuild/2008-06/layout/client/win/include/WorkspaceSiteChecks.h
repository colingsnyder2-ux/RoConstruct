// WorkspaceSiteChecks.h
// Shared declarations of WorkspaceSiteChecks.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <wtypes.h>
HRESULT validateWorkspaceSiteUrl(const wchar_t* url);
HRESULT validateWorkspaceSiteZone(const wchar_t* url, DWORD zone);
void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line);
