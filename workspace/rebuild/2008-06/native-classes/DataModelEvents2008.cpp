// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native DataModel::onChildAdded 00575750 and DataModel::onEvent(RunService, RunTransition) 00575840 (inactive).
// Same logic as the 2007 donor DataModel.cpp:82/96 (read for evidence): a NetworkClient child locks play mode and nulls the
// workspace mouse command; run-state transitions drive the workspace (RS_RUNNING -> start, RS_PAUSED -> stop, back to
// RS_NORMAL from running -> reset). The 2008 onEvent first tests the flag at +0x259 (renderEnabled) and has no TimeState.
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/RunStateOwner.h"

namespace RBX
{
	// dedup: RBX::DataModel::onChildAdded defined in client_app_v8datamodel_DataModel.cpp.obj













	// dedup: RBX::DataModel::onEvent defined in client_app_v8datamodel_DataModel.cpp.obj


















}
