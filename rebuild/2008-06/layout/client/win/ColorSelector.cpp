// ColorSelector.cpp
// CRobloxControlColorSelector toolbar color picker and crash report uploader.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "CApp.h"
#include "LogReports.h"
#include "CRobloxApp.h"
#include "security/SecurityContext.h"
#include "Network/API.h"
#include "CRobloxDHtmlDialog.h"
#include "CScriptEditor.h"
#include "v8datamodel/DebugSettings.h"
#include "CMainFrame.h"
#include "CRenderSettings.h"
#include "VersionInfo.h" // PJ Naughter CVersionInfo
#include "AuthoringSettings.h"
#include "Network/CrashReporter.h"
#include "v8datamodel/GameSettings.h"
#include "util/Http.h"
#include "EventHandler.h"
#include "DHTMLWindow.h"
#include "CBrowserView.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Message.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Feature.h"
#include "util/Sound.h"
#include <exdispid.h>
#include "CRobloxControlColorSelector.h"
#include "CChildFrame.h"
#include "CRobloxView.h"
#include "CRobloxReportView.h"
#include "CObjectBrowser.h"
#include "v8datamodel/DataModel.h"
#include "reflection/Metadata.h"
#include "CSelectionTreeCtrl.h"
#include "v8datamodel/Workspace.h"
#include "util/scopedassign.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"
#include "CInstanceExplorer.h"


IMPLEMENT_XTP_CONTROL(CRobloxControlColorSelector, CXTPControl)

int CRobloxControlColorSelector::nextColorId;
std::vector<CRobloxControlColorSelector::CColorInfo> CRobloxControlColorSelector::colors;

// Converts a brick colour to a GDI colour.
static COLORREF toColorRef(RBX::BrickColor color)
{
	return RGB(color.color3uint8().r, color.color3uint8().g, color.color3uint8().b);
}

// Adds a brick colour swatch to the selector.
void CRobloxControlColorSelector::addColor(RBX::BrickColor color)
{
	CColorInfo info(toColorRef(color), nextColorId++);
	info.strTip = color.name().c_str();
	colors.push_back(info);
}

// Fills the palette once and resets the selection.
CRobloxControlColorSelector::CRobloxControlColorSelector() : m_bColorPicked(false)
{
	if (colors.empty())
		std::for_each(RBX::BrickColor::colorPalette().begin(), RBX::BrickColor::colorPalette().end(), &addColor);
	m_nSelected = -1;
	m_clr = (COLORREF)-1;
	SetFlags(xtpFlagNoMovable);
	m_nPressed = -1;
}

COLORREF CRobloxControlColorSelector::GetColor() const
{
	return m_clr;
}

void CRobloxControlColorSelector::SetColor(COLORREF clr)
{
	m_clr = toColorRef(RBX::BrickColor::closest(G3D::Color3uint8(GetRValue(clr), GetGValue(clr), GetBValue(clr))));
	RedrawParent();
}

CSize CRobloxControlColorSelector::GetSize(CDC* /*pDC*/)
{
	return CSize(260, 132);
}

CRect CRobloxControlColorSelector::GetRect(int nIndex) const
{
	int x = nIndex % 8, y = nIndex / 8;
	return CRect(CPoint(2 + m_rcControl.left + x * 32, 2 + m_rcControl.top + y * 32), CSize(32, 32));
}

// Returns the swatch index under a point.
int CRobloxControlColorSelector::HitTest(CPoint point) const
{
	int nCount = static_cast<int>(colors.size());
	if (!m_rcControl.PtInRect(point))
		return -1;
	for (int i = 0; i < nCount; i++)
	{
		if (GetRect(i).PtInRect(point))
			return i;
	}
	return -1;
}

// Draws the colour swatches with selection highlights.
void CRobloxControlColorSelector::Draw(CDC* pDC)
{
	int nCount = static_cast<int>(colors.size());
	for (int i = 0; i < nCount; i++)
	{
		CRect rcButton = GetRect(i);
		if (i == m_nSelected || colors[i].clrButton == m_clr)
		{
			BOOL bPressed = GetPressed() && i == m_nSelected;
			GetPaintManager()->DrawRectangle(pDC, rcButton, i == m_nSelected, bPressed, GetEnabled(),
			    colors[i].clrButton == m_clr, FALSE, xtpBarTypeNormal, xtpBarPopup);
		}
		rcButton.DeflateRect(3, 3);
		if (GetEnabled())
			pDC->FillSolidRect(rcButton, colors[i].clrButton);
		pDC->Draw3dRect(rcButton, GetXtremeColor(COLOR_3DSHADOW), GetXtremeColor(COLOR_3DSHADOW));
	}
}

