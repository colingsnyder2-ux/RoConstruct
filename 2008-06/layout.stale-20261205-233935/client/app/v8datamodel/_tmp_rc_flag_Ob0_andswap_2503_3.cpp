// =============================================================================
// _tmp_rc_flag_Ob0_andswap_2503_3.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/_tmp_rc_flag_Ob0_andswap_2503_3.cpp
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

#include "v8datamodel/DataModel.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "reflection/signal.h"

namespace RBX
{
	// INFERRED: Service.h only forward-declares the ServiceProvider Closing event; the target passes it as one
	class Closing
	{
	};

	// INFERRED: the DataModel unit's "Close" signal descriptor (dword 00974fc8, vtable 008300a4
	Reflection::SignalDesc<DataModel, void()> event_Closing("Close"); // INFERRED: defined here (no other DataModel source defines it): dword 00974fc8, dynamic initializer 007f36a0

	void DataModel::closeDataModel(boost::shared_ptr<DataModel> dataModel, bool joinRunThread)
	{
		boost::shared_ptr<RunService> runService;
		{
			DataModel::Lock lock(dataModel);

			if (ChangeHistoryService* changeHistory = ServiceProvider::find<ChangeHistoryService>(dataModel.get()))
				changeHistory->setEnabled(false);

			dataModel->renderEnabled = false;
			runService = dataModel->runService;
			runService->requestStop();
		}

		if (runService && joinRunThread)
			runService->stop();

		{
			DataModel::Lock lock(dataModel);

			// INFERRED: the donor calls the DataModel inline raiseClose() here (raise Closing, then fire event_Closing
			DataModel* model = dataModel.get();
			model->Notifier<ServiceProvider, Closing>::raise(Closing());
			event_Closing.fire(model);

			dataModel->clearContents();
			dataModel->removeAllChildren();
			dataModel->clearServices();
		}
	}
}
