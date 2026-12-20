// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/datamodel-2008 /I{headers}/variants/instance-ancestor-inline /I{headers}/variants/slingshot-load
// 2008-06 Tool::dropAll(ModelInstance*) 005fdfa0 (54 B). Caller: DataModel::processAccelerators 00575890 (Backspace key).
// Body: workspace = Workspace::findWorkspace(character) (005a3380 -> 00491e50); while (first Tool child, 005fdf00) tool->setParent(workspace) (0055a8f0).
#include "v8datamodel/DataModel.h"
#include "util/ContentProvider.h"
#include "metadata-load/v8xml/SerializerV2.h"
#include "util/Http.h"
#include "gui/GuiEvent.h"
#include "util/RunStateOwner.h"
#include "Network/Players.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Tool.h"

namespace RBX {
void Tool::dropAll(ModelInstance* character)
{
    if (Workspace* workspace = Workspace::findWorkspace(character))
        while (Tool* tool = character->findFirstChildOfType<Tool>())
            tool->setParent(workspace);
}
}
