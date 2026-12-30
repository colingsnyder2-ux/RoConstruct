// RobloxReportView.cpp
// CRobloxReportView, CRobloxReportDocView, CRobloxReportPaneView, and CSecureHtmlView.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "RobloxResource.h"
#include "CObjectBrowser.h"
#include "AuthoringSettings.h"
#include "CClassImages.h"
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "CRobloxDoc.h"
#include "v8tree/ServiceFind.h"
#include "CSecureHtmlView.h"
#include <mshtmdid.h>
#include <atlutil.h>
#include "util/Http.h"
#include "v8xml/XmlSerializer.h"
#include "util/LDrawEntities.h"
#include "CScriptEditor.h"
#include "script/Script.h"
#include "util/ContentProvider.h"
#include <boost/iostreams/copy.hpp>


IMPLEMENT_DYNAMIC(CRobloxReportView, CXTPReportView)

BEGIN_MESSAGE_MAP(CRobloxReportView, CXTPReportView)
ON_WM_CREATE()
ON_WM_TIMER()
END_MESSAGE_MAP()

CRobloxReportView::CRobloxReportView() : timer(0) {}

CRobloxReportView::~CRobloxReportView()
{
	setDataModel(boost::shared_ptr<RBX::DataModel>());
}

// Switches the stats view to a new data model, moving listeners and rebuilding records.
void CRobloxReportView::setDataModel(boost::shared_ptr<RBX::DataModel> dataModel)
{
	if (dataModel == this->dataModel)
		return;

	if (this->dataModel)
	{
		RBX::DataModel::Lock lock(this->dataModel);
		RBX::ServiceProvider::find<RBX::RunService>(this->dataModel.get());
		RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
		RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
		RBX::MarshaledListener<RBX::Instance, RBX::ChildAdded>::detach();
		RBX::MarshaledListener<RBX::Instance, RBX::ChildRemoved>::detach();
		GetReportCtrl().GetRecords()->RemoveAll();
	}
	GetReportCtrl().Populate();

	stats.reset();
	this->dataModel = dataModel;

	if (this->dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		stats = shared_from(RBX::ServiceProvider::create<RBX::Stats::StatsService>(this->dataModel.get()));
		timer = SetTimer(1, 333, NULL);
		RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
		RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
		RBX::ServiceProvider::create<RBX::RunService>(this->dataModel.get());
	}
	else if (m_hWnd)
	{
		KillTimer(timer);
	}
}

// Two read-only columns ("Name" tree column, "Value"), no group-by box.
int CRobloxReportView::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTPReportView::OnCreate(cs) == -1)
		return -1;
	CXTPReportControl& control = GetReportCtrl();
	control.ShowGroupBy(FALSE);
	control.GetReportHeader()->AllowColumnSort(FALSE);
	control.GetReportHeader()->AllowColumnRemove(FALSE);
	control.GetReportHeader()->SetAutoColumnSizing(TRUE);
	CXTPReportColumn* name = control.AddColumn(new CXTPReportColumn(0, _T("Name"), 200));
	name->SetTreeColumn(TRUE);
	name->SetEditable(FALSE);
	CXTPReportColumn* value = control.AddColumn(new CXTPReportColumn(1, _T("Value"), 200));
	value->SetEditable(FALSE);
	return 0;
}

void CRobloxReportView::OnTimer(UINT_PTR id)
{
	updateStats();
	CXTPReportView::OnTimer(id);
}

// Attaches the view to the document's data model on first update.
void CRobloxReportView::OnInitialUpdate()
{
	CXTPReportView::OnInitialUpdate();
	CRobloxDoc* document = static_cast<CRobloxDoc*>(m_pDocument);
	if (document)
		setDataModel(document->getDataModel());
	else
		setDataModel(boost::shared_ptr<RBX::DataModel>());
}

// Adds a grid row when a stats item is added.
void CRobloxReportView::onMarshaledEvent(const RBX::Instance* source, RBX::ChildAdded event)
{
	CXTPReportControl& control = GetReportCtrl();
	boost::shared_ptr<RBX::Stats::Item> item = boost::dynamic_pointer_cast<RBX::Stats::Item>(event.child);
	if (!item)
		return;
	CStatsItemRecord* record = new CStatsItemRecord(item, dataModel);
	record->SetExpanded(TRUE);
	control.AddRecord(record);
}

// File-local helpers: timestamp formatter and wall-clock seconds.
CString f(bool includeDate);
double getLocalTimeOfDay();

// INFERRED: benchmark log statics.
static bool benchmarkEnabled = false;
static double benchmarkStart = -1.0;
static float benchmarkInterval = 60.0f;
static FILE* benchmarkFile = NULL;

