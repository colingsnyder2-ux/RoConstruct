// ICharacterSubject.cpp
// Camera behaviour for following a character: zoom distance, occlusion and mouse lock.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include "v8datamodel/ICharacterSubject.h"
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8world/Primitive.h"
#include "v8datamodel/Filters2008.h" // FilterCharacterOcclusion 00660210 (testOcclusion)

namespace RBX
{
	ICharacterSubject::ICharacterSubject()
	    : lastOffset(G3D::Vector3::ZERO),
	      cursorLocked(false),
	      wasOccluded(false),
	      hasGoalInFocus(false)
	{
	}

	// Returns the focus frame turned to look at the camera goal.
	G3D::CoordinateFrame ICharacterSubject::getFocusLookingAtGoal(
	    const G3D::CoordinateFrame& cameraFocus, const G3D::CoordinateFrame& cameraGoal)
	{
		G3D::CoordinateFrame temp = cameraFocus;
		temp.lookAt(cameraGoal.translation);

		return temp;
	}

	// Returns a camera position the given distance from the focus toward the goal.
	G3D::CoordinateFrame ICharacterSubject::goalFromDistance(
	    const G3D::CoordinateFrame& cameraFocus, const G3D::CoordinateFrame& cameraGoal, const float distance)
	{
		G3D::CoordinateFrame manLookCamera = getFocusLookingAtGoal(cameraFocus, cameraGoal);
		G3D::Vector3 newCameraPt = manLookCamera.lookVector() * distance + manLookCamera.translation;

		return G3D::CoordinateFrame(G3D::Matrix3::identity(), newCameraPt);
	}

	// Zooms the follow camera in or out within the distance limit, returning false if nothing changes.
	// 00641390
	bool ICharacterSubject::zoom(const float in, G3D::CoordinateFrame& cameraGoal, G3D::CoordinateFrame& cameraFocus)
	{
		G3D::CoordinateFrame goal =
		    wasOccluded ? goalFromDistance(cameraFocus, cameraGoal, unoccludedDistance) : cameraGoal;

		G3D::Vector3 focusToGoal = goal.translation - cameraFocus.translation;

		float currentDistance = focusToGoal.magnitude();
		float zoomDistance = Camera::getNewZoomDistance(currentDistance, in);
		// The clamped distance lives in the 400.0f temporary's slot (a separate variable from the unclamped one).
		float newDistance = G3D::min(400.0f, zoomDistance);

		if (newDistance == currentDistance)
			return false;

		focusToGoal.y = 0.0f;
		focusToGoal.unitize();
		focusToGoal.y = newDistance * 0.03f;

		goal.translation = focusToGoal.direction() * newDistance + cameraFocus.translation;

		if (wasOccluded)
			unoccludedDistance = (goal.translation - cameraFocus.translation).magnitude();
		else
			cameraGoal = goal;

		return true;
	}

	// Casts rays from around the character to find how close the camera must move to stay clear.
	bool ICharacterSubject::testOcclusion(
	    const G3D::CoordinateFrame& cameraFocus, const G3D::CoordinateFrame& cameraGoal, float& distance)
	{
		ContactManager* contactManager = getContactManager();
		if (!contactManager)
			return false;
		{
			std::vector<const Primitive*> ignorePrims;
			getIgnorePrims(ignorePrims);

			G3D::CoordinateFrame manLookCamera = getFocusLookingAtGoal(cameraFocus, cameraGoal);
			G3D::Vector3 pointOnMan = manLookCamera.leftVector();

			int hits = 0;
			float originalDistance = (cameraGoal.translation - cameraFocus.translation).magnitude();
			distance = originalDistance;

			FilterCharacterOcclusion filter(0);
			for (int x = -2; x <= 2; x += 2)
			{
				G3D::Vector3 r = manLookCamera.translation + (float)x * pointOnMan;
				G3D::Ray manToCamera = G3D::Ray::fromOriginAndDirection(r, cameraGoal.translation - r);

				G3D::Vector3 hitPoint;
				if (contactManager->getHit(manToCamera, &ignorePrims, &filter, hitPoint))
				{
					hits++;
					float thisDistance = (hitPoint - r).magnitude();
					distance = G3D::min(distance, thisDistance);
				}
			}

			if (hits > 1)
			{
				distance -= 1.0f;
				distance = G3D::max(distance, 0.5f);
				distance = G3D::min(distance, 1000.0f);
				return true;
			}
			else
			{
				distance = originalDistance;
				return false;
			}
		}
	}

	// Locks the mouse when zoomed into first person and turns the character to match.
	void ICharacterSubject::onHeartBeat(G3D::CoordinateFrame& cameraGoal, G3D::CoordinateFrame& cameraFocus)
	{
		float dx = cameraGoal.translation.x - cameraFocus.translation.x;
		float dy = cameraGoal.translation.y - cameraFocus.translation.y;
		float dz = cameraGoal.translation.z - cameraFocus.translation.z;
		cursorLocked = sqrtf(dx * dx + dy * dy + dz * dz) < 2.75f;

		Instance* thisInstance = dynamic_cast<Instance*>(this);
		if (Workspace* workspace = ServiceProvider::find<Workspace>(thisInstance))
			workspace->setInMouselookMode(cursorLocked);

		float angle = 0.0f;
		if (cursorLocked)
		{
			float vx = cameraFocus.translation.x - cameraGoal.translation.x;
			float vz = cameraFocus.translation.z - cameraGoal.translation.z;
			float inv = 1.0f / sqrtf(vx * vx + vz * vz);
			angle = Math::angleToE0(G3D::Vector2(vz * inv, vx * inv));
		}

		cameraSetWalkOrientation(angle, !cursorLocked);
	}
}
