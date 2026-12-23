// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/Game/Upload.aspx", parent)
{
}

void ExitCommand::doIt(RBX::IDataState*)
{
	CMainFrame* frame = static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
	if (frame->state104)
	{
		::PostMessage(frame->m_hWnd, WM_CLOSE, 0, 0);
		return;
	}
	POSITION position = doc->GetFirstViewPosition();
	if (position)
	{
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
