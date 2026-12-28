#pragma once
// Exception reporting to the log and to the workspace ActiveX site (LogManager.cpp).
#include <wtypes.h>
#include <exception>
extern const CLSID workspaceSiteErrorContext;
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const std::exception& error);
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const char* message, HRESULT result);
void reportDocumentException(const std::exception& error);
