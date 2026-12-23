// App COM registration and recovered methods, pending ABI and provider proof.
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

STDMETHODIMP CApp::LaunchIDE()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    return static_cast<CRobloxApp*>(AfxGetApp())->initializeFramework(false) ? S_OK : E_FAIL;
}

STDMETHODIMP CApp::get_ErrorReporting(ERROR_REPORTING* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *value = static_cast<ERROR_REPORTING>(RBX::DebugSettings::singleton().errorReporting);
    return S_OK;
}

STDMETHODIMP CApp::get_HasErrorFiles(VARIANT_BOOL* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *value = theApp.logManager.hasCrashLogs() ? VARIANT_TRUE : VARIANT_FALSE;
    return S_OK;
}

bool CApp::hasErrorFiles()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    return theApp.logManager.hasCrashLogs();
}

STDMETHODIMP CApp::DeleteErrorFiles()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    theApp.logManager.archiveCrashLogs();
    return S_OK;
}

STDMETHODIMP CApp::get_IsUploadingErrorFiles(VARIANT_BOOL* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *value = theApp.errorUploader->IsUploading() ? VARIANT_TRUE : VARIANT_FALSE;
    return S_OK;
}

STDMETHODIMP CApp::get_Version(BSTR* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    CComBSTR version(static_cast<CRobloxApp*>(AfxGetApp())->version.c_str());
    return version.CopyTo(value);
}

void CApp::uploadErrorFiles(const char* url)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    theApp.errorUploader->Upload(url, false);
}

STDMETHODIMP CApp::SendErrorFiles(BSTR url)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    uploadErrorFiles(CString(url));
    return S_OK;
}

namespace RBX
{
    // INFERRED: defined in ImageContentRegistration.cpp (0055fa70, free function in namespace RBX, cdecl); no native
    // header declares it.
    void clearFileCache();
}

// calls the free function RBX::clearFileCache 0055fa70 instead of ContentProvider::singleton().clearFileCache().
STDMETHODIMP CApp::ClearFileCache()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    RBX::clearFileCache();
    return S_OK;
}

OBJECT_ENTRY_AUTO(CLSID_App, CApp)

// Workspace COM object map entry, pending object-map and provider selection proof.

OBJECT_ENTRY_AUTO(CLSID_Workspace, CWorkspace)

extern const CLSID browserAppClass;                                                  // 00816508
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);     // 00429330
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const std::exception&);    // 00429360
// INFERRED: 00406da0, name provisional (placeholder func_00406da0).
HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown* outer);
struct PlayApp : CRobloxApp { CRobloxDoc* getPlay(); };   // 0044bbf0 INFERRED thiscall (declaration only)

STDMETHODIMP CApp::CreateGame(WINDOW_TYPE type, IWorkspace** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	CRobloxDoc* doc = NULL;
	try {
		HRESULT hr = checkSite();
		if (hr) return hr;
		CWorkspace* workspace;
		CRobloxApp* app = static_cast<CRobloxApp*>(AfxGetApp());
		switch (type) {
			case NoWindowType: {
				ATL::CComObject<CWorkspace>* object = NULL;
				hr = createWorkspaceObject(&object, 0);
				if (hr) return reportWorkspaceSiteError(browserAppClass, "Couldn't create workspace", hr);
				workspace = object;
				break;
			}
			case PlayWindowType: {
				doc = static_cast<PlayApp*>(app)->getPlay();   // 0044bbf0: needs a CRobloxApp.h declaration (proposal)
				workspace = doc->workspace;
				POSITION pos = doc->GetFirstViewPosition();
				if (pos) {
					CView* view = doc->GetNextView(pos);
					if (view) {
						if (CRobloxView* robloxView = dynamic_cast<CRobloxView*>(view))
							robloxView->showToolbox(false, true);
						view->GetParentFrame()->ShowWindow(SW_SHOW);
						::SetForegroundWindow(view->m_hWnd);
					}
				}
				break;
			}
			default:
			return reportWorkspaceSiteError(browserAppClass, "requested WindowType is invalid", ERROR_INVALID_PARAMETER);
		}
		ATL::CComPtr<IWorkspace> iworkspace(workspace);
		hr = iworkspace.CopyTo(result);
		if (FAILED(hr)) return reportWorkspaceSiteError(browserAppClass, "iworkspace.CopyTo failed", hr);
		return S_OK;
	} catch (std::exception& e) {
		if (doc) doc->OnCloseDocument();
		return reportWorkspaceSiteError(browserAppClass, e);
	}
}

// NOT BYTE-EXACT 745 vs 745 B: every instruction equal, only block placement differs (target lays the NoWindowType createWorkspaceObject block after the shared CComPtr tail). The object = NULL initialiser is what restores the 745 B size (742 without). Rejected: play-case first, NoWindowType after the switch, hr/workspace init variants. INFERRED: 0044bbf0 declared as PlayApp::getPlay (thiscall, declaration only), 00406da0 createWorkspaceObject.
