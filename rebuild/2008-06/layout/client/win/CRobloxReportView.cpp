// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "util/RunStateOwner.h"
#include "CRobloxDoc.h"
#include "v8tree/Service.h"
#include "CRobloxReportSubViews.h"

IMPLEMENT_DYNAMIC(CRobloxReportView, CXTPReportView)

// Entry order from the AFX_MSGMAP_ENTRY table at 008187b8 (base 006c6890 CXTPReportView::GetThisMessageMap).
BEGIN_MESSAGE_MAP(CRobloxReportView, CXTPReportView)
ON_WM_CREATE()
ON_WM_TIMER()
END_MESSAGE_MAP()

// Original 00457a40.
CRobloxReportView::CRobloxReportView() : timer(0) {}

// Original 00458b70.
CRobloxReportView::~CRobloxReportView()
{
	setDataModel(boost::shared_ptr<RBX::DataModel>());
}

// Original 00458700.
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

// Original 00455fd0: two read-only columns ("Name" tree column, "Value"), no group-by box.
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

// Original 00456e60.
void CRobloxReportView::OnTimer(UINT_PTR id)
{
	updateStats();
	CXTPReportView::OnTimer(id);
}

// Original 004589c0.
void CRobloxReportView::OnInitialUpdate()
{
	CXTPReportView::OnInitialUpdate();
	CRobloxDoc* document = static_cast<CRobloxDoc*>(m_pDocument);
	if (document)
		setDataModel(document->getDataModel());
	else
		setDataModel(boost::shared_ptr<RBX::DataModel>());
}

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

// File-local helpers of the original unit, defined in other native units for now: the timestamp formatter 00456120
// (CRobloxReportViewTime.cpp) and the wall-clock seconds 00455d70 (WF_range_00455d70_00455d70_00455d70.cpp).
CString f(bool includeDate);
double getLocalTimeOfDay();

// INFERRED: the benchmark log statics of this unit. Only 00456c30 / 00456820 reference them: 0096dbb1 is a bss bool
// that no code writes (the log is compiled in but off), 00932028 a .data double initialised to -1.0 (first sample
// time), 00931800 a .data float 60.0 (seconds between samples, compared as `* 1.01`), 0096dd84 the FILE*.
static bool benchmarkEnabled = false;   // 0096dbb1
static double benchmarkStart = -1.0;    // 00932028
static float benchmarkInterval = 60.0f; // 00931800
static FILE* benchmarkFile = NULL;      // 0096dd84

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

// Original 00456820 (1038 B, registry placeholder; INFERRED name logRecords): writes "<indent><name> = <value>\n" for
// every record whose value caption is not empty, skipping the "Render" and "Sound" subtrees, and recurses into child
// records with the indent extended by "<name>::". The name / value items are found by dynamic_cast over the
// record's items (TypeDescriptors 00932114 CNameItem, 00932168 CValueItem; the last match wins).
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

#define _CRT_SECURE_NO_DEPRECATE

CString f(bool includeDate)
{
	SYSTEMTIME time;
	char buffer[256];
	GetLocalTime(&time);
	CString result;
	if (includeDate)
	{
		sprintf(buffer, "%02u.%02u.%u", (unsigned)time.wDay, (unsigned)time.wMonth, (unsigned)time.wYear);
		result = result + buffer;
	}
	sprintf(buffer, "%02u_%02u_%03u", (unsigned)time.wHour, (unsigned)time.wMinute, (unsigned)time.wMilliseconds);
	result = result + buffer;
	return result;
}

// 00554810, folded
MutexRef::MutexRef(boost::shared_ptr<RBX::DataModel> dataModel) : dataModel(dataModel) {}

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

void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildAdded event)
{
	boost::shared_ptr<RBX::Stats::Item> child = boost::shared_dynamic_cast<RBX::Stats::Item>(event.child);
	if (child)
		GetChilds()->Add(new CStatsItemRecord(child, dataModel));
}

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

CRobloxReportView::CStatsItemRecord::CValueItem::~CValueItem() {}

namespace RBX
{
	namespace Stats
	{
		const std::string& Item::getStringValue()
		{
			update();
			return sValue;
		}
	}
}

CString CRobloxReportView::CStatsItemRecord::CValueItem::GetCaption(CXTPReportColumn*)
{
	RBX::DataModel::Lock lock(dataModel);
	return CString(item->getStringValue().c_str());
}

#pragma float_control(precise, on, push)

// INFERRED: RBX::ServiceProvider::newIndex() is a static member (SAIXZ, no this), so a plain cdecl extern stands in for it.

#pragma float_control(pop)

void setActiveDocument(bool active, CRobloxDoc* document);

IMPLEMENT_DYNCREATE(CRobloxReportDocView, CRobloxReportView)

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
