// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/GroupDragTool.h"
#include "v8datamodel/Workspace.h"
#include "tool/Dragger.h"
#include "StandardVerbs.h"
#include "util/ExponentialRunningAverage.h"
#include "tool/PartDragTool.h"
#include "tool/RunDragger.h"
#include "v8datamodel/PartInstance.h"
#include "util/Units.h"
#include "tool/MegaDragger.h"
#include "v8datamodel/Selection.h"
#include "AppUnit664/HumanoidForceLimits.h"

namespace RBX
{
	void recordCameraHistory(const char*, const Instance*);

	char sGroupDragTool[] = "GroupDragTool";

	template<>
	struct NativeToolText<GroupDragTool>
	{
		static const char* get() { return sGroupDragTool; }
	};

	GroupDragTool::GroupDragTool(PartInstance* mousePart, const G3D::Vector3&,
	    const std::vector<boost::weak_ptr<PartInstance> >& partArray, Workspace* workspace)
	    : Named<MouseCommand, sGroupDragTool>(workspace),
	      dragging(false)
	{
		megaDragger.reset(new MegaDragger(mousePart, partArray, static_cast<RootInstance*>(workspace)));
	}

	GroupDragTool::~GroupDragTool() {}

	const std::string GroupDragTool::getCursorName() const
	{
		return dragging ? "GrabRotateCursor" : "DragCursor";
	}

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

	MouseCommand* GroupDragTool::onMouseDown(const UIEvent& uiEvent)
	{
		downPoint = uiEvent.mousePosition;
		capture();
		return this;
	}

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

	template<>
	const Name& Named<MouseCommand, sGroupDragTool>::getName() const
	{
		return NativeToolName<GroupDragTool>::get();
	}

	void floatERA::reset() // 00666240
	{
		avg = 0.0f;
	}

	float floatERA::pushAndGetAverage(float value) // 00666250
	{
		avg = (value - avg) * weight + avg;
		return avg;
	}

	float floatERA::getAverage() // 00666270
	{
		return avg;
	}

	void Vector3ERA::reset() // 00666280: stores +0xc, +8, +4 in that order
	{
		z = 0.0f;
		y = 0.0f;
		x = 0.0f;
	}

	G3D::Vector3 Vector3ERA::pushAndGetAverage(G3D::Vector3 value) // 00666290
	{
		x = (value.x - x) * weight + x;
		y = (value.y - y) * weight + y;
		z = (value.z - z) * weight + z;
		return G3D::Vector3(x, y, z);
	}

	G3D::Vector3 Vector3ERA::getAverage() // 006662d0
	{
		return G3D::Vector3(x, y, z);
	}
}

// ---- END AppUnit660_2008ERA.cpp ----

// ---- END AppUnit660_2008GroupDragTool.cpp ----

namespace RBX
{
	void recordCameraHistory(const char*, const Instance*);

	char sPartDragTool[] = "PartDragTool";

	template<>
	struct NativeToolText<PartDragTool>
	{
		static const char* get() { return sPartDragTool; }
	};

	PartDragTool::PartDragTool(
	    PartInstance* part, const G3D::Vector3& point, Workspace* workspace, boost::shared_ptr<Instance> decal)
	    : Named<MouseCommand, sPartDragTool>(workspace),
	      dragDecal(decal),
	      dragging(false),
	      hitWorld(point)
	{
		runDragger.reset(new RunDragger);
		std::vector<PVInstance*> items;
		items.push_back(part);
		megaDragger.reset(new MegaDragger(part, items, static_cast<RootInstance*>(workspace)));
	}

	PartDragTool::~PartDragTool() {}

	MouseCommand* PartDragTool::onMouseDown(const UIEvent& uiEvent)
	{
		downPoint = uiEvent.mousePosition;
		capture();
		return this;
	}

	void PartDragTool::onMouseIdle(const UIEvent& uiEvent)
	{
		if (captured() && dragging && megaDragger->mousePartAlive())
		{
			megaDragger->continueDragging();
			runDragger->snap(getUnitMouseRay(uiEvent));
		}
	}

	void PartDragTool::onMouseMove(const UIEvent& uiEvent)
	{
		if ((G3D::Vector2(uiEvent.mousePosition) - downPoint).length() > 4.0f)
			onMouseDelta(uiEvent);
		else
			onMouseIdle(uiEvent);
	}

#ifdef DEFINE_PENDING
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
					runDragger->tiltPart(
					    megaDragger->getMousePart().lock().get(), workspace->getCamera()->getCameraCoordinateFrame());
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
#endif

	template<>
	const Name& Named<MouseCommand, sPartDragTool>::getName() const
	{
		return NativeToolName<PartDragTool>::get();
	}
}

// ---- END AppUnit660_2008PartDragTool.cpp ----

namespace RBX
{
	G3D::Vector3 Units::kmsAccelerationToRbx(const G3D::Vector3& kmsAccel) // 00660180
	{
		return kmsAccel * 20.0f;
	}

	float Units::kmsForceToRbx(float kmsForce) // 006601b0
	{
		return kmsForce * 20.0f;
	}
}

// ---- END AppUnit660_2008Units.cpp ----

namespace RBX
{
	void recordCameraHistory(const char*, const Instance*);

	extern char sPartDragTool[];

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
					runDragger->tiltPart(
					    megaDragger->getMousePart().lock().get(), workspace->getCamera()->getCameraCoordinateFrame());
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

	void recordCameraHistory(const char*, const Instance*);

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

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::PVInstance*> >;
template class std::_Vector_const_iterator<RBX::PVInstance*, std::allocator<RBX::PVInstance*> >;
template class std::_Vector_iterator<RBX::PVInstance*, std::allocator<RBX::PVInstance*> >;
template class std::auto_ptr<RBX::RunDragger>;
template class std::vector<RBX::PVInstance*, std::allocator<RBX::PVInstance*> >;
