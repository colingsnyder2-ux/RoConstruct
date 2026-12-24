// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "util/standardout.h"
#include "util/scopedassign.h"
#include <G3D/Vector2int16.h>

#include "CRenderSettings.h"
#include "v8datamodel/BrickColor.h"
#include "v8datamodel/ToolsPart.h"
#include "util/FileSystem.h"
#include <atlbase.h>
#include "util/Log.h"
#include <GLG3D/Texture.h>
#include <GLG3D/VARArea.h>
#include <Controls/XTColorDialog.h>
#include <G3D/Color3uint8.h>

DEVMODEA findDisplayMode(LPCSTR deviceName, int pixels);

void CMainFrame::configureFullscreen()
{
	if (monitor == NULL)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "CMainFrame::ChangeResolution hm is NULL");
		return;
	}
	RBX::ScopedAssign<bool> changing(stateFA, true);
	MONITORINFOEXA info;
	info.cbSize = sizeof(info);
	if (!GetMonitorInfoA(monitor, &info))
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "GetMonitorInfo failed");
		return;
	}
	G3D::Vector2int16 resolution = CRenderSettings::singleton().getFullscreenSize();
	DEVMODEA mode;
	mode = findDisplayMode(info.szDevice, resolution.x * resolution.y);
	LONG result = ChangeDisplaySettingsExA(info.szDevice, &mode, NULL, CDS_FULLSCREEN, NULL);
	if (result == DISP_CHANGE_SUCCESSFUL)
	{
		ModifyStyle(WS_CAPTION | WS_THICKFRAME, 0, 0);
		CRect area = XTPMultiMonitor()->GetScreenArea(this);
		int cxBorder = GetSystemMetrics(SM_CXBORDER);
		int cyBorder = GetSystemMetrics(SM_CYBORDER);
		SetWindowPos(NULL, area.left - cxBorder, area.top - cyBorder, area.right - area.left + 2 * cxBorder,
		    area.bottom - area.top + 2 * cyBorder, SWP_NOZORDER);
	}
	else
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "ChangeDisplaySettings == %d", result);
	}
}

extern bool nativeLockA, nativeLockB, nativeLockC;

CMainFrame::CMainFrame()
    : stateF8(false),
      stateF9(false),
      stateFA(false),
      monitor(NULL),
      resource(NULL),
      state104(false),
      state105(false),
      splitter(NULL),
      propertyGrid(NULL),
      selectionCaption(NULL)
{
	{
		DWORD value = 0;
		ATL::CRegKey key;
		if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
			key.QueryDWORDValue("OverrideLockViewGamelayout", value);
		nativeLockA = nativeLockB = nativeLockC = (value == 1);
	}
	std::string path = RBX::FileSystem::getUserAppDataDirectory(true, NULL);
	if (path.size() > 0)
		text.Format("%s\\IDESettings.xml", path.c_str());
	RBX::FillTool::color.addListener(this);
	XTPImageManager()->InternalAddRef();
	dockingPanes.SetImageManager(XTPImageManager());
}

void CMainFrame::ActivateFrame(int nCmdShow)
{
	CFrameWnd::ActivateFrame(nCmdShow);
}

void CMainFrame::handle_42ed20(CCmdUI* ui)
{
	std::string value = RBX::Log::formatMem(G3D::VARArea::sizeOfAllVARAreasInMemory());
	CString text;
	text.Format("VAR %s", value.c_str());
	ui->SetText(text);
}

void CMainFrame::handle_42edd0(CCmdUI* ui)
{
	std::string value = RBX::Log::formatMem(G3D::Texture::sizeOfAllTexturesInMemory());
	CString text;
	text.Format("TEX %s", value.c_str());
	ui->SetText(text);
}

void CMainFrame::handle_431160(NMHDR*, LRESULT*)
{
	G3D::Color3uint8 rgb(RBX::FillTool::color.get().color3());
	unsigned long color = (((unsigned long)rgb.b << 8) | rgb.g) << 8;
	color |= rgb.r;
	CXTColorDialog dialog(color, color, CPS_XT_SHOW3DSELECTION, this);
	if (dialog.DoModal() == 1)
	{
		COLORREF selectedColor = dialog.GetColor();
		RBX::FillTool::color.set(RBX::BrickColor::closest(
		    G3D::Color3uint8(GetRValue(selectedColor), GetGValue(selectedColor), GetBValue(selectedColor))));
	}
}
