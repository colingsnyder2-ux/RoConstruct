// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "axis-vector-negation/G3D/Vector3.h"
#include "v8datamodel/Workspace.h"
#include "tool/AxisMoveTool.h"
#include "AppDraw/DrawAdorn.h"

namespace RBX
{
	void AxisMoveTool::render3dAdorn(Adorn* adorn)
	{
		Extents box;
		if (bounds(box))
		{
			G3D::CoordinateFrame frame(box.center());
			G3D::Vector3 size = box.size();
			DrawAdorn::handles3d(
			    size, frame, adorn, HANDLE_MOVE, workspace->getGCamera().getCoordinateFrame().translation);
		}
	}
}