// Highlights the swatch under the mouse.
void CRobloxControlColorSelector::OnMouseMove(CPoint point)
{
	int nHit = HitTest(point);
	if (nHit != -1)
	{
		m_nSelected = nHit;
		RedrawParent();
	}
}

// Clears the highlight when the control is deselected.
BOOL CRobloxControlColorSelector::OnSetSelected(int bSelected)
{
	if (!bSelected)
		m_nSelected = -1;
	return CXTPControl::OnSetSelected(bSelected);
}

// Records the picked colour and runs the command.
void CRobloxControlColorSelector::OnExecute()
{
	if (m_nPressed != -1)
	{
		m_clr = colors[m_nPressed].clrButton;
		m_bColorPicked = true;
	}
	CXTPControl::OnExecute();
}

// Presses the clicked swatch and executes it.
void CRobloxControlColorSelector::OnClick(BOOL bKeyboard, CPoint pt)
{
	if (!GetEnabled())
		return;
	int nHit = HitTest(pt);
	if (nHit == -1)
		return;
	m_nPressed = nHit;
	if (!bKeyboard)
		ClickToolBarButton();
	else
		OnExecute();
	m_nPressed = -1;
}

void CRobloxControlColorSelector::OnLButtonUp(CPoint point)
{
	if (GetEnabled() && m_pParent->GetPosition() == xtpBarPopup)
		OnClick(TRUE, point);
}

// Registers or unregisters the application (AppRegister / AppUnregister).
void __stdcall updateRegistry(bool bRegister)
{
	ATL::_ATL_REGMAP_ENTRY regMapEntries[] = {{L"APPID", L"{A40F941A-3670-40DA-85B9-39A7F53511B9}"}, {NULL, NULL}};
	// INFERRED: the bool is forwarded as a full 32-bit BOOL.
	ATL::_pAtlModule->UpdateRegistryFromResourceS(IDR_ROBLOX, *(BOOL*)&bRegister, regMapEntries);
}

ErrorUploader::ErrorUploader()
    : state(new data()), thread(boost::bind(&ErrorUploader::upload, state), "rbx_erroruploader")
{
}

ErrorUploader::~ErrorUploader() {}

// Queues the newest crash logs and uploads them now or on the worker thread.
void ErrorUploader::Upload(std::string url, bool synchronous)
{
	std::vector<std::string> files = LogManager::getMainLogManger()->archiveCrashLogs();
	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		state->url = url;
		for (unsigned int i = std::max<int>(0, files.size() - 12); i < files.size(); ++i)
			state->files.push(files[i]);
	}
	if (!synchronous)
		thread.wake();
	else
		while (upload(state) != RBX::worker_thread::done)
		{
		}
}

// Posts the next queued log file.
RBX::worker_thread::work_result ErrorUploader::upload(boost::shared_ptr<data> state)
{
	std::string filename;
	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		if (state->files.empty())
			return RBX::worker_thread::done;
		filename = state->files.front();
	}
	try
	{
		std::string url = state->url;
		url += "?filename=";
		url += filename;
		std::fstream file(filename.c_str(), std::ios::in | std::ios::binary);
		unsigned int start = file.tellg();
		file.seekg(0, std::ios::end);
		unsigned int end = static_cast<unsigned int>(file.tellg());
		if (end > start)
		{
			file.seekg(0, std::ios::beg);
			std::string response;
			RBX::Http(url).post(file, true, response);
		}
		else
		{
			std::stringstream empty("Empty!!!");
			std::string response;
			RBX::Http(url).post(empty, true, response);
		}
	}
	catch (const std::exception& error)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error);
	}
	boost::recursive_mutex::scoped_lock lock(state->sync);
	state->files.pop();
	return RBX::worker_thread::more;
}

ErrorUploader::data::data() {}

// Uploads the next queued error file.
RBX::worker_thread::work_result ErrorUploader::data::uploadNext(boost::shared_ptr<data> state)
{
	std::string file;
	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		if (state->files.empty())
			return RBX::worker_thread::done;
		file = state->files.front();
	}
	try
	{
		std::string url = state->url + "?filename=" + file;
		std::fstream data(file.c_str(), std::ios_base::in | std::ios_base::binary);
		std::string response;
		RBX::Http(url).post(data, true, response);
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
	}
	boost::recursive_mutex::scoped_lock lock(state->sync);
	state->files.pop();
	return RBX::worker_thread::more;
}

int CRobloxApp::openFileFailed(std::string file)
{
	return !openFile(file);
}

BOOL CRobloxApp::openFiles(std::vector<std::string>::iterator first, std::vector<std::string>::iterator last)
{
	return std::find_if(first, last, boost::bind(&CRobloxApp::openFileFailed, this, _1)) == last;
}

