#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "CRobloxDoc.h"

namespace RBX { class RunService; }

IMPLEMENT_DYNAMIC(CRobloxReportView, CXTPReportView)

// Entry order from the AFX_MSGMAP_ENTRY table at 008187b8 (base 006c6890 CXTPReportView::GetThisMessageMap).
BEGIN_MESSAGE_MAP(CRobloxReportView, CXTPReportView)
    ON_WM_CREATE()
    ON_WM_TIMER()
END_MESSAGE_MAP()

// Original 00457a40.
CRobloxReportView::CRobloxReportView()
    : timer(0)
{
}

// Original 00458b70.
CRobloxReportView::~CRobloxReportView()
{
    setDataModel(boost::shared_ptr<RBX::DataModel>());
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

// Original 00458700 (open, 669 vs 700 bytes): every statement aligns; the original emits a separate release of
// the argument for the early return and tail-merges it into the final release, this build jumps to the common one.
// PARKED (batch 29, measured with the MarshaledListener.h fix in a scratch copy): rejected the whole body inside
// `if (dataModel != this->dataModel)` and the /Oi /Ot flag set (both still 669 B, same first divergence 0045872f).
// The duplicate definition formerly in CRobloxReportViewDataModel.cpp was removed (same body, same result).
void CRobloxReportView::setDataModel(boost::shared_ptr<RBX::DataModel> dataModel)
{
    if (dataModel == this->dataModel)
        return;
    if (this->dataModel) {
        RBX::DataModel::Lock lock(this->dataModel);
        // ServiceProvider::find<RunService>(provider) inline form (null test, member find 00452c80; result unused).
        if (const RBX::ServiceProvider* provider = this->dataModel.get())
            provider->find<RBX::RunService>();
        RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
        RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
        RBX::MarshaledListener<RBX::Instance, RBX::ChildAdded>::detach();
        RBX::MarshaledListener<RBX::Instance, RBX::ChildRemoved>::detach();
        GetReportCtrl().GetRecords()->RemoveAll();
    }
    GetReportCtrl().Populate();
    stats.reset();
    this->dataModel = dataModel;
    if (this->dataModel) {
        RBX::DataModel::Lock lock(dataModel);
        stats = RBX::shared_from<RBX::Instance>(RBX::ServiceProvider::create<RBX::Stats::StatsService>(this->dataModel.get()));
        timer = ::SetTimer(m_hWnd, 1, 333, NULL);
        RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
        RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
        RBX::ServiceProvider::create<RBX::RunService>(this->dataModel.get());
    } else if (m_hWnd) {
        ::KillTimer(m_hWnd, timer);
    }
}

// Original 00456250 (183 B, registry placeholder; vtable of the ChildRemoved listener base, slot 2). Byte-identical
// (relocs masked) once util/MarshaledListener.h compiles (measured against a scratch copy without its stray '}').
// The record's item (+0xa8) is read through the inline const accessor CStatsItemRecord::getItem().
// (The ChildAdded handler 004582f0 is in CRobloxReportViewChildAdded.cpp.)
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

// updateStats 00456c30 and logRecords 00456820 (declared in CRobloxReportView.h since batch 30). Measured in
// batch 29 against a scratch header with that declaration and the util/MarshaledListener.h stray-brace fix:
// updateStats byte-identical (relocs masked); logRecords 1038 = 1038 B. The mfc-noinline-pcxstr include (CString
// conversions through mfc90 #910, as in the target) keeps every other body of this unit identical.

// File-local helpers of the original unit, defined in other native units for now: the timestamp formatter 00456120
// (CRobloxReportViewTime.cpp) and the wall-clock seconds 00455d70 (WF_range_00455d70_00455d70_00455d70.cpp).
CString f(bool includeDate);
double sub_00455d70();

// INFERRED: the benchmark log statics of this unit. Only 00456c30 / 00456820 reference them: 0096dbb1 is a bss bool
// that no code writes (the log is compiled in but off), 00932028 a .data double initialised to -1.0 (first sample
// time), 00931800 a .data float 60.0 (seconds between samples, compared as `* 1.01`), 0096dd84 the FILE*.
static bool benchmarkEnabled = false;      // 0096dbb1
static double benchmarkStart = -1.0;       // 00932028
static float benchmarkInterval = 60.0f;    // 00931800
static FILE* benchmarkFile = NULL;         // 0096dd84

// Original 00456c30 (559 B, registry name updateStats): under the DataModel lock repopulates and redraws the report;
// when the (disabled) benchmark log is on, the first call records the start time and every later call past
// 1.01 * interval opens "c:\roblox_bench_<time>.txt" once (std::exception on failure) and appends the wall time and
// the record tree. The exception message stays a CString temporary converted in the throw expression (EH state 6
// covers it; a named const char* local was rejected: extra frame slot and early destruction).
void CRobloxReportView::updateStats()
{
    RBX::DataModel::Lock lock(dataModel);
    GetReportCtrl().Populate();
    GetReportCtrl().RedrawControl();
    if (benchmarkEnabled) {
        if (benchmarkStart < 0)
            benchmarkStart = sub_00455d70();
        else if (sub_00455d70() - benchmarkStart > benchmarkInterval * 1.01) {
            if (!benchmarkFile) {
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
    for (int i = 0; i < records->GetCount(); ++i) {
        CXTPReportRecord* record = records->GetAt(i);
        CStatsItemRecord::CNameItem* name;
        CStatsItemRecord::CValueItem* value;
        for (int j = 0; j < record->GetItemCount(); ++j) {
            CXTPReportRecordItem* item = record->GetItem(j);
            if (dynamic_cast<CStatsItemRecord::CNameItem*>(item))
                name = dynamic_cast<CStatsItemRecord::CNameItem*>(item);
            if (dynamic_cast<CStatsItemRecord::CValueItem*>(item))
                value = dynamic_cast<CStatsItemRecord::CValueItem*>(item);
        }
        if (value->GetCaption(NULL) != "" && name->GetCaption(NULL) != "Render" && name->GetCaption(NULL) != "Sound") {
            CString line = indent + name->GetCaption(NULL) + " = " + value->GetCaption(NULL) + "\n";
            fprintf(benchmarkFile, "%s", (LPCSTR)line);
        }
        if (name->GetCaption(NULL) != "Render" && name->GetCaption(NULL) != "Sound") {
            if (CXTPReportRecords* children = record->GetChilds())
                logRecords(children, indent + name->GetCaption(NULL) + "::");
        }
    }
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>::EventData *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>::EventData *> >;


// INFERRED: global holding the declared Name's address at 0x00973ec4
extern const RBX::Name* g_00973ec4;

extern "C" void fn_007f2bd0()
{
    g_00973ec4 = &RBX::Name::declare("Name", 3000);
}

// CRobloxReportView::setDataModel 00458700 lives in CRobloxReportView.cpp (this unit held a duplicate copy until
// batch 29); this unit keeps the template members below.

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>;
template class RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Instance,RBX::ChildAdded> *,std::allocator<RBX::Listener<RBX::Instance,RBX::ChildAdded> *> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Instance,RBX::ChildRemoved> *,std::allocator<RBX::Listener<RBX::Instance,RBX::ChildRemoved> *> >;
template class std::_Vector_const_iterator<RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>::EventData *> >;
template class std::_Vector_const_iterator<RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>::EventData *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Instance,RBX::ChildAdded> *,std::allocator<RBX::Listener<RBX::Instance,RBX::ChildAdded> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Instance,RBX::ChildRemoved> *,std::allocator<RBX::Listener<RBX::Instance,RBX::ChildRemoved> *> >;
template class std::_Vector_iterator<RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>::EventData *> >;
template class std::_Vector_iterator<RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>::EventData *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::ChildAdded> *,std::allocator<RBX::Listener<RBX::Instance,RBX::ChildAdded> *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::ChildRemoved> *,std::allocator<RBX::Listener<RBX::Instance,RBX::ChildRemoved> *> >;
template class std::vector<RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>::EventData *> >;
template class std::vector<RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::ChildRemoved,RBX::Instance,RBX::ChildRemoved>::EventData *> >;

// Original 00457ca0 (621 B): CXTPReportRecord 006d7fd0, MutexRef 00554810 at +0x9c, the two listener bases,
// the item shared_ptr at +0xa8, two record items (operator new(0x88) 006c81f0, AddItem 006d8070) and the
// ChildAdded / ChildRemoved listener registration on the item under a DataModel::Lock (00411b40 / 005773c0).
CRobloxReportView::CStatsItemRecord::CStatsItemRecord(boost::shared_ptr<RBX::Stats::Item> item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel)
    , item(item)
{
    AddItem(new CNameItem(item.get(), dataModel));
    AddItem(new CValueItem(item.get(), dataModel));
    RBX::DataModel::Lock lock(dataModel);
    RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
    RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

// Original 004564a0 (197 B): CNameItem constructor, operator new(0x88) site in 00457ca0. MutexRef(dataModel)
// 00554810 at +0x7c first, then CXTPReportRecordItem 006c7340, vptr 008184a4 (RTTI
// .?AVCNameItem@CStatsItemRecord@CRobloxReportView@@), item pointer at +0x84; the by-value dataModel argument is
// released at the end.
CRobloxReportView::CStatsItemRecord::CNameItem::CNameItem(RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel)
    , item(item)
{
}

// Original 00456620 (197 B): CValueItem constructor, the same shape as CNameItem's with vptr 008185f4.
CRobloxReportView::CStatsItemRecord::CValueItem::CValueItem(RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel)
    , item(item)
{
}

// Original 004581a0 (335 B, vtable 00818a5c slot 2, this = the ChildAdded listener base at +0x54): a child Stats
// item added under this record's item gets its own child record (boost::shared_dynamic_cast 00456ee0, operator
// new(0xb0), constructor 00457ca0 with the record's MutexRef DataModel at +0x9c, GetChilds 006d8180, Add 006d7ca0).
void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildAdded event)
{
    boost::shared_ptr<RBX::Stats::Item> child = boost::shared_dynamic_cast<RBX::Stats::Item>(event.child);
    if (child)
        GetChilds()->Add(new CStatsItemRecord(child, dataModel));
}

// Original 00457f30 (181 B, vtable 00818a48 slot 2, this = the ChildRemoved listener base at +0x78): removes the
// child record whose item (+0xa8) is the removed instance, scanning GetChilds() (006d8180) from the end
// (GetCount 006da050, GetAt 006d7920, RemoveAt 006d7cd0).
// The item is read through the inline const accessor getItem() (CRobloxReportView.h): a direct `item.get()` gave
// `add eax,0xa8; mov eax,[eax]` (182 B) where the target has `mov eax,[eax+0xa8]` (181 B). Rejected earlier:
// `item == event.child` (shared_ptr operator==), a const CStatsItemRecord* cast.
void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
    for (int i = GetChilds()->GetCount() - 1; i >= 0; --i) {
        if (static_cast<CStatsItemRecord*>(GetChilds()->GetAt(i))->getItem() == event.child.get()) {
            GetChilds()->RemoveAt(i);
            break;
        }
    }
}

// The two bodies below use the declarations added to CRobloxReportView.h in batch 30 (~CStatsItemRecord,
// CNameItem::GetCaption). This unit compiles only once util/MarshaledListener.h loses its stray '}'.

// Original 00457ff0 (347 B): CStatsItemRecord destructor. Vptr stores 00818a74 / 00818a5c (+0x54) / 00818a48
// (+0x78), then under a DataModel::Lock of the MutexRef base (+0x9c) disconnects both listener bases from the item
// (Notifier disconnect 005e5a80 on item+0x24 / item+0x44); members and bases are destroyed afterwards (item +0xa8,
// ~MarshaledListener 004578f0 / 004577e0, MutexRef +0x9c, ~CXTPReportRecord 006d8100).
CRobloxReportView::CStatsItemRecord::~CStatsItemRecord()
{
    RBX::DataModel::Lock lock(dataModel);
    RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
    RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

// Original 00456570 (164 B): CNameItem::GetCaption (vtable 008184a4 slot 27, the CValueItem::GetCaption 00456770
// shape): under a DataModel::Lock of the MutexRef base (+0x7c) returns the item's Instance name (+0x110) as a CString
// (MSVCP90 c_str, mfc90 #310).
CString CRobloxReportView::CStatsItemRecord::CNameItem::GetCaption(CXTPReportColumn*)
{
    RBX::DataModel::Lock lock(dataModel);
    return CString(item->getName().c_str());
}
