// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include "CWorkspace.h"

typedef HRESULT (WINAPI *WorkspaceFactory)(ATL::CComObject<CWorkspace>**);
WorkspaceFactory nativeWorkspaceFactory = &ATL::CComObject<CWorkspace>::CreateInstance;

HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown*)
{
	return ATL::CComObject<CWorkspace>::CreateInstance(result);
}
