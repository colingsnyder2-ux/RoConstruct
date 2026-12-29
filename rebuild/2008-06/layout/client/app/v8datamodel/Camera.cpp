// Camera.cpp
// Workspace camera: modes, zoom, pan, tilt, subject following and view framing.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ICharacterSubject.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	Reflection::EnumPropDescriptor<Camera, Camera::CameraType> desc_cameraType("CameraType", "Camera",
	    &Camera::getCameraType, &Camera::setCameraType, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_CoordFrame("CoordinateFrame", "Data",
	    &Camera::getCameraCoordinateFrame, &Camera::setCameraCoordinateFrameNoLerp,
	    Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_Focus(
	    "Focus", "Data", &Camera::getCameraFocus, &Camera::setCameraFocus, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::RefPropDescriptor<Camera, Instance> cameraSubjectProp("CameraSubject", "Camera",
	    &Camera::getCameraSubjectInstance, &Camera::setCameraSubject, Reflection::PropertyDescriptor::STANDARD);

	// No out-of-line copy in the binary (inlined at every call site).
	inline void Camera::tellCameraMoved()
	{
		if (ICameraOwner* owner = getCameraOwner())
			owner->cameraMoved();
	}

	inline void Camera::setGCameraCoordinateFrame(const G3D::CoordinateFrame& coord)
	{
		if (Math::legalCameraCoord(coord))
			gCamera.setCoordinateFrame(coord);
	}

	Instance* Camera::getCameraSubjectInstance() const
	{
		return cameraSubject.get();
	}

	bool Camera::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const Workspace*>(instance) != NULL;
	}

	// True if zooming that way stays within the distance limits.
	bool Camera::canZoom(int in) const
	{
		if (in > 0)
			return goalToFocusDistance() > distanceMin();
		else
			return goalToFocusDistance() < distanceMax();
	}

	void Camera::lookAt(const G3D::Vector3& point)
	{
		cameraFocus.translation = point;
		cameraGoal.lookAt(point);
	}

	// True if tilting that way stays within straight up and straight down.
	bool Camera::canTilt(int up) const
	{
		float elevation = Math::elevationAngle(cameraGoal.lookVector());
		if (up < 0)
			return elevation >= -1.5707964f;
		else
			return elevation <= 1.5707964f;
	}

	// Returns the subject interface of the watched instance, or null.
	ICameraSubject* Camera::getCameraSubject() const
	{
		Instance* instance = getCameraSubjectInstance();
		if (instance)
		{
			return dynamic_cast<ICameraSubject*>(instance);
		}
		return NULL;
	}

	// Switches to automatic animation and reports the change.
	void Camera::autoMode()
	{
		if (animationType != AUTO)
		{
			animationType = AUTO;
			tellCameraMoved();
		}
	}

	void Camera::onWrapMouse(const G3D::Vector2& wrapMouseDelta)
	{
		tiltRadians(wrapMouseDelta.y * -0.0052359882f);
		panRadians(wrapMouseDelta.x * -0.0069813174f);
	}

	// Zooms via the subject or the orbit distance, depending on camera type.
	bool Camera::zoom(float in)
	{
		if (cameraType == CUSTOM_CAMERA)
		{
			ICameraSubject* cameraSubject = getCameraSubject();
			if (cameraSubject)
				return cameraSubject->zoom(in, cameraGoal, cameraFocus);
		}
		else if (getCameraSubjectInstance() &&
		    (cameraType == FOLLOW_CAMERA || cameraType == ATTACH_CAMERA || cameraType == TRACK_CAMERA))
		{
			return characterZoom(in);
		}
		else
		{
			return nonCharacterZoom(in);
		}
		return false;
	}

	// Sets the camera mode and notifies.
	void Camera::setCameraType(CameraType type)
	{
		if (cameraType != type)
		{
			cameraType = type;
			raisePropertyChanged(desc_cameraType);
			tellCameraMoved();
		}
	}

	// Sets the watched instance if it can be a camera subject.
	void Camera::setCameraSubject(Instance* newSubject)
	{
		if (newSubject != getCameraSubjectInstance())
		{
			if (dynamic_cast<ICameraSubject*>(newSubject))
			{
				cameraSubject = shared_from(newSubject);
				raisePropertyChanged(cameraSubjectProp);
				tellCameraMoved();
			}
		}
	}

	// Moves the focus point and notifies.
	void Camera::setCameraFocus(const G3D::CoordinateFrame& value)
	{
		if (value != cameraFocus)
		{
			cameraFocus = value;
			raisePropertyChanged(desc_Focus);
			tellCameraMoved();
		}
	}

	// Moves the camera so the given box fits in the viewport.
	void Camera::zoomExtents(Extents extents, const G3D::Rect2D& viewPort, Camera::ZoomType zoomType)
	{
		G3D::CoordinateFrame currentCoord = gCamera.getCoordinateFrame();
		extents.expand(0.1f);

		if (zoomType != ZOOM_CHAR_PART_DRAG || cameraType == CUSTOM_CAMERA)
		{
			if (cameraType == FIXED_CAMERA)
			{
				G3D::Vector3 scaler = extents.center() - cameraFocus.translation;
				cameraFocus.translation += scaler;
				cameraGoal.translation += scaler;
			}

			float low;
			if (zoomType == ZOOM_OUT_ONLY || zoomType == ZOOM_CHAR_PART_DRAG)
				low = goalToFocusDistance();
			else
				low = distanceMin();

			float current = goalToFocusDistance();

			if (zoomType == ZOOM_CHAR_PART_DRAG)
				extents.scale(1.1f);

			if (G3D::isFinite(low) && G3D::isFinite(current) && G3D::isFinite(distanceMax()))
				tryZoomExtents(low, current, distanceMax(), extents, viewPort);

			cameraGoal = gCamera.getCoordinateFrame();
			setGCameraCoordinateFrame(currentCoord);
			tellCameraMoved();
		}
	}

	// Frames the owner's extents, if the camera has an owner.
	bool Camera::zoomExtents(const G3D::Rect2D& viewPort)
	{
		if (ICameraOwner* owner = getCameraOwner())
		{
			zoomExtents(owner->computeCameraOwnerExtents(), viewPort, ZOOM_IN_OR_OUT);
			return true;
		}
		return false;
	}

	// Copies the focus from the subject's location.
	void __thiscall Camera::updateFocus(void)
	{
		if (cameraSubject)
		{
			cameraFocus = dynamic_cast<ICameraSubject*>(cameraSubject.get())->getLocation();
		}
	}

	// True when the character subject locks the cursor to screen center.
	bool Camera::isFirstPersonCamera() const
	{
		ICameraSubject* subject = cameraSubject.get() ? dynamic_cast<ICameraSubject*>(cameraSubject.get()) : 0;
		ICharacterSubject* character = dynamic_cast<ICharacterSubject*>(subject);
		if (character)
			return character->getCursorCenterLocked();
		return false;
	}

	// Rotates horizontally in 45 degree steps, snapping to them.
	void Camera::panUnits(int steps)
	{
		G3D::Vector3 look = cameraGoal.lookVector();
		float heading = atan2(-look.z, -look.x);
		int current = G3D::iRound(heading * 1.2732394933700562f + steps);
		panRadians(heading - current * 0.7853981852531433f);
	}

	// Tilts in 10 degree steps, snapping to them.
	bool Camera::tiltUnits(int steps)
	{
		float elevation = Math::getElevation(cameraGoal.lookVector());
		float degrees = elevation * 57.2957763671875f;
		int current = G3D::iRound(degrees * 0.1f);
		return tiltRadians((current + steps) * 0.1745329350233078f - elevation);
	}

	// Flies the camera with movement keys, speeding up the longer they are held.
	void Camera::moveWithKeys(const MovementKeys& keys, int count)
	{
		if (!keys.up && !keys.down && !keys.left && !keys.right && !keys.w && !keys.s && !keys.a && !keys.d &&
		    !keys.space)
			return;

		float speed = 2.0f;
		if (count > 0x78)
			speed = 8.0f;
		else if (count > 0x3c)
			speed = 4.0f;

		G3D::CoordinateFrame cf = getCameraCoordinateFrame();
		G3D::Vector3 look = cf.lookVector();
		G3D::Vector3 right = cf.rightVector();

		G3D::Vector3 move(0, 0, 0);
		if (keys.up || keys.w)
			move += look * speed;
		if (keys.down || keys.s)
			move -= look * speed;
		if (keys.right || keys.d)
			move += right * speed;
		if (keys.left || keys.a)
			move -= right * speed;
		cf.translation.x += move.x;
		cf.translation.y += move.y;
		cf.translation.z += move.z;

		if (cameraType != FIXED_CAMERA)
		{
			cameraType = FIXED_CAMERA;
			raisePropertyChanged(desc_cameraType);
			if (ICameraOwner* owner = getCameraOwner())
				owner->cameraMoved();
		}

		cameraGoal = cf;
		goalToCamera();
		setCameraFocus(cf.translation + look * 20.0f);
	}

	char sCamera[] = "Camera";

	// Registers the CameraType enum names.
	Reflection::EnumDesc<Camera::CameraType>::EnumDesc() : EnumDescriptor("CameraType", typeid(Camera::CameraType))
	{
		addPair(Camera::FIXED_CAMERA, "Fixed");
		addPair(Camera::WATCH_CAMERA, "Watch");
		addPair(Camera::ATTACH_CAMERA, "Attach");
		addPair(Camera::TRACK_CAMERA, "Track");
		addPair(Camera::FOLLOW_CAMERA, "Follow");
		addPair(Camera::CUSTOM_CAMERA, "Custom");
	}

	// Sets up a camera with a 60 degree field of view looking at the origin.
	Camera::Camera()
	    : Base(),
	      cameraFocus(G3D::Vector3(0, 0, -5)),
	      cameraType(FIXED_CAMERA),
	      animationType(AUTO),
	      cameraExternallyAdjusted(false)
	{
		setName("Camera");
		gCamera.setNearPlaneZ(-1.25);
		gCamera.setFarPlaneZ(-5000);
		gCamera.setFieldOfView(G3D::toRadians(60));

		G3D::CoordinateFrame cameraCoord(G3D::Vector3(0, 5, 5));
		cameraCoord.lookAt(G3D::Vector3::zero());

		setGCameraCoordinateFrame(cameraCoord);
	}

	Camera::~Camera() {}

	// Finds the nearest ancestor that owns a camera.
	ICameraOwner* Camera::getCameraOwner()
	{
		for (Instance* instance = getParent(); instance != NULL; instance = instance->getParent())
		{
			ICameraOwner* cameraOwner = dynamic_cast<ICameraOwner*>(instance);
			if (cameraOwner)
				return cameraOwner;
		}

		return NULL;
	}

	void Camera::getHeadingElevationDistance(float& heading, float& elevation, float& distance)
	{
		Math::getHeadingElevation(cameraGoal, heading, elevation);
		distance = goalToFocusDistance();
	}

	// Sets distance to the focus, clamped to limits; false if already at the limit.
	bool Camera::setDistanceFromTarget(float newDistance)
	{
		G3D::Vector3 lookVector = cameraFocus.translation - cameraGoal.translation;
		float currentDistance = lookVector.magnitude();

		const float min = distanceMin();
		const float max = distanceMax();

		if (newDistance < min && currentDistance == min)
			return false;

		if (newDistance > max && currentDistance == max)
			return false;

		newDistance = G3D::min(max, G3D::max(min, newDistance));

		lookVector *= newDistance;
		cameraGoal.translation = cameraFocus.translation - (lookVector / currentDistance);

		tellCameraMoved();

		return true;
	}

	void Camera::alwaysMode()
	{
		animationType = ALWAYS;
	}

	// Zooms toward or away from the focus for non-character cameras.
	bool Camera::nonCharacterZoom(float in)
	{
		G3D::Vector3 lookVector = cameraFocus.translation - cameraGoal.translation;

		float currentDistance = lookVector.magnitude();
		float newZoomDistance = getNewZoomDistance(currentDistance, in);

		if (newZoomDistance == currentDistance)
			return false;

		cameraGoal.translation -= lookVector * (newZoomDistance / currentDistance - 1.0f);

		tellCameraMoved();

		return true;
	}

	// Zooms a character camera, limited to the character maximum distance.
	bool Camera::characterZoom(float in)
	{
		G3D::Vector3 focusToGoal = cameraGoal.translation - cameraFocus.translation;

		float currentDistance = focusToGoal.magnitude();

		float maxDistance = distanceMaxCharacter();
		float newDistance = getNewZoomDistance(currentDistance, in);
		newDistance = G3D::min(newDistance, maxDistance);

		if (newDistance == currentDistance)
			return false;

		focusToGoal.y = 0.0;
		focusToGoal.unitize();
		focusToGoal.y = newDistance * 0.03f;

		cameraGoal.translation = focusToGoal.direction() * newDistance + cameraFocus.translation;

		return true;
	}

	// Positions the camera from heading, elevation and distance around the focus.
	void Camera::setHeadingElevationDistance(float heading, float elevation, float distance)
	{
		Math::setHeadingElevation(cameraGoal, heading, elevation);
		cameraFocus.rotation = cameraGoal.rotation;

		cameraGoal.translation = cameraFocus.translation - cameraGoal.lookVector() * distance;
		cameraExternallyAdjusted = true;
	}

	// Orbits horizontally by an angle.
	void Camera::panRadians(float angle)
	{
		RBXASSERT(angle > -100);
		RBXASSERT(angle < 100);

		if (angle != 0)
		{
			float heading, elevation, distance;

			getHeadingElevationDistance(heading, elevation, distance);
			heading = Math::radWrap(heading + angle);
			setHeadingElevationDistance(heading, elevation, distance);

			tellCameraMoved();
		}
	}

	// Tilts by an angle, clamped to 81 degrees.
	bool Camera::tiltRadians(float angle)
	{
		if (angle != 0)
		{
			float heading, elevation, distance;
			getHeadingElevationDistance(heading, elevation, distance);

			static float rad = G3D::toRadians(81);
			float newElevation = G3D::clamp(elevation + angle, -rad, rad);

			if (newElevation != elevation)
			{
				setHeadingElevationDistance(heading, newElevation, distance);
				tellCameraMoved();
				return true;
			}
		}

		return false;
	}

	// Updates the goal position and focus according to the camera mode.
	void Camera::updateGoal()
	{
		switch (cameraType)
		{
			case WATCH_CAMERA:
			{
				updateFocus();
				break;
			}
			case ATTACH_CAMERA:
			{
				G3D::Vector3 delta = cameraGoal.translation - cameraFocus.translation;
				float distance = delta.xz().length();

				updateFocus();

				G3D::Vector2 direction = -cameraFocus.lookVector().xz().direction() * distance;
				cameraGoal.translation = cameraFocus.translation + G3D::Vector3(direction.x, delta.y, direction.y);

				break;
			}
			case TRACK_CAMERA:
			{
				G3D::Vector3 oldFocusPt = cameraFocus.translation;
				updateFocus();

				cameraGoal.translation += cameraFocus.translation - oldFocusPt;
				break;
			}
			case FOLLOW_CAMERA:
			{
				G3D::Vector3 delta = cameraFocus.translation - cameraGoal.translation;
				float distance = delta.xz().length();

				updateFocus();

				G3D::Vector2 direction =
				    (cameraFocus.translation.xz() - cameraGoal.translation.xz()).direction() * distance;
				cameraGoal.translation = cameraFocus.translation - G3D::Vector3(direction.x, delta.y, direction.y);

				break;
			}
			case CUSTOM_CAMERA:
			{
				if (ICameraSubject* cameraSubject = getCameraSubject())
					cameraSubject->stepGoalAndFocus(cameraGoal, cameraFocus, cameraExternallyAdjusted);

				cameraExternallyAdjusted = false;
				break;
			}
		}

		cameraGoal.lookAt(cameraFocus.translation);
	}

	// Updates the goal and eases the rendered camera toward it.
	void Camera::onHeartbeat()
	{
		updateGoal();
		G3D::CoordinateFrame adjustedGoal = cameraGoal;
		ICameraSubject* cameraSubject = getCameraSubject();
		ICharacterSubject* characterSubject = dynamic_cast<ICharacterSubject*>(cameraSubject);

		if (characterSubject)
			characterSubject->onHeartBeat(cameraGoal, cameraFocus);

		G3D::CoordinateFrame cameraCoord = gCamera.getCoordinateFrame();
		G3D::CoordinateFrame LerpFrame = cameraCoord.lerp(adjustedGoal, 0.9f);

		setGCameraCoordinateFrame(LerpFrame);

		if (animationType == ALWAYS || !Math::fuzzyEq(LerpFrame, cameraCoord, 0.01f, 0.01f))
		{
			tellCameraMoved();
		}
	}

	// Snaps the rendered camera to the goal.
	void Camera::goalToCamera()
	{
		if (gCamera.getCoordinateFrame() != cameraGoal)
		{
			cameraExternallyAdjusted = true;
			setGCameraCoordinateFrame(cameraGoal);
			raisePropertyChanged(desc_CoordFrame);

			tellCameraMoved();
		}
	}

	// Binary-searches the closest distance at which the box stays in view.
	void Camera::tryZoomExtents(
	    float low, float current, float high, const Extents& extents, const G3D::Rect2D& viewPort)
	{
		RBXASSERT(current >= low);
		RBXASSERT(current <= high);

		if (high - low < 0.1)
			return;

		setDistanceFromTarget(current);
		updateGoal();
		goalToCamera();

		if (extents.containedByFrustum(gCamera.frustum(viewPort)))
		{
			tryZoomExtents(low, (low + current) * 0.5, current, extents, viewPort);
		}
		else
		{
			tryZoomExtents(current, (current + high) * 0.5, high, extents, viewPort);
		}
	}

	void Camera::setCameraCoordinateFrameNoLerp(const G3D::CoordinateFrame& value)
	{
		cameraGoal = value;
		goalToCamera();
	}

	// Frames a model for a thumbnail image without easing.
	void Camera::setImageServerViewNoLerp(const G3D::CoordinateFrame& modelCoord, const G3D::Rect2D& viewPort)
	{
		G3D::Vector3 look = modelCoord.lookVector();

		bool noTilt = (fabs(look.y) > 0.95);
		if (noTilt)
		{
			look = -G3D::Vector3::unitZ();
		}
		else
		{
			look.y = 0;
			look = look.direction();
		}

		G3D::CoordinateFrame lookCoord;

		lookCoord.lookAt(look);
		lookCoord.rotation *= G3D::Matrix3::fromEulerAnglesZXY(G3D::toRadians(45), G3D::toRadians(35), 0.0f);

		look = lookCoord.lookVector();
		lookCoord.translation = (look * 10.0f) + modelCoord.translation;

		lookCoord.lookAt(modelCoord.translation);

		setCameraType(FIXED_CAMERA);
		setCameraFocus(modelCoord.translation);
		setCameraCoordinateFrameNoLerp(lookCoord);
		zoomExtents(viewPort);
		goalToCamera();
	}

	// Scales the distance by the zoom input, within limits.
	float Camera::getNewZoomDistance(float currentDistance, float in)
	{
		float const ZOOM_FACTOR = 0.25f;

		if (in > 0.0f)
		{
			currentDistance = G3D::max<float>(currentDistance / (1.0 + in * ZOOM_FACTOR), distanceMin());
		}
		else if (in < 0.0f)
		{
			return G3D::min<float>(currentDistance * (1.0 - in * ZOOM_FACTOR), distanceMax());
		}

		return currentDistance;
	}

	// Collects primitives of parts the camera should look through.
	void ICameraOwner::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		for (size_t i = 0; i < cameraIgnoreParts.size(); i++)
		{
			if (!cameraIgnoreParts[i].expired())
			{
				PartInstance* part = cameraIgnoreParts[i].lock().get();
				Primitive* prim = part->getPrimitive();

				primitives.push_back(prim);
			}
		}
	}

	// Ignores a single part.
	void ICameraOwner::setCameraIgnoreParts(PartInstance* _set)
	{
		std::vector<PartInstance*> temp;
		temp.push_back(_set);

		setCameraIgnoreParts(temp);
	}

	// Replaces the list of ignored parts, held weakly.
	void ICameraOwner::setCameraIgnoreParts(const std::vector<PartInstance*>& _set)
	{
		cameraIgnoreParts.clear();

		for (size_t i = 0; i < _set.size(); i++)
		{
			PartInstance* part = _set[i];
			boost::weak_ptr<PartInstance> ptr = shared_from(part);

			cameraIgnoreParts.push_back(ptr);
		}
	}
}

