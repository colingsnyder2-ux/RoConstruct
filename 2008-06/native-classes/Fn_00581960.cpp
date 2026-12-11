// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00581960 SecondaryControllerCommand::doIt hand-written (body from ControllerActions.cpp)
#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"

namespace RBX {
inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);

void SecondaryControllerCommand::doIt(IDataState* state)
{
    applyController(2);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}
}
