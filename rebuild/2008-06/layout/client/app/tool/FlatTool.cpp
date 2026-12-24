// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "tool/FlatTool.h"

namespace RBX
{
	char sFlatTool[] = "FlatTool";

	const std::string FlatTool::getCursorName() const
	{
		return "FlatCursor";
	}

	MouseCommand* FlatTool::isSticky() const
	{
		return new FlatTool(workspace);
	}

	void FlatTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->flat();
		surface->getPartInstance()->join();
	}

}
