// BrowserFrameWnd.cpp
// CBrowserFrameWnd borderless browser frame and CNullDoc placeholder document.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "CRenderSettings.h"
#include "util/DxUserInput.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/RbxSceneManager.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSceneNode.h"
#include <OgreRenderWindow.h>
#include "v8datamodel/DataModel.h"
#include "RbxGraphics/AdornRbxGfx.h"
#include "Network/CrashReporter.h"
#include "CWorkspace.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/UserController.h"
#include "CRobloxView.h"
#include <OgreAnimation.h>
#include <OgreStringConverter.h>
#include <G3D/Log.h>
#include "RenderLib/RenderSpecData.h"
#include <GLG3D/Win32Window.h>
#include <GLG3D/DXCaps.h>
#include "rbxview/ViewG3D.h"
#include "AppDraw/AdornG3D.h"
#include "v8datamodel/Workspace.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include "v8tree/ServiceFind.h"
#include "util/Rect.h"
#include "util/scopedassign.h"
#include "v8datamodel/ToolsPart.h"
#include "util/FileSystem.h"
#include "CRobloxControlColorSelector.h"
#include "CSelectionTreeCtrl.h"
#include "COutputView.h"
#include "v8datamodel/Accoutrement.h"
#include "DHTMLWindow.h"
#include "CRobloxApp.h"
#include "CRobloxReportView.h"
#include "RBXImage.h"
#include "VersionInfo.h"
#include <direct.h>
#include <boost/iostreams/copy.hpp>
#include "script/ScriptContext.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "CRobloxDHtmlDialog.h"
#include "util/LDrawParser.h"
#include "CameraCommands.h"
#include "ClipboardVerbs.h"
#include "InsertObject.h"
#include "CBrowserDoc.h"

IMPLEMENT_DYNCREATE(CBrowserFrameWnd, CXTPFrameWnd)

BEGIN_MESSAGE_MAP(CBrowserFrameWnd, CFrameWnd)
ON_WM_DESTROY()
ON_WM_CREATE()
ON_WM_NCDESTROY()
END_MESSAGE_MAP()

// drop the frame's menu and give the pane a clean (borderless, no client edge) look.
int CBrowserFrameWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	CMenu* menu = GetMenu();
	if (menu && ::IsMenu(menu->m_hMenu))
	{
		menu->DestroyMenu();
		SetMenu(NULL);
	}
	CWnd* pane = GetDescendantWindow(m_hWnd, AFX_IDW_PANE_FIRST, TRUE);
	pane->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);
	pane->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
	return 0;
}

IMPLEMENT_DYNCREATE(CNullDoc, CDocument)

void CNullDoc::OnUpdateDisabledCommand(CCmdUI* command)
{
	command->Enable(FALSE);
}

BOOL CNullDoc::IsModified()
{
	return FALSE;
}

BOOL CNullDoc::SaveModified()
{
	return TRUE;
}

BEGIN_MESSAGE_MAP(CNullDoc, CDocument)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(32950, OnUpdateDisabledCommand)
END_MESSAGE_MAP()
