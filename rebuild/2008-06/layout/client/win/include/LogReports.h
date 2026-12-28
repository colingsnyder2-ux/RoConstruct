// LogReports.h
// Shared declarations of LogReports.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <wtypes.h>
#include <exception>
extern const CLSID workspaceSiteErrorContext;
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const std::exception& error);
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const char* message, HRESULT result);
void reportDocumentException(const std::exception& error);
