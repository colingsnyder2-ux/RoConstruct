// ShootTools.cpp
// ShootTool, SlingshotTool, RocketTool, NewNullTool, and NullTool.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "StandardVerbs.h"
#include "v8datamodel/Selection.h"
#include "tool/Dragger.h"
#include "tool/DragUtilities.h"
#include "AppDraw/DrawAdorn.h"
#include "tool/ModelTools.h"
#include "util/Sound.h"
#include "tool/ResizeTool.h"
#include "tool/ShootTools.h"
#include "util/Units.h"
#include "tool/DecalTool.h"
#include "tool/SurfaceTools.h"
#include "tool/FlatTool.h"
#include "tool/BasicMouseTools.h"
#include "tool/PartDragTool.h"
#include "tool/DragTool.h"
#include "v8datamodel/Explosion.h"
#include "humanoid/Humanoid.h"
#include "AppDraw/HitTest.h"
#include "v8tree/ServiceFind.h"

#include "v8datamodel/ClickDetector.h"
#include "tool/NullTool.h"
#include "v8datamodel/UserController.h"
#include "Network/Players.h"
#include "tool/RunDragger.h"
#include "v8datamodel/Filters.h"
#include "v8world/ContactManager.h"
#include "v8world/Contact.h"


namespace RBX
{
	char sSlingshotTool[] = "Slingshot";

	ShootTool::ShootTool(Workspace* w, bool enabled, int delay)
	    : MouseCommand(w), enabled(enabled), delay(delay), remaining(0)
	{
	}

	char sRocketTool[] = "Rocket";

	MouseCommand* RocketTool::isSticky() const
	{
		return new RocketTool(workspace);
	}

	float __cdecl ballisticAngle(float, float, float, float);

	// Computes the rocket's starting frame, just ahead of the shooter toward the target.
	PV RocketTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame)
	{
		G3D::Vector3 hit;
		G3D::Vector3 forward = getPart(event, NULL, hit) ? (hit - frame.translation).direction() : frame.lookVector();
		G3D::CoordinateFrame result;
		result.lookAt(forward);
		G3D::Vector3 position;
		position = forward;
		position *= 5.0f;
		position += frame.translation;
		result.translation = position;
		return PV(result, Velocity::zero());
	}

	// Computes the pellet's starting position and velocity, arcing it to reach the target.
	PV SlingshotTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame)
	{
		float unused1 = 0, unused2 = 0;
		G3D::Vector3 hit;
		PartInstance* part = getPart(event, NULL, hit);
		G3D::Vector3 direction = part ? (hit - frame.translation).direction() : frame.lookVector();
		G3D::Vector3 position = frame.translation + direction * 3.0f;
		if (!part)
		{
			G3D::CoordinateFrame launchFrame(position);
			return PV(launchFrame, Velocity(direction * 85.0f, G3D::Vector3::zero()));
		}
		else
		{
			G3D::Vector3 delta = hit;
			delta -= position;
			float height = delta.y;
			delta.y = 0;
			float distance = delta.unitize(0.000001f);
			float angle =
			    ballisticAngle(85.0f, distance, height, Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y);
			delta.y = sinf(angle);
			float c = cosf(angle);
			delta.x *= c;
			delta.z *= c;
			G3D::CoordinateFrame launchFrame(position);
			return PV(launchFrame, Velocity(delta * 85.0f, G3D::Vector3::zero()));
		}
	}

	int SlingshotTool::getShootSound()
	{
		return RUBBERBAND_SOUND;
	}

	int RocketTool::getShootSound()
	{
		return PING_SOUND;
	}

	// Loads the rocket model used as the projectile.
	boost::shared_ptr<PartInstance> RocketTool::createProjectile()
	{
		std::vector<boost::shared_ptr<Instance> > result;
		ServiceProvider::create<ContentProvider>(workspace)->load(ContentId::fromAssets("Fonts\\Rocket.rbxm"), result);
		return boost::shared_polymorphic_downcast<PartInstance>(result.front());
	}

	// Loads the slingshot pellet model used as the projectile.
	boost::shared_ptr<PartInstance> SlingshotTool::createProjectile()
	{
		std::vector<boost::shared_ptr<Instance> > result;
		ServiceProvider::create<ContentProvider>(workspace)->load(
		    ContentId::fromAssets("Fonts\\SlingshotPellet.rbxm"), result);
		return boost::shared_polymorphic_downcast<PartInstance>(result.front());
	}

	// Turns the clicked surface's normal into the model's front direction.
	void ModelSetFrontTool::applyToSurface(Surface* surface)
	{
		PartInstance* part = surface->getPartInstance();
		if (ModelInstance* model = dynamic_cast<ModelInstance*>(part->getTopLevelPVParent()))
			model->setFrontAndTop(Math::getWorldNormal(surface->getNormalId(), part->getCoordinateFrame()));
	}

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
