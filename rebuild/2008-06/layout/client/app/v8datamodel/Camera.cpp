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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/Seat.h"
#include "util/Color.h"

namespace RBX
{
	G3D::Color3 BrickColor::color3() const
	{
		G3D::Color4 color = color4();
		return G3D::Color3(color.r, color.g, color.b);
	}

	G3D::Color3uint8 BrickColor::color3uint8() const
	{
		G3D::Color4uint8 color = color4uint8();
		return G3D::Color3uint8(color.r, color.g, color.b);
	}

	BrickColor BrickColor::closest(G3D::Color3uint8 color)
	{
		return closest(G3D::Color4uint8(color, 0));
	}

	G3D::Color4uint8 BrickColor::color4uint8() const
	{
		return BrickMap::singleton().map1.find(number)->second;
	}

	// Returns the palette colour with the smallest summed RGB difference.
	BrickColor BrickColor::closest(G3D::Color4uint8 color)
	{
		Number number = lego_194;
		int closestDistance = 10000;
		std::map<Number, G3D::Color4uint8>::iterator it = BrickMap::singleton().map1.begin();
		std::map<Number, G3D::Color4uint8>::iterator end = BrickMap::singleton().map1.end();
		for (; it != end; ++it) {
			int distance = abs(it->second.r - color.r);
			distance += abs(it->second.g - color.g);
			distance += abs(it->second.b - color.b);
			if (distance < closestDistance) {
				number = it->first;
				if (distance == 0) break;
				closestDistance = distance;
			}
		}
		return BrickColor(number);
	}

	// Registers a palette entry in the colour and name maps.
	void BrickColor::BrickMap::insert(Number number, unsigned char r, unsigned char g, unsigned char b,
	    std::string name)
	{
		G3D::Color4uint8 color;
		color.r = r;
		color.g = g;
		color.b = b;

		allColors.push_back(BrickColor(number));

		std::pair<Number, G3D::Color4uint8> uint8Entry(number, color);
		map1.insert(uint8Entry);

		std::pair<Number, G3D::Color4> colorEntry(number, color);
		map2.insert(colorEntry);

		std::pair<Number, std::string> nameEntry(number, name);
		map3.insert(nameEntry);
	}

	void BrickColor::BrickMap::insertPaletteItem(Number number)
	{
		colorPalette.push_back(BrickColor(number));
	}

	// Maps a colour to its nearest entry in the reduced palette.
	void BrickColor::BrickMap::generatePaletteMap(Number number)
	{
		float closestDistance = 10000.0f;
		int match = 0;
		G3D::Color4 color = map2[number];

		std::vector<BrickColor>::iterator iter = colorPalette.begin();
		std::vector<BrickColor>::iterator end = colorPalette.end();

		for (; iter != end; iter++)
		{
			if (iter->number == number)
			{
				match = std::distance(colorPalette.begin(), iter);
				break;
			}

			G3D::Color3 paletteColor = map2[iter->number];

			float distance = fabs(color.r - paletteColor.r);
			distance += fabs(color.g - paletteColor.g);
			distance += fabs(color.b - paletteColor.b);

			if (distance < closestDistance)
			{
				match = std::distance(colorPalette.begin(), iter);
				if (distance == 0.0f)
					break;
				closestDistance = distance;
			}
		}

		paletteMap[number] = match;
	}

	// Computes the palette mapping for every colour.
	void BrickColor::BrickMap::generatePaletteMap()
	{
		std::vector<BrickColor>::iterator iter = allColors.begin();
		std::vector<BrickColor>::iterator end = allColors.end();

		for (; iter != end; iter++)
		{
			generatePaletteMap(iter->number);
		}
	}

