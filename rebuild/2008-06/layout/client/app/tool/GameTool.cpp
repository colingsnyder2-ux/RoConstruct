// =============================================================================
// GameTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/GameTool.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "tool/BasicMouseTools.h"
#include "tool/PartDragTool.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"
#include "tool/ToolsArrow.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PartInstance.h"
#include "util/ILocation.h"
#include "util/ISelectable3d.h"
#include "RbxGraphics/Adorn.h"
#include <G3D/Rect2D.h>
#include <G3D/Color3.h>

namespace RBX
{
	char sGameTool[] = "GameTool";
	GameTool::GameTool(Workspace* workspace) : Named<MouseCommand, sGameTool>(workspace) {}
	GameTool::~GameTool() {}

	template<> MouseCommand* TToolVerb<GameTool, RunStateVerb>::newMouseCommand()
	{
		return new GameTool(dataModel->getWorkspace());
	}

	MouseCommand* GameTool::isSticky() const { return new GameTool(workspace); }
	void GameTool::onMouseIdle(const UIEvent& event) { onMouseHover(event); }

	void GameTool::onMouseHover(const UIEvent& event)
	{
		if (event.windowSize.x && event.windowSize.y) {
			G3D::Vector3 point;
			PartInstance* part = getUnlockedPartByLocalCharacter(event, point);
			if (!part) cursor = "ArrowFarCursor";
			else if (!canDrag(part, point)) cursor = "ArrowCursor";
			else cursor = "DragCursor";
		}
	}

	MouseCommand* GameTool::onMouseDown(const UIEvent& event)
	{
		G3D::Vector3 point;
		PartInstance* part = getUnlockedPartByLocalCharacter(event, point);
		if (part && !part->getPartLocked() && !part->lockedInPlace() && characterCanReach(point))
			return (new PartDragTool(part, point, workspace, boost::shared_ptr<Instance>()))->onMouseDown(event);
		return NULL;
	}

	bool GameTool::canDrag(PartInstance* part, const G3D::Vector3& hitPoint)
	{
		return !part->getPartLocked() && !part->lockedInPlace() && characterCanReach(hitPoint);
	}
}

namespace RBX
{
	void BoxSelectCommand::getMouseInstances(std::set<Instance*>& instances, const UIEvent& uiEvent, G3D::Rect2D& selectBox)
	{
		Camera* camera = workspace->getCamera();
		G3D::Rect2D viewport = G3D::Rect2D::xyxy(0.0f, 0.0f, uiEvent.windowSize.x, uiEvent.windowSize.y);

		for (size_t i = 0; i < workspace->numChildren(); i++)
		{
			ILocation* location = dynamic_cast<ILocation*>(workspace->getChild(i));
			ISelectable3d* selectable3d = dynamic_cast<ISelectable3d*>(workspace->getChild(i));

			if (location && selectable3d)
			{
				Instance* instance = workspace->getChild(i);
				if (!PartInstance::getLocked(instance))
				{
					G3D::Vector3 gridPos = location->getLocation().translation;
					G3D::Vector3 projection = camera->getGCamera().project(gridPos, viewport);

					if (selectBox.contains(projection.xy()))
						instances.insert(instance);
				}
			}
		}
	}

	void BoxSelectCommand::render2d(Adorn* adorn)
	{
		G3D::Rect2D temp = G3D::Rect2D::xyxy(mouseDownView.x, mouseDownView.y, mouseCurrentView.x, mouseCurrentView.y);
		adorn->outlineRect2d(temp, 0.5f, G3D::Color3::gray());
	}

	void BoxSelectCommand::onMouseMove(const UIEvent& uiEvent)
	{
		mouseCurrentView = uiEvent.mousePosition;

		std::set<Instance*> instances;
		getMouseInstances(instances, uiEvent, G3D::Rect2D::xyxy(mouseDownView.x, mouseDownView.y, mouseCurrentView.x, mouseCurrentView.y));

		if (reverseSelecting)
			selectReverse(instances);
		else
			selectAnd(instances);
	}

	MouseCommand* BoxSelectCommand::onMouseDown(const UIEvent& uiEvent)
	{
		previousItemsInBox.clear();
		capture();

		UserInputBase* input = uiEvent.userInput;
		reverseSelecting = input->keyDown(SDLK_RSHIFT) || input->keyDown(SDLK_LSHIFT);

		if (!reverseSelecting)
			selection->clearSelection();

		mouseDownView = uiEvent.mousePosition;
		mouseCurrentView = uiEvent.mousePosition;
		return this;
	}

	BoxSelectCommand::BoxSelectCommand(Workspace* workspace)
		: Base(workspace),
		selection(workspace)
	{
	}

	// INFERRED: selection.operator->() for the ServiceClient conversion: the target pushes `true` to createService before
	void BoxSelectCommand::selectAnd(const std::set<Instance*>& newItemsInBox)
	{
		std::set_difference(newItemsInBox.begin(), newItemsInBox.end(), previousItemsInBox.begin(), previousItemsInBox.end(),
			Selection::AddIterator(selection.operator->()));
		std::set_difference(previousItemsInBox.begin(), previousItemsInBox.end(), newItemsInBox.begin(), newItemsInBox.end(),
			Selection::RemoveIterator(selection.operator->()));
		previousItemsInBox = newItemsInBox;
	}

	void BoxSelectCommand::selectReverse(const std::set<Instance*>& newItemsInBox)
	{
		std::set_difference(newItemsInBox.begin(), newItemsInBox.end(), previousItemsInBox.begin(), previousItemsInBox.end(),
			Selection::ToggleIterator(selection.operator->()));
		std::set_difference(previousItemsInBox.begin(), previousItemsInBox.end(), newItemsInBox.begin(), newItemsInBox.end(),
			Selection::ToggleIterator(selection.operator->()));
		previousItemsInBox = newItemsInBox;
	}
}