// Refreshes the grid and records benchmark output at intervals.
void CRobloxReportView::updateStats()
{
	RBX::DataModel::Lock lock(dataModel);
	GetReportCtrl().Populate();
	GetReportCtrl().RedrawControl();
	if (benchmarkEnabled)
	{
		if (benchmarkStart < 0)
			benchmarkStart = getLocalTimeOfDay();
		else if (getLocalTimeOfDay() - benchmarkStart > benchmarkInterval * 1.01)
		{
			if (!benchmarkFile)
			{
				CString name = "c:\\roblox_bench_" + f(false) + ".txt";
				benchmarkFile = fopen(name, "wt");
				if (!benchmarkFile)
					throw std::exception("Cannot open benchmark file " + name);
			}
			CXTPReportRecords* records = GetReportCtrl().GetRecords();
			fprintf(benchmarkFile, "WallTime = %s\n", f(false));
			logRecords(records, "");
			fflush(benchmarkFile);
		}
	}
}

// Recursively logs each stats record's name and value with indentation.
// INFERRED name: logRecords.
void CRobloxReportView::logRecords(CXTPReportRecords* records, CString indent)
{
	for (int i = 0; i < records->GetCount(); ++i)
	{
		CXTPReportRecord* record = records->GetAt(i);
		CStatsItemRecord::CNameItem* name;
		CStatsItemRecord::CValueItem* value;
		for (int j = 0; j < record->GetItemCount(); ++j)
		{
			CXTPReportRecordItem* item = record->GetItem(j);
			if (dynamic_cast<CStatsItemRecord::CNameItem*>(item))
				name = dynamic_cast<CStatsItemRecord::CNameItem*>(item);
			if (dynamic_cast<CStatsItemRecord::CValueItem*>(item))
				value = dynamic_cast<CStatsItemRecord::CValueItem*>(item);
		}
		if (value->GetCaption(NULL) != "" && name->GetCaption(NULL) != "Render" && name->GetCaption(NULL) != "Sound")
		{
			CString line = indent + name->GetCaption(NULL) + " = " + value->GetCaption(NULL) + "\n";
			fprintf(benchmarkFile, "%s", (LPCSTR)line);
		}
		if (name->GetCaption(NULL) != "Render" && name->GetCaption(NULL) != "Sound")
		{
			if (CXTPReportRecords* children = record->GetChilds())
				logRecords(children, indent + name->GetCaption(NULL) + "::");
		}
	}
}

// Removes the row for a deleted stats item.
void CRobloxReportView::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
	CXTPReportRecords* records = GetReportCtrl().GetRecords();
	for (int i = records->GetCount() - 1; i >= 0; --i)
	{
		if (static_cast<CStatsItemRecord*>(records->GetAt(i))->getItem() == event.child.get())
		{
			records->RemoveAt(i);
			break;
		}
	}
}

// Builds a timestamp string, optionally including the date.
CString f(bool includeDate)
{
	SYSTEMTIME time;
	char buffer[256];
	GetLocalTime(&time);
	CString result;
	if (includeDate)
	{
		sprintf(buffer, "%02u.%02u.%u", static_cast<unsigned>(time.wDay), static_cast<unsigned>(time.wMonth), static_cast<unsigned>(time.wYear));
		result = result + buffer;
	}
	sprintf(buffer, "%02u_%02u_%03u", static_cast<unsigned>(time.wHour), static_cast<unsigned>(time.wMinute), static_cast<unsigned>(time.wMilliseconds));
	result = result + buffer;
	return result;
}

MutexRef::MutexRef(boost::shared_ptr<RBX::DataModel> dataModel) : dataModel(dataModel) {}

// Creates a row for a stats item and listens for its children.
CRobloxReportView::CStatsItemRecord::CStatsItemRecord(
    boost::shared_ptr<RBX::Stats::Item> item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel),
      item(item)
{
	AddItem(new CNameItem(item.get(), dataModel));
	AddItem(new CValueItem(item.get(), dataModel));
	RBX::DataModel::Lock lock(dataModel);
	RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

CRobloxReportView::CStatsItemRecord::CNameItem::CNameItem(
    RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel),
      item(item)
{
}

CRobloxReportView::CStatsItemRecord::CValueItem::CValueItem(
    RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel),
      item(item)
{
}

// Adds a child row for a new child item.
void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildAdded event)
{
	boost::shared_ptr<RBX::Stats::Item> child = boost::shared_dynamic_cast<RBX::Stats::Item>(event.child);
	if (child)
		GetChilds()->Add(new CStatsItemRecord(child, dataModel));
}

// Removes the child row for a removed item.
void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
	for (int i = GetChilds()->GetCount() - 1; i >= 0; --i)
	{
		if (static_cast<CStatsItemRecord*>(GetChilds()->GetAt(i))->getItem() == event.child.get())
		{
			GetChilds()->RemoveAt(i);
			break;
		}
	}
}