	// Fills the colour table with every brick colour.
	BrickColor::BrickMap::BrickMap()
	{
		insert(lego_1, 242, 243, 242, "White");
		insert(lego_2, 161, 165, 162, "Grey");
		insert(lego_3, 249, 233, 153, "Light yellow");
		insert(lego_5, 215, 197, 153, "Brick yellow");
		insert(lego_6, 194, 218, 184, "Light green (Mint)");
		insert(lego_9, 232, 186, 199, "Light reddish violet");
		insert(lego_11, 128, 187, 219, "Pastel Blue");
		insert(lego_12, 203, 132, 66, "Light orange brown");
		insert(lego_18, 204, 142, 104, "Nougat");
		insert(lego_21, 196, 40, 27, "Bright red");
		insert(lego_22, 196, 112, 160, "Med. reddish violet");
		insert(lego_23, 13, 105, 171, "Bright blue");
		insert(lego_24, 245, 205, 47, "Bright yellow");
		insert(lego_25, 98, 71, 50, "Earth orange");
		insert(lego_26, 27, 42, 52, "Black");
		insert(lego_27, 109, 110, 108, "Dark grey");
		insert(lego_28, 40, 127, 70, "Dark green");
		insert(lego_29, 161, 196, 139, "Medium green");
		insert(lego_36, 243, 207, 155, "Lig. Yellowich orange");
		insert(lego_37, 75, 151, 74, "Bright green");
		insert(lego_38, 160, 95, 52, "Dark orange");
		insert(lego_39, 193, 202, 222, "Light bluish violet");
		insert(lego_40, 236, 236, 236, "Transparent");
		insert(lego_41, 205, 84, 75, "Tr. Red");
		insert(lego_42, 193, 223, 240, "Tr. Lg blue");
		insert(lego_43, 123, 182, 232, "Tr. Blue");
		insert(lego_44, 247, 241, 141, "Tr. Yellow");
		insert(lego_45, 180, 210, 227, "Light blue");
		insert(lego_47, 217, 133, 108, "Tr. Flu. Reddish orange");
		insert(lego_48, 132, 182, 141, "Tr. Green");
		insert(lego_49, 248, 241, 132, "Tr. Flu. Green");
		insert(lego_50, 236, 232, 222, "Phosph. White");
		insert(lego_100, 238, 196, 182, "Light red");
		insert(lego_101, 218, 134, 121, "Medium red");
		insert(lego_102, 110, 153, 201, "Medium blue");
		insert(lego_103, 199, 193, 183, "Light grey");
		insert(lego_104, 107, 50, 123, "Bright violet");
		insert(lego_105, 226, 155, 63, "Br. yellowish orange");
		insert(lego_106, 218, 133, 64, "Bright orange");
		insert(lego_107, 0, 143, 155, "Bright bluish green");
		insert(lego_108, 104, 92, 67, "Earth yellow");
		insert(lego_110, 67, 84, 147, "Bright bluish violet");
		insert(lego_111, 191, 183, 177, "Tr. Brown");
		insert(lego_112, 104, 116, 172, "Medium bluish violet");
		insert(lego_113, 228, 173, 200, "Tr. Medi. reddish violet");
		insert(lego_115, 199, 210, 60, "Med. yellowish green");
		insert(lego_116, 85, 165, 175, "Med. bluish green");
		insert(lego_118, 183, 215, 213, "Light bluish green");
		insert(lego_119, 164, 189, 70, "Br. yellowish green");
		insert(lego_120, 217, 228, 167, "Lig. yellowish green");
		insert(lego_121, 231, 172, 88, "Med. yellowish orange");
		insert(lego_123, 211, 111, 76, "Br. reddish orange");
		insert(lego_124, 146, 57, 120, "Bright reddish violet");
		insert(lego_125, 234, 184, 145, "Light orange");
		insert(lego_126, 165, 165, 203, "Tr. Bright bluish violet");
		insert(lego_127, 220, 188, 129, "Gold");
		insert(lego_128, 174, 122, 89, "Dark nougat");
		insert(lego_131, 156, 163, 168, "Silver");
		insert(lego_133, 213, 115, 61, "Neon orange");
		insert(lego_134, 216, 221, 86, "Neon green");
		insert(lego_135, 116, 134, 156, "Sand blue");
		insert(lego_136, 135, 124, 144, "Sand violet");
		insert(lego_137, 224, 152, 100, "Medium orange");
		insert(lego_138, 149, 138, 115, "Sand yellow");
		insert(lego_140, 32, 58, 86, "Earth blue");
		insert(lego_141, 39, 70, 44, "Earth green");
		insert(lego_143, 207, 226, 247, "Tr. Flu. Blue");
		insert(lego_145, 121, 136, 161, "Sand blue metallic");
		insert(lego_146, 149, 142, 163, "Sand violet metallic");
		insert(lego_147, 147, 135, 103, "Sand yellow metallic");
		insert(lego_148, 87, 88, 87, "Dark grey metallic");
		insert(lego_149, 22, 29, 50, "Black metallic");
		insert(lego_150, 171, 173, 172, "Light grey metallic");
		insert(lego_151, 120, 144, 129, "Sand green");
		insert(lego_153, 149, 121, 118, "Sand red");
		insert(lego_154, 123, 46, 47, "Dark red");
		insert(lego_157, 255, 246, 123, "Tr. Flu. Yellow");
		insert(lego_158, 225, 164, 194, "Tr. Flu. Red");
		insert(lego_168, 117, 108, 98, "Gun metallic");
		insert(lego_176, 151, 105, 91, "Red flip/flop");
		insert(lego_178, 180, 132, 85, "Yellow flip/flop");
		insert(lego_179, 137, 135, 136, "Silver flip/flop");
		insert(lego_180, 215, 169, 75, "Curry");
		insert(lego_190, 249, 214, 46, "Fire Yellow");
		insert(lego_191, 232, 171, 45, "Flame yellowish orange");
		insert(lego_192, 105, 64, 39, "Reddish brown");
		insert(lego_193, 207, 96, 36, "Flame reddish orange");
		insert(lego_194, 163, 162, 164, "Medium stone grey");
		insert(lego_195, 70, 103, 164, "Royal blue");
		insert(lego_196, 35, 71, 139, "Dark Royal blue");
		insert(lego_198, 142, 66, 133, "Bright reddish lilac");
		insert(lego_199, 99, 95, 97, "Dark stone grey");
		insert(lego_200, 130, 138, 93, "Lemon metalic");
		insert(lego_208, 229, 228, 222, "Light stone grey");
		insert(lego_209, 176, 142, 68, "Dark Curry");
		insert(lego_210, 112, 149, 120, "Faded green");
		insert(lego_211, 121, 181, 181, "Turquoise");
		insert(lego_212, 159, 195, 233, "Light Royal blue");
		insert(lego_213, 108, 129, 183, "Medium Royal blue");
		insert(lego_216, 143, 76, 42, "Rust");
		insert(lego_217, 124, 92, 69, "Brown");
		insert(lego_218, 150, 112, 159, "Reddish lilac");
		insert(lego_219, 107, 98, 155, "Lilac");
		insert(lego_220, 167, 169, 206, "Light lilac");
		insert(lego_221, 205, 98, 152, "Bright purple");
		insert(lego_222, 228, 173, 200, "Light purple");
		insert(lego_223, 220, 144, 149, "Light pink");
		insert(lego_224, 240, 213, 160, "Light brick yellow");
		insert(lego_225, 235, 184, 127, "Warm yellowish orange");
		insert(lego_226, 253, 234, 140, "Cool yellow");
		insert(lego_232, 125, 187, 221, "Dove blue");
		insert(lego_268, 52, 43, 117, "Medium lilac");

		insertPaletteItem(lego_1);
		insertPaletteItem(lego_208);
		insertPaletteItem(lego_194);
		insertPaletteItem(lego_199);
		insertPaletteItem(lego_26);
		insertPaletteItem(lego_21);
		insertPaletteItem(lego_24);
		insertPaletteItem(lego_226);
		insertPaletteItem(lego_23);
		insertPaletteItem(lego_107);
		insertPaletteItem(lego_102);
		insertPaletteItem(lego_11);
		insertPaletteItem(lego_45);
		insertPaletteItem(lego_135);
		insertPaletteItem(lego_106);
		insertPaletteItem(lego_105);
		insertPaletteItem(lego_141);
		insertPaletteItem(lego_28);
		insertPaletteItem(lego_37);
		insertPaletteItem(lego_119);
		insertPaletteItem(lego_29);
		insertPaletteItem(lego_151);
		insertPaletteItem(lego_38);
		insertPaletteItem(lego_192);
		insertPaletteItem(lego_104);
		insertPaletteItem(lego_9);
		insertPaletteItem(lego_101);
		insertPaletteItem(lego_5);
		insertPaletteItem(lego_153);
		insertPaletteItem(lego_217);
		insertPaletteItem(lego_18);
		insertPaletteItem(lego_125);

		generatePaletteMap();
	}

