// =============================================================================
// CAppCreateGame.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CAppCreateGame.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
