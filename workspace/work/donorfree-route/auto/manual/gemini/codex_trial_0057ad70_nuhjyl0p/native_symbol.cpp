// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8datamodel/DataModel.h"
#include "util/RunStateOwner.h"

namespace RBX {
DataModel::~DataModel()
{
    if (runService)
        runService->Notifier<RunService, RunTransition>::removeListener(this);
}
}
