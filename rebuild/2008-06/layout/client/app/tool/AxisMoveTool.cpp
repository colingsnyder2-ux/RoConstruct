// AxisMoveTool.cpp
// Studio tool that drags the selection along a single axis using move handles.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "axis-vector-negation/G3D/Vector3.h"
#include "v8datamodel/Workspace.h"
#include "tool/AxisMoveTool.h"
#include "AppDraw/DrawAdorn.h"
#include "tool/MegaDragger.h"
namespace RBX { inline const G3D::Vector3& axisMoveGrid() { static G3D::Vector3 v(1.0f, 0.4f, 1.0f); return v; } }
#include "v8datamodel/Selection.h"
#include "humanoid/Humanoid.h"
#include "v8tree/ServiceFind.h"

#include "tool/GroupDragTool.h"
#include "tool/Dragger.h"
#include "StandardVerbs.h"
#include "util/ExponentialRunningAverage.h"
#include "tool/PartDragTool.h"
#include "tool/RunDragger.h"
#include "v8datamodel/PartInstance.h"
#include "util/Units.h"
#include "humanoid/HumanoidForceLimits.h"
#include "CameraHistory.h"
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

	char sGroupDragTool[] = "GroupDragTool";

	template <>
	struct NativeToolText<GroupDragTool>
	{
		static const char* get()
		{
			return sGroupDragTool;
		}
	};

	GroupDragTool::GroupDragTool(PartInstance* mousePart, const G3D::Vector3&,
	    const std::vector<boost::weak_ptr<PartInstance> >& partArray, Workspace* workspace)
	    : Named<MouseCommand, sGroupDragTool>(workspace), dragging(false)
	{
		megaDragger.reset(new MegaDragger(mousePart, partArray, static_cast<RootInstance*>(workspace)));
	}

	GroupDragTool::~GroupDragTool() {}

	const std::string GroupDragTool::getCursorName() const
	{
		return dragging ? "GrabRotateCursor" : "DragCursor";
	}

	// While dragging, rotates, tilts or nudges the group according to the key pressed.
	MouseCommand* GroupDragTool::onKeyDown(const UIEvent& uiEvent)
	{
		if (dragging)
		{
			switch (uiEvent.key)
			{
				case SDLK_r:
					megaDragger->safeRotate(Math::matrixRotateY());
					break;
				case SDLK_t:
					megaDragger->safeRotate(Math::matrixTiltZ());
					break;
			}
			return this;
		}
		return NULL;
	}

	// Remembers the press position and captures the mouse.
	MouseCommand* GroupDragTool::onMouseDown(const UIEvent& uiEvent)
	{
		downPoint = uiEvent.mousePosition;
		capture();
		return this;
	}

	// Moves the dragged group by the grid-snapped distance the cursor travelled on the ground plane.
	void GroupDragTool::onMouseIdle(const UIEvent& uiEvent)
	{
		G3D::Vector3 hit;

		if (captured() && dragging && megaDragger->mousePartAlive() &&
		    Math::intersectRayPlane(
		        getSearchRay(uiEvent), G3D::Plane(G3D::Vector3::unitY(), G3D::Vector3::zero()), hit))
		{
			hit = megaDragger->hitObjectOrPlane(uiEvent);
			megaDragger->continueDragging();

			G3D::Vector3 hitSnapped = Dragger::toGrid(hit);
			G3D::Vector3 delta = Dragger::toGrid(hitSnapped - lastHit);
			lastHit = hitSnapped;

			megaDragger->safeMoveYDrop(delta);
		}
	}

	// Starts the group drag once the mouse moves more than four pixels, then updates it.
	void GroupDragTool::onMouseMove(const UIEvent& uiEvent)
	{
		if (!dragging && (G3D::Vector2(uiEvent.mousePosition) - downPoint).length() > 4.0f)
		{
			dragging = true;

			megaDragger->startDragging();
			megaDragger->alignAndCleanParts();
			lastHit = megaDragger->hitObjectOrPlane(uiEvent);
		}

		onMouseIdle(uiEvent);
	}

	// Finishes the drag, records an undo point and releases the mouse.
	MouseCommand* GroupDragTool::onMouseUp(const UIEvent&)
	{
		if (dragging)
		{
			megaDragger->finishDragging();
			dragging = false;
			recordCameraHistory(getName().c_str(), workspace);
		}
		releaseCapture();
		return NULL;
	}

	template <>
	const Name& Named<MouseCommand, sGroupDragTool>::getName() const
	{
		return NativeToolName<GroupDragTool>::get();
	}

	void floatERA::reset()
	{
		avg = 0.0f;
	}

	float floatERA::pushAndGetAverage(float value)
	{
		avg = (value - avg) * weight + avg;
		return avg;
	}

	float floatERA::getAverage()
	{
		return avg;
	}

	// Clears the running average to zero.
	void Vector3ERA::reset()
	{
		z = 0.0f;
		y = 0.0f;
		x = 0.0f;
	}

	// Blends a new sample into the weighted running average and returns it.
	G3D::Vector3 Vector3ERA::pushAndGetAverage(G3D::Vector3 value)
	{
		x = (value.x - x) * weight + x;
		y = (value.y - y) * weight + y;
		z = (value.z - z) * weight + z;
		return G3D::Vector3(x, y, z);
	}

	G3D::Vector3 Vector3ERA::getAverage()
	{
		return G3D::Vector3(x, y, z);
	}

	char sPartDragTool[] = "PartDragTool";

	template <>
	struct NativeToolText<PartDragTool>
	{
		static const char* get()
		{
			return sPartDragTool;
		}
	};

	// Sets up a single-part drag with a surface-snapping dragger and an optional decal.
	PartDragTool::PartDragTool(
	    PartInstance* part, const G3D::Vector3& point, Workspace* workspace, boost::shared_ptr<Instance> decal)
	    : Named<MouseCommand, sPartDragTool>(workspace), dragDecal(decal), dragging(false), hitWorld(point)
	{
		runDragger.reset(new RunDragger);
		std::vector<PVInstance*> items;
		items.push_back(part);
		megaDragger.reset(new MegaDragger(part, items, static_cast<RootInstance*>(workspace)));
	}

	PartDragTool::~PartDragTool() {}

	// Remembers the press position and captures the mouse.
	MouseCommand* PartDragTool::onMouseDown(const UIEvent& uiEvent)
	{
		downPoint = uiEvent.mousePosition;
		capture();
		return this;
	}

	// Keeps the dragged part snapped to whatever is under the cursor.
	void PartDragTool::onMouseIdle(const UIEvent& uiEvent)
	{
		if (captured() && dragging && megaDragger->mousePartAlive())
		{
			megaDragger->continueDragging();
			runDragger->snap(getUnitMouseRay(uiEvent));
		}
	}

	// Treats movement beyond four pixels as a drag, otherwise just updates.
	void PartDragTool::onMouseMove(const UIEvent& uiEvent)
	{
		if ((G3D::Vector2(uiEvent.mousePosition) - downPoint).length() > 4.0f)
			onMouseDelta(uiEvent);
		else
			onMouseIdle(uiEvent);
	}

	template <>
	const Name& Named<MouseCommand, sPartDragTool>::getName() const
	{
		return NativeToolName<PartDragTool>::get();
	}

	G3D::Vector3 Units::kmsAccelerationToRbx(const G3D::Vector3& kmsAccel)
	{
		return kmsAccel * 20.0f;
	}

	float Units::kmsForceToRbx(float kmsForce)
	{
		return kmsForce * 20.0f;
	}

	// Starts dragging the part on first real movement, then updates it.
	void PartDragTool::onMouseDelta(const UIEvent& uiEvent)
	{
		if (!dragging && megaDragger->mousePartAlive())
		{
			dragging = true;

			megaDragger->startDragging();
			runDragger->init(workspace, megaDragger->getMousePart(), hitWorld);
		}

		onMouseIdle(uiEvent);
	}

	// Rotates or tilts the part on key press while the tool is in use.
	MouseCommand* PartDragTool::onKeyDown(const UIEvent& uiEvent)
	{
		if (megaDragger->mousePartAlive())
		{
			if (dragging)
			{
				switch (uiEvent.key)
				{
					case SDLK_r:
						runDragger->rotatePart(megaDragger->getMousePart().lock().get());
						break;
					case SDLK_t:
						runDragger->tiltPart(megaDragger->getMousePart().lock().get(),
						    workspace->getCamera()->getCameraCoordinateFrame());
						break;
				}
			}
			return this;
		}
		return NULL;
	}

	void PartDragTool::render3dAdorn(Adorn* adorn)
	{
		if (megaDragger->mousePartAlive())
			megaDragger->getMousePart().lock()->render3dSelect(adorn, SELECT_NORMAL);
	}

	G3D::Vector3 HUMAN::maxMoveForce()
	{
		static G3D::Vector3 v(1000.0f, 10000.0f, 1000.0f);
		return v;
	}

	G3D::Vector3 HUMAN::minMoveForce()
	{
		static G3D::Vector3 value(-1000.0f, 0.0f, -1000.0f);
		return value;
	}

	// Finishes a drag with a final snap, or places the decal if one is being dragged.
	MouseCommand* PartDragTool::onMouseUp(const UIEvent& uiEvent)
	{
		if (dragging)
		{
			if (megaDragger->mousePartAlive())
				runDragger->snap(getUnitMouseRay(uiEvent));
			megaDragger->finishDragging();
			dragging = false;
			recordCameraHistory(getName().c_str(), workspace);
		}
		else if (dragDecal)
		{
			ServiceClient<Selection> selection(workspace);
			selection->clearSelection();
			Selection* selected = selection.operator->();
			selected->addToSelection(dragDecal.get());
		}
		releaseCapture();
		return NULL;
	}
}