	BrickColor::BrickMap& BrickColor::BrickMap::singleton()
	{
		static BrickMap map;
		return map;
	}

	const std::vector<BrickColor>& BrickColor::colorPalette()
	{
		return BrickMap::singleton().colorPalette;
	}

	unsigned BrickColor::getClosestPaletteIndex() const
	{
		return BrickMap::singleton().paletteMap[number];
	}

	// Finds a colour by name, falling back to the default grey.
	BrickColor BrickColor::parse(const char* name)
	{
		std::map<enum Number, std::string>::const_iterator iter = BrickMap::singleton().map3.begin();
		std::map<enum Number, std::string>::const_iterator end = BrickMap::singleton().map3.end();

		for (; iter != end; iter++)
		{
			if (iter->second == name)
				return BrickColor(iter->first);
		}

		return BrickColor(lego_194);
	}

	BrickColor BrickColor::random()
	{
		int index = G3D::iRandom(0, (int)BrickMap::singleton().colorPalette.size() - 1);
		return BrickMap::singleton().colorPalette[index];
	}

	// Returns the nearest brick colour to an RGB colour.
	BrickColor BrickColor::closest(G3D::Color3 color)
	{
		G3D::Color4 c4;
		c4.r = color.r;
		c4.g = color.g;
		c4.b = color.b;

		return closest(c4);
	}

