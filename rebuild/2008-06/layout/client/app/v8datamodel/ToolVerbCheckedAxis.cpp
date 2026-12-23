// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/AxisMoveTool.h"
#include "StandardVerbs.h"
#include <typeinfo>

namespace RBX
{
template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const {
    MouseCommand* command = dataModel->getWorkspace()->getCurrentMouseCommand();
    if (command) return typeid(Tool) == typeid(*command);
    return false;
}
}

namespace RBX {
template bool TToolVerb<AxisMoveTool, RunStateVerb>::isChecked() const;
}
