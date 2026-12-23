// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
#include "tool/FlatTool.h"
#include "v8datamodel/Surface.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "StandardVerbs.h"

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
