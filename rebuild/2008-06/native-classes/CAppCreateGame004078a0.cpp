// native-flags: /O2 /GS- /EHsc /MD /D_AFXDLL /D_ATL_APARTMENT_THREADED /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string /I{headers}/../../../tools/libs/mfc-9.0-rtm/atlmfc/include
// 004078a0 CApp::CreateGame probe (see IObjectSafetyRobloxImplRecovery_00407690.cpp comment).
#include <afx.h>
#include "CApp2008.h"
#include "CRobloxApp.h"
#include "CRobloxDoc.h"
#include "CRobloxView.h"
#include <exception>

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
