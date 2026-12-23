// =============================================================================
// RobloxDoc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxDoc.cpp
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

#include "CUploadPlaceDialog.h"
#include <afxwin.h>
#include "CRobloxDoc.h"
#include "CMainFrame.h"
#include "StandardVerbs.h"
#include "NativeExitCommand.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"

CString applicationBaseUrl();

CUploadPlaceDialog::CUploadPlaceDialog(IDispatch* dispatch, CWnd* parent)
	: CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/Game/Upload.aspx", parent) {}

void ExitCommand::doIt(RBX::IDataState*) {
	CMainFrame* frame = static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
	if (frame->state104) {
		::PostMessage(frame->m_hWnd, WM_CLOSE, 0, 0);
		return;
	}
	POSITION position = doc->GetFirstViewPosition();
	if (position) {
		CView* view = doc->GetNextView(position);
		::PostMessage(view->m_hWnd, WM_COMMAND, ID_FILE_CLOSE, 0);
	}
}

void CWorkspace::load(std::istream& stream)
{
	RBX::DataModel::Lock lock(dataModel);
	SerializerV2 serializer;
	serializer.load(stream, dataModel.get());
	(dataModel ? dataModel->getWorkspace() : NULL)->joinAllHack();
}
