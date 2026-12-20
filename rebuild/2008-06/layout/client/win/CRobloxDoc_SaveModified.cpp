// =============================================================================
// CRobloxDoc_SaveModified.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CRobloxDoc_SaveModified.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include <afxdlgs.h>
#include <afxpriv.h>
#include "v8xml/XmlElement.h"
#include "v8xml/SerializerV2.h"
#include "v8tree/Verb.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "script/ScriptContext.h"
#include "CRobloxDoc.h"
#include "CSaveToRobloxDialog.h"
#include "StandardVerbs.h"
#include "CWorkspace.h"
#include "util/RunStateOwner.h"
#include "util/FileSystem.h"
#include "util/Log.h"
#include "util/StandardOut.h"
#include "Network/Players.h"
#include "CUploadPlaceDialog.h"
#include <exception>
#include <fstream>
#include <shlobj.h>
#include <shlwapi.h>

BOOL CRobloxDoc::SaveModified()
{
	if (!workspace || !workspace->getDataModel()) return TRUE;
	if (!IsModified()) return TRUE;
	RBX::DataModel::Lock request(getDataModel());
	bool wasRunning = RBX::ServiceProvider::create<RBX::RunService>(getDataModel().get())->getRunState() == RBX::RS_RUNNING;
	RBX::ServiceProvider::create<RBX::RunService>(getDataModel().get())->setRunState(RBX::RS_PAUSED);
	RBX::Visit* visit = RBX::ServiceProvider::find<RBX::Visit>(getDataModel().get());
	if (!visit || visit->getUploadUrl() == "NoVisit") {
		SetForegroundWindow(AfxGetMainWnd()->m_hWnd);
		return CDocument::SaveModified();
	}
	if (visit->getUploadUrl().size() == 0) return TRUE;
	FlashWindow(AfxGetMainWnd()->m_hWnd, FALSE);
	CPublishAsPlaceDialog dlg(workspace, 0);
	int result = dlg.DoModal() == IDOK;
	if (!result && wasRunning)
		RBX::ServiceProvider::create<RBX::RunService>(workspace->getDataModel().get())->setRunState(RBX::RS_RUNNING);
	return result;
}
