// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/BasicMouseTools.h"
#include "tool/FlatTool.h"
#include "StandardVerbs.h"
#include <typeinfo>

namespace RBX
{
	template<class Tool, class Base>
	bool TToolVerb<Tool, Base>::isChecked() const
	{
		MouseCommand* command = dataModel->getWorkspace()->getCurrentMouseCommand();
		if (command)
			return typeid(Tool) == typeid(*command);
		return false;
	}

	template bool TToolVerb<CloneTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<FlatTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<GameTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<GrabTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<HammerTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<LaserTool, RunStateVerb>::isChecked() const;
}
