// =============================================================================
// MouseCommand__MouseCommand_2.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/MouseCommand__MouseCommand_2.cpp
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

#pragma float_control(precise, off)
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Filters.h"
#include "v8world/ContactManager.h"
#include "v8world/Primitive.h"
#include "humanoid/Humanoid.h"

namespace RBX
{
	MouseCommand::MouseCommand(Workspace* workspace)
		: workspace(workspace),
		  capturedMouse(false)
	{
	}

	MouseCommand::~MouseCommand()
	{
	}

	bool MouseCommand::characterCanReach(const G3D::Vector3& hitPoint) const
	{
		PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);

		if (head)
			return (head->getCoordinateFrame().translation - hitPoint).magnitude() < 60.0;
		else
			return false;
	}

	TextureId MouseCommand::getCursorId() const
	{
		return TextureId::fromAssets("Textures\\" + getCursorName() + ".png");
	}

	PartInstance* MouseCommand::getMousePart(const G3D::Ray& unitRay, const ContactManager& contactManager, const std::vector<const Primitive*>& ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxSearchGrid)
	{
		RBXASSERT(G3D::fuzzyEq(unitRay.direction.squaredMagnitude(), 1.0f));

		G3D::Ray searchRay = G3D::Ray::fromOriginAndDirection(unitRay.origin, unitRay.direction * 2048.0f); // MouseCommand::getSearchRay inline
		Primitive* primitive = contactManager.getHit(searchRay, &ignore, filter, hitPoint);

		return primitive ? PartInstance::fromPrimitive(primitive) : NULL;
	}

	PartInstance* MouseCommand::getMousePart(const G3D::Ray& unitRay, const ContactManager& contactManager, const Primitive* ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxSearchGrid)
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
		return _workspace->getGCamera().worldRay(
			uiEvent.mousePosition.x,
			uiEvent.mousePosition.y,
			G3D::Rect2D::xyxy(0.0f, 0.0f, uiEvent.windowSize.x, uiEvent.windowSize.y)
		);
	}

	G3D::Ray MouseCommand::getUnitMouseRay(const UIEvent& uiEvent) const
	{
		return getUnitMouseRay(uiEvent, workspace);
	}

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

	void MouseCommand::capture()
	{
		                                                           ;
		capturedMouse = true;
	}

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
}