#include "v8world/ContactManager.h"
#include "v8world/Primitive.h"
#include "v8datamodel/Filters.h" // FilterCharacterOcclusion 00660210 (testOcclusion)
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
		// Limit how far out the camera can zoom.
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

#include "v8datamodel/BrickColor.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"

#include "v8datamodel/ModelInstance.h" // complete type for the askSetParent dynamic_cast
#include "v8datamodel/Decal.h"
#include "v8datamodel/BodyColors.h"

namespace RBX
{
	const char sShirt[] = "Shirt";
	const char sPants[] = "Pants";
	const char sShirtGraphic[] = "ShirtGraphic";
	const char sClothing[] = "Clothing";
	const char sSkin[] = "Skin";

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Clothing, sClothing,
	    FactoryProduct<Clothing, CharacterAppearance, sClothing> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sClothing);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<ShirtGraphic, sShirtGraphic,
	    FactoryProduct<ShirtGraphic, CharacterAppearance, sShirtGraphic> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sShirtGraphic);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Skin, sSkin,
	    FactoryProduct<Skin, CharacterAppearance, sSkin> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sSkin);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Shirt, sShirt,
	    FactoryProduct<Shirt, Clothing, sShirt> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Clothing::classDescriptor(), sShirt);
		return descriptor;
	}

	template<>
	Reflection::ClassDescriptor& Reflection::Described<Pants, sPants,
	    FactoryProduct<Pants, Clothing, sPants> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Clothing::classDescriptor(), sPants);
		return descriptor;
	}

	// Property descriptors.
	Reflection::BoundProp<TextureId, 1> ShirtGraphic::prop_Graphic("Graphic", "Appearance", &ShirtGraphic::graphic,
	    static_cast<void (ShirtGraphic::*)(const Reflection::PropertyDescriptor&)>(&ShirtGraphic::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Clothing::prop_Outfit1("Outfit1", "Appearance", &Clothing::outfit1,
	    static_cast<void (Clothing::*)(const Reflection::PropertyDescriptor&)>(&Clothing::dataChanged),
	    Reflection::PropertyDescriptor::LEGACY);
	Reflection::BoundProp<TextureId, 1> Clothing::prop_Outfit2("Outfit2", "Appearance", &Clothing::outfit2,
	    static_cast<void (Clothing::*)(const Reflection::PropertyDescriptor&)>(&Clothing::dataChanged),
	    Reflection::PropertyDescriptor::LEGACY);
	static Reflection::PropDescriptor<Shirt, TextureId> prop_ShirtTemplate("ShirtTemplate", "Appearance",
	    &Shirt::getTemplate, &Shirt::setTemplate, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Pants, TextureId> prop_PantsTemplate("PantsTemplate", "Appearance",
	    &Pants::getTemplate, &Pants::setTemplate, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> Skin::prop_SkinColor("SkinColor", "Appearance", &Skin::skinColor,
	    static_cast<void (Skin::*)(const Reflection::PropertyDescriptor&)>(&Skin::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);

	bool CharacterAppearance::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const ModelInstance*>(instance) != NULL;
	}

	// Reapplies the appearance on the server when a property changes.
	void CharacterAppearance::dataChanged(const Reflection::PropertyDescriptor&)
	{
		if (Network::Players::backendProcessing(this, false))
		{
			if (Humanoid* humanoid = Humanoid::modelIsCharacter(getParent()))
				apply(humanoid);
		}
	}

	// Applies or resets the appearance when it moves to a new parent.
	void CharacterAppearance::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);
		if (event.child == this)
		{
			if (Clothing* clothing = dynamic_cast<Clothing*>(this))
				clothing->resetLimbs();
			else if (Network::Players::backendProcessing(this, false))
			{
				if (Humanoid* humanoid = Humanoid::modelIsCharacter(getParent()))
					apply(humanoid);
			}
		}
	}

	// Clothing
	Clothing::Clothing()
	{
		setName("Clothing");
	}

	void Clothing::apply(Humanoid* humanoid)
	{
		if (PartInstance* part = humanoid->getLeftLeg())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getRightLeg())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getTorso())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getLeftArm())
			part->outfitChanged();
		if (PartInstance* part = humanoid->getRightArm())
			part->outfitChanged();
	}

	// Returns the sibling Torso part, if any.
	PartInstance* Clothing::getTorso()
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Torso"));
		return part.get();
	}

	// Returns the sibling Left Leg part, if any.
	PartInstance* Clothing::getLeftLeg()
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Leg"));
		return part.get();
	}

	// Returns the sibling Right Leg part, if any.
	PartInstance* Clothing::getRightLeg()
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Leg"));
		return part.get();
	}

	// Returns the sibling Left Arm part, if any.
	PartInstance* Clothing::getLeftArm()
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Arm"));
		return part.get();
	}

	// Returns the sibling Right Arm part, if any.
	PartInstance* Clothing::getRightArm()
	{
		boost::shared_ptr<PartInstance> part;
		if (getParent())
			part = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Arm"));
		return part.get();
	}

	void Clothing::resetLimbs()
	{
		if (PartInstance* part = getLeftLeg())
			part->outfitChanged();
		if (PartInstance* part = getRightLeg())
			part->outfitChanged();
		if (PartInstance* part = getTorso())
			part->outfitChanged();
		if (PartInstance* part = getLeftArm())
			part->outfitChanged();
		if (PartInstance* part = getRightArm())
			part->outfitChanged();
	}

	TextureId Shirt::getTemplate() const
	{
		return outfit2;
	}

	void Shirt::setTemplate(TextureId value)
	{
		prop_Outfit2.setValue(this, value);
	}

	TextureId Pants::getTemplate() const
	{
		return outfit1;
	}

	void Pants::setTemplate(TextureId value)
	{
		prop_Outfit1.setValue(this, value);
	}

	// ShirtGraphic
	ShirtGraphic::ShirtGraphic()
	{
		setName("Shirt Graphic");
	}

	void ShirtGraphic::apply(Humanoid* humanoid)
	{
		if (PartInstance* torso = humanoid->getTorso())
			if (Decal* decal = torso->findFirstChildOfType<Decal>())
				decal->setTexture(graphic);
	}

	// Skin
	Skin::Skin() : skinColor(BrickColor::lego_226)
	{
		setName("Skin");
	}

	// Paints all body parts with the single skin colour.
	void Skin::apply(Humanoid* humanoid)
	{
		if (PartInstance* part = humanoid->getHead())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getLeftLeg())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getRightLeg())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getTorso())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getLeftArm())
			part->setColor(skinColor);
		if (PartInstance* part = humanoid->getRightArm())
			part->setColor(skinColor);
	}

	const char sBodyColors[] = "BodyColors";

	template<>
	Reflection::ClassDescriptor& Reflection::Described<BodyColors, sBodyColors,
	    FactoryProduct<BodyColors, CharacterAppearance, sBodyColors> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sBodyColors);
		return descriptor;
	}

	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_HeadColor("HeadColor", "Appearance", &BodyColors::headColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_LeftArmColor("LeftArmColor", "Appearance",
	    &BodyColors::leftArmColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_RightArmColor("RightArmColor", "Appearance",
	    &BodyColors::rightArmColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_TorsoColor("TorsoColor", "Appearance",
	    &BodyColors::torsoColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_LeftLegColor("LeftLegColor", "Appearance",
	    &BodyColors::leftLegColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<BrickColor, 1> BodyColors::prop_RightLegColor("RightLegColor", "Appearance",
	    &BodyColors::rightLegColor,
	    static_cast<void (BodyColors::*)(const Reflection::PropertyDescriptor&)>(&BodyColors::dataChanged),
	    Reflection::PropertyDescriptor::STANDARD);

	BodyColors::BodyColors()
	    : headColor(BrickColor::lego_226),
	      leftArmColor(BrickColor::lego_226),
	      rightArmColor(BrickColor::lego_226),
	      torsoColor(BrickColor::lego_28),
	      leftLegColor(BrickColor::lego_23),
	      rightLegColor(BrickColor::lego_23)
	{
		setName("Body Colors");
	}

	// Colours each limb separately unless a Skin overrides it.
	void BodyColors::apply(Humanoid* humanoid)
	{
		if (Instance* parent = getParent())
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(parent))
				if (model->findModifierOfType<Skin>())
					return;
		if (PartInstance* part = humanoid->getHead())
			part->setColor(headColor);
		if (PartInstance* part = humanoid->getLeftLeg())
			part->setColor(leftLegColor);
		if (PartInstance* part = humanoid->getRightLeg())
			part->setColor(rightLegColor);
		if (PartInstance* part = humanoid->getTorso())
			part->setColor(torsoColor);
		if (PartInstance* part = humanoid->getLeftArm())
			part->setColor(leftArmColor);
		if (PartInstance* part = humanoid->getRightArm())
			part->setColor(rightArmColor);
	}
}

#pragma float_control(precise, on, push)

namespace PlayerNativeMaterial
{
	namespace
	{
		struct Cache
		{
			std::map<RBX::BrickColor::Number, G3D::Color4> colors;
			std::map<RBX::BrickColor::Number, G3D::Color4> specular;
			boost::recursive_mutex mutex;
			Cache();
		};

		Cache::Cache() {}

		Cache* cache;
	}
}

void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}
#pragma float_control(pop)
