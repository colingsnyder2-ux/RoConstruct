// =============================================================================
// PartDragTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/PartDragTool.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Inactive native recovery of the RBX::PartDragTool unit 006659a0..00666238 (2008-06) against the committed native
// tool/PartDragTool.h (read-only). Layout evidence: DragTool::onMouseDown 006605c0 news 0x44 for the constructor
// 00665f20; MouseCommand base 0x1c bytes (MouseCommand(Workspace*) 006159f0); runDragger +0x1c and megaDragger +0x20
// (auto_ptrs destroyed in that reverse order by ~PartDragTool 00665bd0: ~MegaDragger 0060e700, ~RunDragger 0066c400),
// dragDecal shared_ptr +0x24/+0x28 (released first), downPoint +0x2c, dragging +0x34, hitWorld +0x38; RTTI
// .?AVPartDragTool@RBX@@ vtable 0084cbb4 with the IRenderable base vtable 0084cb9c at +4.
// Named<MouseCommand, sPartDragTool>::getName 00665f00 call_once's the thunk 00665af0 of the function-local Name
// declare 00665a30 (sPartDragTool 0096265c, "PartDragTool"); the helper names come from StandardVerbs.h (codegen
// analogs). See tests/record_native_app_unit660_2008.py.
#include "tool/PartDragTool.h"
#include "tool/RunDragger.h"
#include "tool/MegaDragger.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "StandardVerbs.h"

namespace RBX
{
	// 0058c5c0: commits a ChangeHistoryService waypoint (not declared in a shared header; same local declaration as
	// AxisMoveToolMethods.cpp / CSelectionTreeCtrl.cpp).
	void recordCameraHistory(const char*, const Instance*);

	char sPartDragTool[] = "PartDragTool";

	template<> struct NativeToolText<PartDragTool>
	{
		static const char* get() { return sPartDragTool; }
	};

	// 00665f20: new(0x70) RunDragger (0066c900), then new(0x2c) MegaDragger(part, items, workspace) (0060e540, the
	// std::vector<PVInstance*> overload).
	PartDragTool::PartDragTool(PartInstance* part, const G3D::Vector3& point, Workspace* workspace, boost::shared_ptr<Instance> decal)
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

	PartDragTool::~PartDragTool()
	{
	}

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

	// These three bodies call the inline MegaDragger::getMousePart (tool/MegaDragger.h), which this unit emits out of
	// line at 00665aa0 (returns the weak_ptr copy: weak count +8 incremented).
	// 00665b00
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

	// 00665ce0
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
					runDragger->tiltPart(megaDragger->getMousePart().lock().get(), workspace->getCamera()->getCameraCoordinateFrame());
					break;
				}
			}
			return this;
		}
		return NULL;
	}

	// 00665e20
	void PartDragTool::render3dAdorn(Adorn* adorn)
	{
		if (megaDragger->mousePartAlive())
			megaDragger->getMousePart().lock()->render3dSelect(adorn, SELECT_NORMAL);
	}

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

	template<> const Name& Named<MouseCommand, sPartDragTool>::getName() const
	{
		return NativeToolName<PartDragTool>::get();
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::PVInstance *> >;
template class std::_Vector_const_iterator<RBX::PVInstance *,std::allocator<RBX::PVInstance *> >;
template class std::_Vector_iterator<RBX::PVInstance *,std::allocator<RBX::PVInstance *> >;
template class std::auto_ptr<RBX::RunDragger>;
template class std::vector<RBX::PVInstance *,std::allocator<RBX::PVInstance *> >;

#include "AppUnit664/HumanoidForceLimits.h"

namespace RBX {
G3D::Vector3 HUMAN::maxMoveForce()
{
	static G3D::Vector3 v(1000.0f, 10000.0f, 1000.0f);
	return v;
}
}

namespace RBX {
G3D::Vector3 HUMAN::minMoveForce()
{
    static G3D::Vector3 value(-1000.0f, 0.0f, -1000.0f);
    return value;
}
}
