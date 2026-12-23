// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include <afxole.h>
#include <afxcmn.h>
#include <afxext.h>
#include <afxmt.h>
#include <XTToolkitPro.h>
#include <sstream>
#include <boost/iostreams/copy.hpp>
#include "util/NativeContentProvider.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "util/StandardOut.h"
#include <afxdlgs.h>
#include <afxpriv.h>
#include "v8xml/XmlElement.h"
#include "v8xml/SerializerV2.h"
#include "v8tree/Verb.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "CSaveToRobloxDialog.h"
#include "StandardVerbs.h"
#include "util/RunStateOwner.h"
#include "util/FileSystem.h"
#include "util/Log.h"
#include "Network/Players.h"
#include "CUploadPlaceDialog.h"
#include <exception>
#include <fstream>
#include <shlobj.h>
#include <shlwapi.h>

void CRobloxDoc::handle_453c30(NMHDR* header, LRESULT* result)
{
    CXTPControlComboBox* combo = static_cast<CXTPControlComboBox*>(reinterpret_cast<NMXTPCONTROL*>(header)->pControl);
    if (combo->GetType() != xtpControlComboBox) return;
    std::string script(combo->GetEditText());
    if (combo->FindString(-1, script.c_str()) == -1) {
        combo->InsertString(0, script.c_str());
        if (combo->GetCount() > 10) combo->DeleteItem(combo->GetCount() - 1);
    }
    combo->SetEnabled(FALSE);
    RBX::StandardOut::singleton()->print(RBX::MESSAGE_OUTPUT, "> %s", script.c_str());
    try {
        if (RBX::ContentProvider::isUrl(script)) {
            std::auto_ptr<std::istream> stream(RBX::ServiceProvider::create<RBX::ContentProvider>(getDataModel().get())->getContent(RBX::ContentId(script)));
            std::ostringstream buffer;
            boost::iostreams::copy(*stream, buffer, 4096);
            script = buffer.str();
        }
        RBX::DataModel::Lock lock(getDataModel());
        workspace->getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(RBX::Security::CmdLine, script.c_str(), "Cmd");
    } catch (std::exception&) {}
    combo->SetEnabled(TRUE);
    combo->GetEditCtrl()->SetSel(0, -1);
    combo->GetEditCtrl()->SetFocus();
    *result = 1;
}

template class boost::iostreams::detail::basic_buffer<char,std::allocator<char> >;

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
