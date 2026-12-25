// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ToolsPart.h"

namespace RBX
{
	PartTool::PartTool(Workspace* workspace) : MouseCommand(workspace) {}

	void PartTool::onMouseHover(const RBX::UIEvent& input)
	{
		partInstance = RBX::shared_from<RBX::PartInstance>(getPart(input, NULL));
	}

	void PartTool::render3dAdorn(Adorn* adorn)
	{
		if (partInstance)
			partInstance->render3dSelect(adorn, SELECT_NORMAL);
	}
}
