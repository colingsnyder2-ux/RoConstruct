// AxisMoveTool.cpp
// Studio tool that drags the selection along a single axis using move handles.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "axis-vector-negation/G3D/Vector3.h"
#include "v8datamodel/Workspace.h"
#include "tool/AxisMoveTool.h"
#include "AppDraw/DrawAdorn.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveGrid.h"
#include "v8datamodel/Selection.h"
#include "humanoid/Humanoid2008.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	char sAxisMoveTool[] = "AxisMove";

	// Draws 3D move handles around the selection.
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

	AxisMoveTool::AxisMoveTool(Workspace* w)
	    : Named<ArrowToolBase, sAxisMoveTool>(w),
	      cursor("ArrowCursor"),
	      dragging(false)
	{
	}

	MouseCommand* AxisMoveTool::isSticky() const
	{
		return new AxisMoveTool(workspace);
	}

	// Starts dragging after a small mouse movement, then moves parts along the chosen axis.
	void AxisMoveTool::onMouseMove(const UIEvent& event)
	{
		if (!dragging && (G3D::Vector2(event.mousePosition) - G3D::Vector2(mouseDownView)).length() > 4.0f)
		{
			ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
			megaDragger.reset(new MegaDragger(0, selection->items(), workspace));
			megaDragger->startDragging();
			megaDragger->alignAndCleanParts();
			dragging = true;
		}
		if (dragging && megaDragger->anyDragPartAlive())
		{
			G3D::Vector3 hit = Math::closestPointOnRay(dragRay, getUnitMouseRay(event));
			hit = Math::toGrid(hit, axisMoveGrid());
			G3D::Vector3 delta = Math::toGrid(hit - dragPoint, axisMoveGrid());
			if (delta != G3D::Vector3::zero())
			{
				megaDragger->continueDragging();
				G3D::Vector3 moved = megaDragger->safeMoveAlongLine(delta);
				if (moved != G3D::Vector3::zero())
					dragPoint = Math::toGrid(dragPoint + moved, axisMoveGrid());
			}
		}
	}

	// Begins an axis drag when a handle is clicked, recording the axis and start point.
	MouseCommand* AxisMoveTool::onMouseDown(const UIEvent& event)
	{
		G3D::Vector3 point;
		NormalId face;
		if (hitHandle(event, point, face))
		{
			mouseDownView = event.mousePosition;
			axis = face % 3;
			dragPoint = Math::toGrid(point, axisMoveGrid());
			dragRay = G3D::Ray::fromOriginAndDirection(dragPoint, normalIdToVector3(face));
			capture();
			return this;
		}
		return ArrowToolBase::onMouseDown(event);
	}

	// Draws the 2D handle overlay.
	void AxisMoveTool::render2d(Adorn* adorn)
	{
		Extents box;
		if (bounds(box))
		{
			G3D::CoordinateFrame frame(box.center());
			G3D::Vector3 size = box.size();
			DrawAdorn::handles2d(size, frame, workspace->getGCamera(), adorn, G3D::Color3::orange());
		}
	}

	// Picks the drag or resize cursor according to what is under the mouse.
	void AxisMoveTool::onMouseIdle(const UIEvent& event)
	{
		ArrowToolBase::onMouseIdle(event);
		if (captured())
			cursor = "DragCursor";
		else
		{
			G3D::Vector3 point;
			NormalId face;
			if (hitHandle(event, point, face))
				cursor = "ResizeCursor";
			else
				cursor = ArrowToolBase::getCursorName();
		}
	}
}
