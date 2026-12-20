// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// 00455060 hand-written: single function split from CRobloxDoc.cpp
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
#include "../native-headers/CRobloxDoc.h"
#include "../native-headers/CSaveToRobloxDialog.h"
#include "../native-headers/StandardVerbs.h"
#include "../native-headers/CWorkspace.h"
#include "util/RunStateOwner.h"
#include "util/FileSystem.h"
#include "util/Log.h"
#include "util/StandardOut.h"
#include "Network/Players.h"
#include "../native-headers/CUploadPlaceDialog.h"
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
