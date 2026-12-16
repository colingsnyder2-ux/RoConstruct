// Native ATL CWorkspace factory instantiation: 00450370 and 00401910.
#include <afxwin.h>
#include "CWorkspace.h"

typedef HRESULT (WINAPI *WorkspaceFactory)(ATL::CComObject<CWorkspace>**);
WorkspaceFactory nativeWorkspaceFactory = &ATL::CComObject<CWorkspace>::CreateInstance;

// 00406da0: cdecl CreateInstance wrapper used by CAppCreateGame; the second argument is unused.
HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown*)
{
    return ATL::CComObject<CWorkspace>::CreateInstance(result);
}