	// Returns the nearest brick colour to an RGBA colour.
	BrickColor BrickColor::closest(G3D::Color4 color)
	{
		float closestDistance = 10000.0f;
		Number number = lego_194;

		std::map<enum Number, G3D::Color4>::iterator iter = BrickMap::singleton().map2.begin();
		std::map<enum Number, G3D::Color4>::iterator end = BrickMap::singleton().map2.end();

		for (; iter != end; iter++)
		{
			float distance = fabs(iter->second.r - color.r);
			distance += fabs(iter->second.g - color.g);
			distance += fabs(iter->second.b - color.b);

			if (distance < closestDistance)
			{
				number = iter->first;
				if (distance == 0.0f)
					break;
				closestDistance = distance;
			}
		}

		return BrickColor(number);
	}

	// Builds from a colour number, using the default if the number is unknown.
	BrickColor::BrickColor(int number)
	{
		std::map<enum Number, G3D::Color4uint8>::iterator it = BrickMap::singleton().map1.find((Number)number);
		if (it != BrickMap::singleton().map1.end())
			this->number = it->first;
		else
			this->number = lego_194;
	}

	const std::string& BrickColor::name() const
	{
		return BrickMap::singleton().map3.find(number)->second;
	}

	G3D::Color4 BrickColor::color4() const
	{
		return BrickMap::singleton().map2.find(number)->second;
	}
}

typedef boost::shared_ptr<RBX::Instance> InstancePtr;
typedef boost::function1<void, InstancePtr, std::allocator<void> > InstanceFn1;
typedef boost::slot<boost::function<void(InstancePtr)> > InstanceSlot;