// Stops listening to the item.
CRobloxReportView::CStatsItemRecord::~CStatsItemRecord()
{
	RBX::DataModel::Lock lock(dataModel);
	RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

CString CRobloxReportView::CStatsItemRecord::CNameItem::GetCaption(CXTPReportColumn*)
{
	RBX::DataModel::Lock lock(dataModel);
	return CString(item->getName().c_str());
}

CString CRobloxReportView::CStatsItemRecord::CValueItem::GetCaption(CXTPReportColumn*)
{
	RBX::DataModel::Lock lock(dataModel);
	return CString(item->getStringValue().c_str());
}

// INFERRED: RBX::ServiceProvider::newIndex() is a static member (SAIXZ, no this), so a plain cdecl extern stands in for
// it.

IMPLEMENT_DYNCREATE(CRobloxReportDocView, CRobloxReportView)

// Marks this document active or inactive.
void CRobloxReportDocView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CXTPReportView::OnActivateView(bActivate, pActivateView, pDeactiveView);
	if (bActivate)
		setActiveDocument(true, static_cast<CRobloxDoc*>(m_pDocument));
	else if (pActivateView != pDeactiveView)
		setActiveDocument(false, static_cast<CRobloxDoc*>(m_pDocument));
}

IMPLEMENT_DYNCREATE(CRobloxReportPaneView, CRobloxReportView)

BEGIN_MESSAGE_MAP(CRobloxReportPaneView, CRobloxReportView)
END_MESSAGE_MAP()

CRobloxReportPaneView::CRobloxReportPaneView() {}

// Binds the view to the document's data model.
void CRobloxReportPaneView::OnInitialUpdate()
{
	CXTPReportView::OnInitialUpdate();
	CRobloxDoc* document = static_cast<CRobloxDoc*>(m_pDocument);
	if (document)
		setDataModel(document->getDataModel());
	else
		setDataModel(boost::shared_ptr<RBX::DataModel>());
	ActiveDocView* view = this;
	view->update(activeDocDataModel, boost::shared_ptr<RBX::DataModel>());
}

void CRobloxReportPaneView::update(boost::shared_ptr<RBX::DataModel> current, boost::shared_ptr<RBX::DataModel>)
{
	setDataModel(current);
}

HRESULT __cdecl checkDialogUrl(const char* url);
bool __cdecl isAdSyndicator(const char* url);

IMPLEMENT_DYNAMIC(CSecureHtmlView, CHtmlView)

CSecureHtmlView::CSecureHtmlView()
{
	restrictDownloads = false;
}

CSecureHtmlView::~CSecureHtmlView() {}

// Restricts what the browser may download or run when the secure flag is set.
BOOL CSecureHtmlView::OnAmbientProperty(COleControlSite* site, DISPID dispid, VARIANT* var)
{
	if (dispid != DISPID_AMBIENT_DLCONTROL)
		return CHtmlView::OnAmbientProperty(site, dispid, var);
	if (restrictDownloads)
	{
		var->vt = VT_I4;
		var->lVal = DLCTL_DLIMAGES | DLCTL_VIDEOS | DLCTL_NO_JAVA | DLCTL_NO_RUNACTIVEXCTLS | DLCTL_NO_DLACTIVEXCTLS |
		            DLCTL_NO_FRAMEDOWNLOAD;
		return TRUE;
	}
	return CHtmlView::OnAmbientProperty(site, dispid, var);
}

// Registers the window class and clipping styles.
BOOL CSecureHtmlView::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.lpszClass = AfxRegisterWndClass(CS_DBLCLKS, ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	return CHtmlView::PreCreateWindow(cs);
}

// Cancels navigation to untrusted top-level URLs.
void CSecureHtmlView::OnBeforeNavigate2(
    LPCTSTR url, DWORD flags, LPCTSTR targetFrameName, CByteArray& postedData, LPCTSTR headers, BOOL* cancel)
{
	CHtmlView::OnBeforeNavigate2(url, flags, targetFrameName, postedData, headers, cancel);
	if (strlen(targetFrameName) == 0 && checkDialogUrl(url) != S_OK && !isAdSyndicator(url))
		*cancel = TRUE;
}

// True if the site reports the host as an ad syndicator.
bool isAdSyndicator(const char* address)
{
	ATL::CUrl parsed;
	parsed.CrackUrl(address);
	ATL::ATL_URL_SCHEME scheme = parsed.GetScheme();
	if (scheme != ATL::ATL_URL_SCHEME_FTP &&
	    (scheme <= ATL::ATL_URL_SCHEME_GOPHER || scheme > ATL::ATL_URL_SCHEME_HTTPS))
		return false;
	CString host(parsed.GetHostName());
	host.MakeLower();
	static std::string query = static_cast<LPCSTR>(applicationBaseUrl() + "/IDE/IsAdSyndicator.ashx?site=%s");
	RBX::Http request(G3D::format(query.c_str(), static_cast<LPCSTR>(host)).c_str());
	try
	{
		std::string result;
		request.get(result);
		return result == "true";
	}
	catch (...)
	{
		return false;
	}
}

