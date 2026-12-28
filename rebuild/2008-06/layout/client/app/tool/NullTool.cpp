// NullTool.cpp
// Default mouse tool: clicks on click detectors and click-to-walk waypoints.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ClickDetector.h"
#include "tool/NullTool.h"
#include "v8datamodel/UserController.h"
#include "Network/Players.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "StandardVerbs.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	char sNewNullTool[] = "NewNullTool";

	NewNullTool::NewNullTool(Workspace* workspace) : Base(workspace), cursor("ArrowCursor"), hasWaypoint(false) {}

	NewNullTool::~NewNullTool() {}

	MouseCommand* NewNullTool::onMouseUp(const UIEvent&)
	{
		releaseCapture();
		return this;
	}

	// True when the local character's head is fully invisible, as in first person.
	bool NewNullTool::isLocalHeadHidden() const
	{
		ModelInstance* character = Network::Players::findLocalCharacter(workspace);
		if (character)
		{
			Humanoid* humanoid = Humanoid::modelIsCharacter(character);
			if (humanoid)
			{
				PartInstance* head = humanoid->getHead();
				if (head && head->getAlphaModifier() == 0.0f)
					return true;
			}
		}
		return false;
	}

	// Shows the drag cursor over clickable parts and picks another cursor otherwise.
	void NewNullTool::onMouseIdle(const UIEvent& event)
	{
		PartInstance* part = getPartByLocalCharacter(event, waypoint);
		bool clickable = ClickDetector::isClickable(part, distanceFromCharacter(waypoint), false);
		if (part)
		{
			if (clickable)
			{
				cursor = "DragCursor";
				return;
			}
			if (characterCanReach(waypoint) && !isLocalHeadHidden())
			{
				cursor = "ArrowCursor";
				return;
			}
		}
		cursor = "ArrowFarCursor";
	}

	// Updates the cursor and the walk waypoint under the hovering mouse.
	void NewNullTool::onMouseHover(const UIEvent& event)
	{
		PartInstance* part = getPartByLocalCharacter(event, waypoint);
		bool clickable = ClickDetector::isClickable(part, distanceFromCharacter(waypoint), false);
		if (part)
		{
			if (clickable)
			{
				cursor = "DragCursor";
				hasWaypoint = false;
				return;
			}
			if (characterCanReach(waypoint) && !isLocalHeadHidden())
			{
				cursor = "ArrowCursor";
				hasWaypoint = true;
				return;
			}
		}
		cursor = "ArrowFarCursor";
		hasWaypoint = false;
	}

	// Handles a click on a click detector or walks the character toward a reachable point.
	MouseCommand* NewNullTool::onMouseDown(const UIEvent& event)
	{
		G3D::Vector3 point;
		PartInstance* part = getPartByLocalCharacter(event, point);
		if (ClickDetector::isClickable(part, distanceFromCharacter(point), true))
			return this;
		if (part && characterCanReach(point) && !isLocalHeadHidden())
		{
			ModelInstance* character = Network::Players::findLocalCharacter(workspace);
			if (character && !character->contains(part))
			{
				if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
					humanoid->moveTo(point, part);
			}
		}
		return this;
	}

	// Draws the walk waypoint while no movement keys are held.
	void NewNullTool::render3dAdorn(Adorn* adorn)
	{
		if (hasWaypoint)
		{
			ControllerService* service = ServiceProvider::find<ControllerService>(workspace);
			if (service)
			{
				MovementKeys keys;
				service->getHardwareDevice()->getMovementKeys(keys);
				if (!keys.any())
					Humanoid::renderWaypoint(adorn, waypoint);
			}
		}
	}

	template<>
	const Name& Named<MouseCommand, sNewNullTool>::name()
	{
		static const Name& value = Name::declare(sNewNullTool, -1);
		return value;
	}

	template<>
	const Name& Named<MouseCommand, sNewNullTool>::getName() const
	{
		return Name::declare<sNewNullTool>();
	}

	char sNullTool[] = "NullTool";

	NullTool::NullTool(Workspace* workspace) : Named<MouseCommand, sNullTool>(workspace) {}

	NullTool::~NullTool() {}

	const std::string NullTool::getCursorName() const
	{
		return "ArrowFarCursor";
	}

	MouseCommand* NullTool::isSticky() const
	{
		return new NullTool(workspace);
	}

	MouseCommand* NullTool::onMouseUp(const UIEvent&)
	{
		releaseCapture();
		return this;
	}

	template<>
	const Name& Named<MouseCommand, sNullTool>::getName() const
	{
		return NativeToolName<NullTool>::get();
	}
}
