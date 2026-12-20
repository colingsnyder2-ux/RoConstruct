// =============================================================================
// CRobloxReportView_setDataModel.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CRobloxReportView_setDataModel.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "CRobloxDoc.h"

void CRobloxReportView::setDataModel(boost::shared_ptr<RBX::DataModel> dataModel)
{
	if (dataModel == this->dataModel)
		return;
	if (this->dataModel) {
		RBX::DataModel::Lock lock(this->dataModel);
		if (const RBX::ServiceProvider* provider = this->dataModel.get())
			provider->find<RBX::RunService>();
		RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
		RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(
			stats,
			static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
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
		RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(
			stats,
			static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
		RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
		RBX::ServiceProvider::create<RBX::RunService>(this->dataModel.get());
	} else if (m_hWnd) {
		::KillTimer(m_hWnd, timer);
	}
}
