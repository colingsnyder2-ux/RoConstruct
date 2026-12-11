#include "CUploadPlaceDialog.h"

// Original 004060d0 returns the application-owned base URL CString.
CString applicationBaseUrl();

// Original 0044f5c0; only caller 004553b2 constructs it on the stack.
CUploadPlaceDialog::CUploadPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/Game/Upload.aspx", parent) {}

#include <afxwin.h>
#include "CRobloxDoc.h"
#include "CMainFrame.h"
#include "StandardVerbs.h"
#include "NativeExitCommand.h"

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

#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"

void CWorkspace::load(std::istream& stream)
{
    RBX::DataModel::Lock lock(dataModel);
    SerializerV2 serializer;
    serializer.load(stream, dataModel.get());
    (dataModel ? dataModel->getWorkspace() : NULL)->joinAllHack();
}

RBX::Workspace* CWorkspace::getWorkspace()
{
    return dataModel ? dataModel->getWorkspace() : NULL;
}
