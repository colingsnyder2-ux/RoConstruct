// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00581920 PrimaryControllerCommand::doIt hand-written (body from ControllerActions.cpp)
#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"

namespace RBX {
inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);

void PrimaryControllerCommand::doIt(IDataState* state)
{
    applyController(1);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}
}
