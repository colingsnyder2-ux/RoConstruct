// Camera.h
// Declares Camera, AnimationType, CameraType, ZoomType.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/GCamera.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Rect2D.h>
#include <G3D/Array.h>
#include "v8tree/Instance.h"
#include "util/Extents.h"

namespace RBX
{
	class Primitive;
	class ContactManager;
	class ICameraSubject;
	class ICameraOwner;
	struct MovementKeys;   // util/MovementKeys.h (core); forward-declared, only a reference parameter here

	extern char sCamera[];   // INFERRED: ??__E?creator@?$FactoryProduct@...$1?sCamera@...@3PADA (2008 binary) = char array
	class Camera : public DescribedCreatable<Camera, Instance, sCamera>
	{
	private:
		enum AnimationType
		{
			ALWAYS,
			AUTO
		};
	public:
		enum CameraType
		{
			FIXED_CAMERA,
			ATTACH_CAMERA,
			WATCH_CAMERA,
			TRACK_CAMERA,
			FOLLOW_CAMERA,
			CUSTOM_CAMERA,
			NUM_CAMERA_TYPE
		};
		enum ZoomType
		{
			ZOOM_IN_OR_OUT,
			ZOOM_OUT_ONLY,
			ZOOM_CHAR_PART_DRAG,
		};

	private:
		G3D::GCamera gCamera;
		G3D::CoordinateFrame cameraGoal;
		G3D::CoordinateFrame cameraFocus;
		CameraType cameraType;
		AnimationType animationType;
		boost::shared_ptr<Instance> cameraSubject;
		bool cameraExternallyAdjusted;

	private:
		ICameraOwner* getCameraOwner();
	public:
		G3D::Vector3 sub_004d6fb0() const;   // INFERRED: 004d6fb0, placeholder name (identity tier), body byte-proved (Inferred_004d6fb0.cpp)
	private:
		void updateFocus();
		void updateGoal();
		bool characterZoom(float in);
		bool nonCharacterZoom(float in);
		void tryZoomExtents(float low, float current, float high, const RBX::Extents& extents, const G3D::Rect2D& viewPort);
		ContactManager& getContactManager();
		float goalToFocusDistance() const
		{
			return (cameraGoal.translation - cameraFocus.translation).magnitude();
		}
		void setGCameraCoordinateFrame(const G3D::CoordinateFrame& coord);
		G3D::CoordinateFrame computeLineOfSiteGoal();
		// Out of line in the original (005cc0c0 / 005cc690 are called, not inlined, from panRadians/tiltRadians).
		void getHeadingElevationDistance(float& heading, float& elevation, float& distance);
		void setHeadingElevationDistance(float, float, float);
		void tellCameraMoved();
		void getIgnorePrims(G3D::Array<const Primitive*>&);
		virtual bool askSetParent(const Instance* instance) const;
	public:
		Camera();
		virtual ~Camera();
	public:
		const G3D::GCamera& getGCamera() const
		{
			return gCamera;
		}
		void onHeartbeat();
		void autoMode();
		void alwaysMode();
		bool isCharacterCamera() const;
		bool isFirstPersonCamera() const;
		ICameraSubject* getCameraSubject() const;
		Instance* getCameraSubjectInstance() const;
		void setCameraSubject(Instance* newSubject);
		const G3D::CoordinateFrame& getCameraFocus() const
		{
			return cameraFocus;
		}
		void setCameraFocus(const G3D::CoordinateFrame& value);
		G3D::CoordinateFrame getCameraCoordinateFrame() const
		{
			return gCamera.getCoordinateFrame();
		}
		void setCameraCoordinateFrameNoLerp(const G3D::CoordinateFrame& value);
		void goalToCamera();
		CameraType getCameraType() const
		{
			return cameraType;
		}
		void setCameraType(CameraType type);
		bool canZoom(int) const;
		bool canTilt(int) const;
		void onWrapMouse(const G3D::Vector2&);
		bool zoom(float in);
		bool setDistanceFromTarget(float newDistance);
		void zoomExtents(Extents extents, const G3D::Rect2D& viewPort, ZoomType zoomType);
		bool zoomExtents(const G3D::Rect2D& viewPort);
		void panRadians(float angle);
		void panUnits(int);
		bool tiltRadians(float angle);
		bool tiltUnits(int);
		void lookAt(const G3D::Vector3& point);
		void setImageServerViewNoLerp(const G3D::CoordinateFrame& modelCoord, const G3D::Rect2D& viewPort);
		// 005ce6e0 (analog name, placeholder func_005ce6e0; ret 8): tests the nine MovementKeys bytes, then moves the
		// camera by a speed chosen from the held-key count (> 0x78 / > 0x3c); called by Workspace::onEvent 005a351f.
		void moveWithKeys(const MovementKeys& keys, int count);

	public:
		static float distanceDefault();
		static float distanceMin()
		{
			return 0.5f;
		}
		static float distanceMax()
		{
			return 1000.0f;
		}
		static float distanceMaxCharacter()
		{
			return 400.0f;
		}
		static float distanceMinOcclude();
		static float getNewZoomDistance(float currentDistance, float in);
	};
}

namespace RBX
{
	class Instance;
	void recordCameraHistory(const char* name, const Instance* context);
}
