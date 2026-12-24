// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afx.h>
#include "CApp2008.h"
#include "CRobloxApp.h"
#include "ErrorUploaderState.h"
#include "v8datamodel/DebugSettings.h"
#include "CWorkspace.h"
#include "CRobloxDoc.h"
#include "CRobloxView.h"
#include <exception>

extern CRobloxApp theApp;

STDMETHODIMP CApp::get_Version(BSTR* value)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	CComBSTR version(static_cast<CRobloxApp*>(AfxGetApp())->version.c_str());
	return version.CopyTo(value);
}

namespace RBX
{
	// INFERRED: defined in ImageContentRegistration.cpp (0055fa70, free function in namespace RBX, cdecl); no native
	// header declares it.
	void clearFileCache();
}

OBJECT_ENTRY_AUTO(CLSID_App, CApp)

// Workspace COM object map entry, pending object-map and provider selection proof.

OBJECT_ENTRY_AUTO(CLSID_Workspace, CWorkspace)

extern const CLSID browserAppClass;                                               // 00816508
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);  // 00429330
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const std::exception&); // 00429360
// INFERRED: 00406da0, name provisional (placeholder func_00406da0).
HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown* outer);

struct PlayApp : CRobloxApp
{
	CRobloxDoc* getPlay();
}; // 0044bbf0 INFERRED thiscall (declaration only)

// NOT BYTE-EXACT 745 vs 745 B: every instruction equal, only block placement differs (target lays the NoWindowType createWorkspaceObject block after the shared CComPtr tail). The object = NULL initialiser is what restores the 745 B size (742 without). Rejected: play-case first, NoWindowType after the switch, hr/workspace init variants. INFERRED: 0044bbf0 declared as PlayApp::getPlay (thiscall, declaration only), 00406da0 createWorkspaceObject.
