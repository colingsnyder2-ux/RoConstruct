// =============================================================================
// CRobloxReportView.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CRobloxReportView.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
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
// PARKED (measured with the MarshaledListener.h fix in a scratch copy): rejected the whole body inside
// `if (dataModel != this->dataModel)` and the /Oi /Ot flag set (both still 669 B, same first divergence 0045872f).
// The duplicate definition formerly in CRobloxReportViewDataModel.cpp was removed (same body, same result).
// setDataModel (00458700): body supplied by the exact-match recovery unit.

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

// updateStats 00456c30 and logRecords 00456820 (declared in CRobloxReportView.h). Measured in
// against a scratch header with that declaration and the util/MarshaledListener.h stray-brace fix:
// updateStats byte-identical (relocs masked); logRecords 1038 = 1038 B. The mfc-noinline-pcxstr include (CString
// conversions through mfc90 #910, as in the target) keeps every other body of this unit identical.

// File-local helpers of the original unit, defined in other native units for now: the timestamp formatter 00456120
// (CRobloxReportViewTime.cpp) and the wall-clock seconds 00455d70 (WF_range_00455d70_00455d70_00455d70.cpp).
CString f(bool includeDate);
double getLocalTimeOfDay();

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
            benchmarkStart = getLocalTimeOfDay();
        else if (getLocalTimeOfDay() - benchmarkStart > benchmarkInterval * 1.01) {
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

// ---- merged from CRobloxReportViewChildRemovedV3.cpp ----
void CRobloxReportView::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
    CXTPReportRecords* records = GetReportCtrl().GetRecords();
    for (int i = records->GetCount() - 1; i >= 0; --i) {
        if (static_cast<CStatsItemRecord*>(records->GetAt(i))->getItem() == event.child.get()) {
            records->RemoveAt(i);
            break;
        }
    }
}
