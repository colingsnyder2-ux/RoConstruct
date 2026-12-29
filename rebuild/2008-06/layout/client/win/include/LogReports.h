// LogReports.h
// Declares COM/workspace error reporting and site-validation helpers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <wtypes.h>
#include <exception>
extern const CLSID workspaceSiteErrorContext;
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const std::exception& error);
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const char* message, HRESULT result);
void reportDocumentException(const std::exception& error);

HRESULT validateWorkspaceSiteUrl(const wchar_t* url);
HRESULT validateWorkspaceSiteZone(const wchar_t* url, DWORD zone);
void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line);