#define INST(C)                                                                                                        \
typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::C, InstancePtr>,                                      \
							   boost::_bi::list2<boost::_bi::value<RBX::C*>, boost::arg<1>>>                           \
		C##Bind;                                                                                                       \
	template void InstanceFn1::assign_to<C##Bind>(const C##Bind&);                                                     \
	template InstanceSlot::slot(const C##Bind&);
INST(Accoutrement)
INST(Tool)
INST(Flag)
INST(Seat)

namespace RBX
{
	const G3D::Color3& Color::red()
	{
		static G3D::Color3 c(173 / 255.0f, 35 / 255.0f, 35 / 255.0f);
		return c;
	}

	const G3D::Color3& Color::blue()
	{
		static G3D::Color3 c(42 / 255.0f, 75 / 255.0f, 215 / 255.0f);
		return c;
	}

	const G3D::Color3& Color::green()
	{
		static G3D::Color3 c(29 / 255.0f, 105 / 255.0f, 20 / 255.0f);
		return c;
	}

	const G3D::Color3& Color::purple()
	{
		static G3D::Color3 c(129 / 255.0f, 38 / 255.0f, 192 / 255.0f);
		return c;
	}

	const G3D::Color3& Color::orange()
	{
		static G3D::Color3 c(255 / 255.0f, 146 / 255.0f, 51 / 255.0f);
		return c;
	}

	const G3D::Color3& Color::yellow()
	{
		static G3D::Color3 c(255 / 255.0f, 238 / 255.0f, 51 / 255.0f);
		return c;
	}

	const G3D::Color3& Color::pink()
	{
		static G3D::Color3 c(255 / 255.0f, 205 / 255.0f, 243 / 255.0f);
		return c;
	}
}

#include "v8datamodel/Value.h"
#include "util/Sound.h"
#include "LuaHtmlBinder.h" // first: MFC/ATL before windows.h; CLuaFunction
#include "LuaArgs.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "util/MeshId.h"
namespace RBX { namespace Reflection { template<> inline const Type& Type::singleton<MeshId>() { return Type::singleton<ContentId>(); } } }
#include "LogReports.h"
#include "reflection/signal.inl"
#include "LogManager.h"
#include <atlsafe.h>

namespace RBX
{
	char sIntValue[] = "IntValue";
	char sBoolValue[] = "BoolValue";
	char sDoubleValue[] = "NumberValue";
	char sStringValue[] = "StringValue";
	char sVector3Value[] = "Vector3Value";
	char sCFrameValue[] = "CFrameValue";
	char sColor3Value[] = "Color3Value";
	char sBrickColorValue[] = "BrickColorValue";
	char sObjectValue[] = "ObjectValue";

	// util/Object.h declares Creator::create() only: slot 0 of each Value Creator vtable.

	template <typename ValueType, const char* ClassName>
	Value<ValueType, ClassName>::Value() : value(defaultValue)
	{
		setName("Value");
	}

	template <typename ValueType, const char* ClassName>
	bool Value<ValueType, ClassName>::askSetParent(const Instance*) const
	{
		return true;
	}

	template <typename ValueType, const char* ClassName>
	void Value<ValueType, ClassName>::onValueChanged(const Reflection::PropertyDescriptor&)
	{
		desc_ValueChanged.fire(this, value);
	}

#define DEFINE_VALUE_TYPE(T, N, D) \
	template <> \
	const T Value<T, N>::defaultValue = D; \
	template <> \
	Reflection::BoundProp<T, 1> Value<T, N>::desc_Value( \
	    "Value", "Data", &Value<T, N>::value, &Value<T, N>::onValueChanged, Reflection::PropertyDescriptor::STANDARD); \
	template <> \
	Reflection::SignalDesc<Value<T, N>, void(T)> Value<T, N>::desc_ValueChanged("Changed", "value");

	DEFINE_VALUE_TYPE(int, sIntValue, 0)
	DEFINE_VALUE_TYPE(bool, sBoolValue, false)
	DEFINE_VALUE_TYPE(double, sDoubleValue, 0)
	DEFINE_VALUE_TYPE(std::string, sStringValue, std::string())
	DEFINE_VALUE_TYPE(G3D::Vector3, sVector3Value, G3D::Vector3())
	DEFINE_VALUE_TYPE(G3D::CoordinateFrame, sCFrameValue, G3D::CoordinateFrame())
	DEFINE_VALUE_TYPE(G3D::Color3, sColor3Value, G3D::Color3())
	DEFINE_VALUE_TYPE(BrickColor, sBrickColorValue, BrickColor::random())

	Reflection::RefPropDescriptor<ObjectValue, Instance> ObjectValue::desc_Value(
	    "Value", "Data", &ObjectValue::getValue, &ObjectValue::setValue, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<ObjectValue, void(boost::shared_ptr<Instance>)> ObjectValue::desc_ValueChanged(
	    "Changed", "value");

	bool ObjectValue::askSetParent(const Instance*) const
	{
		return true;
	}

	Instance* ObjectValue::getValue() const
	{
		return value.get();
	}

	// compare, assign shared_from(newValue), raisePropertyChanged(desc_Value), fire desc_ValueChanged.
	void ObjectValue::setValue(Instance* newValue)
	{
		if (value.get() != newValue)
		{
			value = shared_from(newValue);
			raisePropertyChanged(desc_Value);
			desc_ValueChanged.fire(this, value);
		}
	}

	// The classDescriptor calls are in the order the original makes them.
	void registerValueClasses()
	{
		IntValue::classDescriptor();
		DoubleValue::classDescriptor();
		BoolValue::classDescriptor();
		StringValue::classDescriptor();
		Vector3Value::classDescriptor();
		CFrameValue::classDescriptor();
		Color3Value::classDescriptor();
		BrickColorValue::classDescriptor();
		ObjectValue::classDescriptor();
	}

	ObjectValue::ObjectValue()
	{
		std::string name("Value");
		Instance::setName(name);
	}

// Value::genericConvert<MeshId>

	namespace Reflection
	{
		// Returns the value as a mesh ID, parsing it from a string if needed.
		template <>
		MeshId& Value::genericConvert<MeshId>()
		{
			MeshId* id = boost::any_cast<MeshId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				MeshId v;
				if (StringConverter<MeshId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<MeshId>();
					return *boost::any_cast<MeshId>(&value);
				}
			}
			throw std::runtime_error(G3D::format(
			    "Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<MeshId>().tag.name.c_str()));
		}
	}
}

SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection* values);
extern template const char* std::basic_string<char>::c_str() const;

// Fills a VARIANT according to the value's type.
void __cdecl valueToVariant(RBX::Reflection::Value* value, VARIANT* result)
{
	if (value->isVoid())
	{
		result->vt = VT_NULL;
		return;
	}
	if (value->isType<int>())
	{
		ATL::CComVariant v(value->cast<int>());
		v.Detach(result);
		return;
	}
	if (value->isType<bool>())
	{
		ATL::CComVariant v(value->cast<bool>());
		v.Detach(result);
		return;
	}
	if (value->isType<float>())
	{
		ATL::CComVariant v(value->cast<float>());
		v.Detach(result);
		return;
	}
	if (value->isType<double>())
	{
		ATL::CComVariant v(value->cast<double>());
		v.Detach(result);
		return;
	}
	if (value->isType<std::string>())
	{
		ATL::CComVariant v(value->cast<std::string>().c_str());
		v.Detach(result);
		return;
	}
	if (value->isType<RBX::ContentId>())
	{
		ATL::CComVariant v(value->cast<RBX::ContentId>().c_str());
		v.Detach(result);
		return;
	}
	if (value->isType<RBX::Reflection::ValueCollection>())
	{
		ATL::CComVariant v(makeSafeArray(
		    const_cast<RBX::Reflection::ValueCollection*>(&value->asRef<RBX::Reflection::ValueCollection>())));
		v.Detach(result);
		return;
	}
	result->vt = VT_EMPTY;
}

// Copies a value list into a new array of VARIANTs.
SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection* values)
{
	ATL::CComSafeArray<VARIANT> array;
	array.Create(static_cast<ULONG>(values->size()));
	for (unsigned int i = 0; i < values->size(); i++)
	{
		RBX::Reflection::Value* value = &(*values)[i];
		VARIANT* dest = &array[(LONG)i];
		valueToVariant(value, dest);
	}
	return array.Detach();
}

using namespace RBX;
using namespace RBX::Reflection;
typedef boost::shared_ptr<Instance> InstancePtr;

#define ADAPTER1(T) template void SignalDescImpl<1, void(T)>::GenericSlotAdapter::operator()(T);
ADAPTER1(std::string)
ADAPTER1(InstancePtr)
ADAPTER1(double)
ADAPTER1(G3D::Vector3)
ADAPTER1(G3D::CoordinateFrame)
ADAPTER1(G3D::Color3)
ADAPTER1(BrickColor)

template G3D::Vector3 boost::any_cast<G3D::Vector3>(const boost::any&);

template RBX::Reflection::Value::Value(const float&);

#pragma float_control(precise, on, push)

#pragma float_control(pop)

#pragma float_control(precise, on, push)

namespace RBX
{
	namespace Reflection
	{
		// Converts a stored string value into a mesh ID.
		template <>
		MeshId& Value::convert<MeshId>()
		{
			if (isType<std::string>())
			{
				value = MeshId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<
				    ContentId>();
			}
			return genericConvert<MeshId>();
		}
	}
}
#pragma float_control(pop)

#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"

namespace RBX
{
	ScriptMouseCommand::~ScriptMouseCommand()
	{
		mouse->setCommand(NULL);

		mouse->disconnect_all_slots();
	}

	TextureId ScriptMouseCommand::getCursorId() const
	{
		return mouse->getIcon();
	}

	void ScriptMouseCommand::onMouseHover(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	void ScriptMouseCommand::onMouseIdle(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	MouseCommand* ScriptMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	MouseCommand* ScriptMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	MouseCommand* ScriptMouseCommand::onPeekKeyDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	ScriptMouseCommand::ScriptMouseCommand(Workspace* workspace) : MouseCommand(workspace)
	{
		mouse = Creatable<Instance>::create<Mouse>();
		mouse->setCommand(this);
	}

	const Name& ScriptMouseCommand::getName() const
	{
		return Name::declare<sMouse>();
	}
}

#include "v8datamodel/Teams.h"

namespace RBX
{
	const char sTeam[] = "Team";

	static Reflection::PropDescriptor<Team, int> prop_Score(
	    "Score", "Data", &Team::getScore, &Team::setScore, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Team, BrickColor> prop_Color(
	    "TeamColor", "Data", &Team::getTeamColor, &Team::setTeamColor, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Team, bool> prop_AutoAssignable("AutoAssignable", "Data",
	    &Team::getAutoAssignable, &Team::setAutoAssignable, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> Team::prop_AutoColorCharacters(
	    "AutoColorCharacters", "Data", &Team::autoColorCharacters, Reflection::PropertyDescriptor::STANDARD);

	Team::Team() : score(0), autoAssignable(true), autoColorCharacters(true)
	{
		setName(sTeam);
		color = BrickColor::lego_1;
	}

	bool Team::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const Teams*>(instance) != 0;
	}

	int Team::getScore() const
	{
		return score;
	}

	// Sets the score and notifies on change.
	void Team::setScore(int newScore)
	{
		if (score != newScore)
		{
			score = newScore;
			raisePropertyChanged(prop_Score);
		}
	}

	BrickColor Team::getTeamColor() const
	{
		return color;
	}

	// Sets the team colour and notifies on change.
	void Team::setTeamColor(BrickColor newColor)
	{
		if (color != newColor)
		{
			color = newColor;
			raisePropertyChanged(prop_Color);
		}
	}

	bool Team::getAutoAssignable() const
	{
		return autoAssignable;
	}

	// Sets whether players are auto-assigned and notifies on change.
	void Team::setAutoAssignable(bool value)
	{
		if (autoAssignable != value)
		{
			autoAssignable = value;
			raisePropertyChanged(prop_AutoAssignable);
		}
	}
}
