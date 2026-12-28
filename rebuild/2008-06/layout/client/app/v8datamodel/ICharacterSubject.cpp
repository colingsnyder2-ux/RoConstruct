// ICharacterSubject.cpp
// Camera behaviour for following a character: zoom distance, occlusion and mouse lock.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include "v8datamodel/ICharacterSubject.h"
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8world/Primitive.h"
#include "v8datamodel/Filters2008.h" // FilterCharacterOcclusion 00660210 (testOcclusion)
#include "v8tree/ServiceFind.h"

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

	// Moves the camera with the character, easing toward where it is heading and pulling in when the view is blocked.
	void ICharacterSubject::stepGoalAndFocus(G3D::CoordinateFrame& cameraGoal, G3D::CoordinateFrame& cameraFocus, bool)
	{
		G3D::Vector3 focusToGoal = cameraFocus.translation - cameraGoal.translation;
		if ((cameraGoal.translation - cameraFocus.translation).magnitude() < 2.75f)
		{
			G3D::Vector3 oldFocus = cameraFocus.translation;
			cameraFocus = getLocation();
			cameraGoal.translation += cameraFocus.translation - oldFocus;
		}
		else
		{
			cameraFocus = getLocation();
			G3D::Vector3 intended = getIntendedMovementVector() * 16.0f;
			intended /= 30.0f;
			G3D::Vector3 filterInput = cameraFocus.translation - focusERA.getAverage() - intended;
			filterInput.y = 0;
			G3D::Vector3 offset;
			offset = focusOffsetERA.pushAndGetAverage(filterInput);
			focusERA.pushAndGetAverage(cameraFocus.translation);
			getIntendedRotationAboutYAxis();
			G3D::CoordinateFrame subjectFrame = getLocation();
			{
				G3D::Vector3 back = subjectFrame.rotation.getColumn(2);
				// INFERRED: the averages are taken but not used further; dropping these names changes the code.
				float oldRotation = rotationERA.getAverage();
				float newRotation = rotationERA.pushAndGetAverage((float)-atan2(-back.x, back.z));
			}
			G3D::CoordinateFrame focusSpace = Math::getFocusSpace(cameraFocus);
			cameraGoal.translation += offset;
			float horizontalDistance = focusToGoal.xz().length();
			G3D::Vector2 direction =
			    (cameraFocus.translation.xz() - cameraGoal.translation.xz()).direction() * horizontalDistance;
			cameraGoal.translation = cameraFocus.translation - G3D::Vector3(direction.x, focusToGoal.y, direction.y);
			goalInFocus = focusSpace.pointToObjectSpace(cameraGoal.translation);
			hasGoalInFocus = true;
		}
		G3D::CoordinateFrame testGoal =
		    wasOccluded ? goalFromDistance(cameraFocus, cameraGoal, unoccludedDistance) : cameraGoal;
		float distance;
		bool occluded = testOcclusion(cameraFocus, testGoal, distance);
		if (occluded)
		{
			if (!wasOccluded)
				unoccludedDistance = focusToGoal.magnitude();
			cameraGoal = goalFromDistance(cameraFocus, cameraGoal, distance);
		}
		else if (wasOccluded)
			cameraGoal = testGoal;
		wasOccluded = occluded;
		tellCameraNear(distance);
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
		// INFERRED: the distance sums the squares as z, x, y.
		G3D::Vector3 d = cameraGoal.translation - cameraFocus.translation;
		cursorLocked = G3D::Vector3(d.z, d.x, d.y).magnitude() < 2.75f;

		Instance* thisInstance = dynamic_cast<Instance*>(this);
		if (Workspace* workspace = ServiceProvider::find<Workspace>(thisInstance))
			workspace->setInMouselookMode(cursorLocked);

		float angle = 0.0f;
		if (cursorLocked)
		{
			G3D::Vector3 look = cameraFocus.translation - cameraGoal.translation;
			look.y = 0.0f;
			const G3D::Vector3& lookDirection = look.direction();
			angle = Math::angleToE0(G3D::Vector2(lookDirection.z, lookDirection.x));
		}

		cameraSetWalkOrientation(angle, !cursorLocked);
	}
}
