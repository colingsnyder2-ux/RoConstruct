#pragma once
// Site URL and security-zone checks of the workspace control (Workspace.cpp).
#include <wtypes.h>
HRESULT validateWorkspaceSiteUrl(const wchar_t* url);
HRESULT validateWorkspaceSiteZone(const wchar_t* url, DWORD zone);
void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line);
