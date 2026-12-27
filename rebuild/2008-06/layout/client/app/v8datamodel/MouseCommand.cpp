// MouseCommand.cpp
// Base class for mouse tools: ray picking of parts and surfaces.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Filters.h"
#include "v8world/ContactManager.h"
#include "humanoid/Humanoid2008.h"

namespace RBX
{
	// Returns the surface and part under the mouse.
	RBX::Surface* MouseCommand::getSurface(const RBX::UIEvent& uiEvent, RBX::PartInstance*& part, int& surfaceId)
	{
		part = getPart(uiEvent, 0);
		if (part)
		{
			G3D::Ray ray = getUnitMouseRay(uiEvent);
			RBX::Surface* surface = part->getSurface(ray, surfaceId);
			if (surface)
				return surface;
		}
		return 0;
	}
}

#pragma float_control(precise, off)

namespace RBX
{
	MouseCommand::MouseCommand(Workspace* workspace) : workspace(workspace), capturedMouse(false) {}

	MouseCommand::~MouseCommand() {}

	TextureId MouseCommand::getCursorId() const
	{
		return TextureId::fromAssets("Textures\\" + getCursorName() + ".png");
	}

	// Casts a long ray and returns the first part hit, skipping ignored primitives.
	PartInstance* MouseCommand::getMousePart(const G3D::Ray& unitRay, const ContactManager& contactManager,
	    const std::vector<const Primitive*>& ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint,
	    float maxSearchGrid)
	{
		RBXASSERT(G3D::fuzzyEq(unitRay.direction.squaredMagnitude(), 1.0f));

		G3D::Ray searchRay = G3D::Ray::fromOriginAndDirection(
		    unitRay.origin, unitRay.direction * 2048.0f); // MouseCommand::getSearchRay inline
		Primitive* primitive = contactManager.getHit(searchRay, &ignore, filter, hitPoint);

		return primitive ? PartInstance::fromPrimitive(primitive) : NULL;
	}

	// Same pick with a single ignored primitive.
	PartInstance* MouseCommand::getMousePart(const G3D::Ray& unitRay, const ContactManager& contactManager,
	    const Primitive* ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxSearchGrid)
	{
		std::vector<const Primitive*> ignorePrims;
		ignorePrims.push_back(ignore);

		return getMousePart(unitRay, contactManager, ignorePrims, filter, hitPoint, maxSearchGrid);
	}

	G3D::Ray MouseCommand::getSearchRay(const G3D::Ray& unitRay)
	{
		return G3D::Ray::fromOriginAndDirection(unitRay.origin, unitRay.direction * 2048.0f);
	}

	G3D::Ray MouseCommand::getSearchRay(const UIEvent& uiEvent, ICameraOwner* _workspace)
	{
		G3D::Ray unitRay = getUnitMouseRay(uiEvent, _workspace);
		return getSearchRay(unitRay);
	}

	G3D::Ray MouseCommand::getSearchRay(const UIEvent& uiEvent) const
	{
		return getSearchRay(uiEvent, workspace);
	}

	G3D::Ray MouseCommand::getUnitMouseRay(const UIEvent& uiEvent, ICameraOwner* _workspace)
	{
		return _workspace->getGCamera().worldRay(uiEvent.mousePosition.x, uiEvent.mousePosition.y,
		    G3D::Rect2D::xyxy(0.0f, 0.0f, uiEvent.windowSize.x, uiEvent.windowSize.y));
	}

	G3D::Ray MouseCommand::getUnitMouseRay(const UIEvent& uiEvent) const
	{
		return getUnitMouseRay(uiEvent, workspace);
	}

	// Picks the part under the mouse, ignoring camera and character parts.
	PartInstance* MouseCommand::getPart(const UIEvent& uiEvent, const HitTestFilter* filter, G3D::Vector3& hitWorld)
	{
		G3D::Ray unitRay = getUnitMouseRay(uiEvent);
		ContactManager& contactManager = workspace->getWorld()->getContactManager();

		std::vector<const Primitive*> ignorePrims;
		static_cast<ICameraOwner*>(workspace)->getCameraIgnorePrimitives(ignorePrims);

		if (Camera* camera = workspace->getCamera())
		{
			if (ICharacterSubject* subject = dynamic_cast<ICharacterSubject*>(camera->getCameraSubject()))
			{
				subject->getCameraIgnorePrimitives(ignorePrims);
			}
		}

		PartInstance* part = getMousePart(unitRay, contactManager, ignorePrims, filter, hitWorld, 2048.0f);

		if (!part)
			hitWorld = unitRay.origin + unitRay.direction * 10000.0f;

		return part;
	}

	PartInstance* MouseCommand::getUnlockedPart(const UIEvent& uiEvent, G3D::Vector3& hitWorld)
	{
		Unlocked filter;
		return getPart(uiEvent, &filter, hitWorld);
	}

	PartInstance* MouseCommand::getPartByLocalCharacter(const UIEvent& uiEvent, G3D::Vector3& hitWorld)
	{
		PartByLocalCharacter filter(workspace);
		return getPart(uiEvent, &filter, hitWorld);
	}

	// Climbs to the highest selectable ancestor below Workspace.
	Instance* MouseCommand::getTopSelectable3d(PartInstance* part)
	{
		Instance* current = part;
		Instance* top = part;

		while (!dynamic_cast<Workspace*>(current->getParent()))
		{
			current = current->getParent();
			if (dynamic_cast<ISelectable3d*>(current))
				top = current;
		}

		return top;
	}

	G3D::Vector3 MouseCommand::ignoreVector3;
}

void RBX::MouseCommand::capture()
{
	capturedMouse = true;
}

namespace RBX
{
	UnlockedPartByLocalCharacter::UnlockedPartByLocalCharacter(Instance* root) : PartByLocalCharacter(root) {}

	PartInstance* MouseCommand::getUnlockedPartByLocalCharacter(const UIEvent& event, G3D::Vector3& hitWorld)
	{
		UnlockedPartByLocalCharacter filter(workspace);
		return getPart(event, &filter, hitWorld);
	}

	// Returns the distance from the local character's head to a point.
	float MouseCommand::distanceFromCharacter(const G3D::Vector3& point) const
	{
		PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);
		if (head)
			return (head->getCoordinateFrame().translation - point).magnitude();
		return 0.0f;
	}

	bool MouseCommand::characterCanReach(const G3D::Vector3& point) const
	{
		return Humanoid::getLocalHeadFromContext(workspace) && distanceFromCharacter(point) < 60.0;
	}
}
