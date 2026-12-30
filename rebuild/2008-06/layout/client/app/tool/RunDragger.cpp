// RunDragger.cpp
// RunDragger, MegaDragger, Dragger, and DragUtilities part snapping/dragging.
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
	// Sets the snap surface to the face of the snap part closest to the hit point.
	void RunDragger::SnapInfo::updateSurfaceFromHit()
	{
		G3D::Vector3 hitInSnap = snap->getCoordinateFrame().pointToObjectSpace(hitWorld);
		Extents snapExtents = snap->getExtentsLocal();

		surface = snapExtents.closestFace(hitInSnap);
	}

	void RunDragger::SnapInfo::updateHitFromSurface(const G3D::Ray& mouseRay)
	{
		Extents snapExtents = snap->getExtentsLocal();
		const G3D::CoordinateFrame& cframe = snap->getCoordinateFrame();

		G3D::Ray rayInSnap = cframe.toObjectSpace(mouseRay);
		G3D::Plane plane = snapExtents.getPlane(surface);
		G3D::Vector3 hitInSnap;

		if (Math::intersectRayPlane(rayInSnap, plane, hitInSnap))
		{
			hitWorld = cframe.pointToWorldSpace(hitInSnap);
		}
		else
		{
			RBXASSERT(0);
			Math::intersectRayPlane(rayInSnap, plane, hitInSnap);
		}

		static G3D::Ray debugRay = rayInSnap;
		static G3D::Plane debugPlane = plane;
	}

	// Returns how far the hit point lies outside the snap part's box.
	float RunDragger::SnapInfo::hitOutsideExtents()
	{
		Extents snapExtents = snap->getExtentsLocal();
		G3D::Vector3 hitInSnap = snap->getCoordinateFrame().pointToObjectSpace(hitWorld);
		G3D::Vector3 clipInSnap = hitInSnap.clamp(snapExtents.min(), snapExtents.max());

		return (hitInSnap - clipInSnap).magnitude();
	}

	RunDragger::RunDragger() : workspace(NULL), drag(NULL) {}

	RunDragger::~RunDragger() {}

	// Returns true if the two primitives have a contact and their faces are adjacent.
	bool RunDragger::adjacent(Primitive* p0, Primitive* p1)
	{
		for (Contact* current = p0->getFirstContact(); current != NULL; current = p0->getNextContact(current))
		{
			if (current->otherPrimitive(p0) == p1)
				return current->computeIsAdjacent(0.01f);
		}

		return false;
	}

	bool RunDragger::tooCloseToCamera()
	{
		return (drag->getCoordinateFrame().pointToWorldSpace(dragPointLocal) - mouseRay.origin).magnitude() < 6.0f;
	}

	// Turns the part 90 degrees about the vertical axis.
	void RunDragger::rotatePart(PartInstance* part)
	{
		RBXASSERT(part);

		G3D::CoordinateFrame rotated = part->getCoordinateFrame();
		Math::rotateMatrixAboutY90(rotated.rotation, 1);

		part->setCoordinateFrame(rotated);
	}

	// Builds snap info for the face of a primitive that the mouse ray meets.
	RunDragger::SnapInfo RunDragger::createSnapSurface(Primitive* snap, G3D::Array<NormalId>* ignore)
	{
		RBXASSERT(snap);

		SnapInfo answer;
		answer.snap = snap;

		Extents snapExtents = snap->getExtentsLocal();
		const G3D::CoordinateFrame& cframe = snap->getCoordinateFrame();
		G3D::Ray rayInSnap = cframe.toObjectSpace(mouseRay);

		float bestDistance = 0.0f;
		bool found = false;

		for (int i = 0; i < NORM_UNDEFINED; i++)
		{
			NormalId id = (NormalId)i;

			if (!ignore || ignore->find(id) == ignore->end())
			{
				G3D::Plane plane = snapExtents.getPlane(id);
				if (plane.halfSpaceContainsFinite(rayInSnap.origin))
				{
					G3D::Vector3 hitInSnap;
					if (Math::intersectRayPlane(rayInSnap, plane, hitInSnap))
					{
						G3D::Vector3 hitWorld = cframe.pointToWorldSpace(hitInSnap);
						float distance = (mouseRay.origin - hitWorld).magnitude();
						if (distance > bestDistance)
						{
							bestDistance = distance;
							answer.surface = id;
							found = true;
							answer.hitWorld = hitWorld;
						}
					}
				}
			}
		}

		return found ? answer : SnapInfo();
	}

	bool RunDragger::notTried(Primitive* check, const G3D::Array<Primitive*>& tried)
	{
		RBXASSERT(check != drag);
		return check && tried.find(check) == tried.end();
	}

	// Finds the closest untried contacting primitive passing the proximity test and returns its snap info.
	RunDragger::SnapInfo RunDragger::bestProximatePart(
	    const G3D::Array<Primitive*>& triedSnap, bool (Contact::*proximityTest)(float))
	{
		SnapInfo answer;

		for (Contact* current = drag->getFirstContact(); current != NULL; current = drag->getNextContact(current))
		{
			if ((current->*proximityTest)(0.01f))
			{
				Primitive* otherPrimitive = current->otherPrimitive(drag);
				if (notTried(otherPrimitive, triedSnap))
				{
					SnapInfo testInfo = createSnapSurface(otherPrimitive, NULL);
					if (testInfo.snap && testInfo.hitOutsideExtents() < 1e+10)
						answer = testInfo;
				}
			}
		}

		return answer;
	}

	// Resets a standard part's rotation if its top face is not pointing up.
	void RunDragger::turnUpright(PartInstance* part)
	{
		RBXASSERT(part);

		if (part->getSurfaces().isStandardPart())
		{
			G3D::CoordinateFrame dragCoord = part->getCoordinateFrame();
			if (Math::getClosestObjectNormalId(G3D::Vector3::unitY(), dragCoord.rotation) != NORM_Y)
			{
				dragCoord.rotation = G3D::Matrix3::identity();
				part->setCoordinateFrame(dragCoord);
			}
		}
	}

	// Tilts the part 90 degrees about the axis closest to the camera's right vector.
	void RunDragger::tiltPart(PartInstance* part, const G3D::CoordinateFrame& camera)
	{
		RBXASSERT(part);

		G3D::CoordinateFrame dragCoord = part->getCoordinateFrame();
		G3D::Vector3 axis =
		    Math::getWorldNormal(Math::getClosestObjectNormalId(camera.rightVector(), dragCoord.rotation), dragCoord);
		G3D::Matrix3 tiltM = G3D::Matrix3::fromAxisAngle(axis, G3D::halfPi());

		dragCoord.rotation = tiltM * dragCoord.rotation;
		part->setCoordinateFrame(dragCoord);
	}

	// Returns snap info for the untried part under the mouse, optionally requiring it to be adjacent.
	RunDragger::SnapInfo RunDragger::rayHitsPart(const G3D::Array<Primitive*>& triedSnap, bool forceAdjacent)
	{
		SnapInfo answer;
		PartByLocalCharacter filter(workspace);

		if (PartInstance* mousePart = MouseCommand::getMousePart(
		        mouseRay, workspace->getWorld()->getContactManager(), drag, &filter, answer.hitWorld, 2048.0f))
		{
			answer.snap = mousePart->getPrimitive();
			if (notTried(answer.snap, triedSnap) && (!forceAdjacent || adjacent(answer.snap, drag)))
			{
				answer.updateSurfaceFromHit();
				return answer;
			}
		}

		return SnapInfo();
	}

	// Returns true if the mouse is over a different part nearer than the current snap point.
	bool RunDragger::rayHitsCloserPart()
	{
		G3D::Array<Primitive*> ignoreNone;
		SnapInfo answer = rayHitsPart(ignoreNone, false);

		if (answer.snap && answer.snap != snapInfo.snap)
		{
			if ((answer.hitWorld - mouseRay.origin).magnitude() < (snapInfo.hitWorld - mouseRay.origin).magnitude())
				return true;
		}

		return false;
	}

	// Moves the dragged part vertically out of any parts it overlaps.
	void RunDragger::findSafeY()
	{
		if (workspace->getWorld()->getContactManager().intersectingOthers(drag, 0.01f))
		{
			PartInstance* part = PartInstance::fromPrimitive(drag);
			G3D::Array<Primitive*> dragged;
			dragged.push_back(part->getPrimitive());

			G3D::Vector3 moved =
			    Dragger::safeMoveNoDrop(dragged, G3D::Vector3::zero(), workspace->getWorld()->getContactManager());
			RBXASSERT(moved.x == 0.0f);
			RBXASSERT(moved.y != 0.0f);

			G3D::CoordinateFrame movedFrame = drag->getCoordinateFrame();
			movedFrame.translation += moved;

			dragPart.lock()->setCoordinateFrame(movedFrame);
		}
	}

	// Restores the old placement and lifts the part clear of collisions when nothing can be snapped to.
	void RunDragger::findNoSnapPosition(const G3D::CoordinateFrame& original)
	{
		dragPart.lock()->setCoordinateFrame(original);
		findSafeY();

		RBXASSERT(!workspace->getWorld()->getContactManager().intersectingOthers(drag, 0.01f));
	}

	inline bool RunDragger::colliding()
	{
		return workspace->getWorld()->getContactManager().intersectingOthers(drag, 0.01f);
	}

	// Picks a snap target: the part under the mouse first, then adjacent, then colliding parts.
	RunDragger::SnapInfo RunDragger::findSnap(const G3D::Array<Primitive*>& triedSnap)
	{
		SnapInfo answer;

		answer = rayHitsPart(triedSnap, true);
		if (answer.snap)
			return answer;

		answer = bestProximatePart(triedSnap, &Contact::computeIsAdjacent);
		if (answer.snap)
			return answer;

		answer = bestProximatePart(triedSnap, &Contact::computeIsColliding);
		if (answer.snap)
			return answer;

		answer = rayHitsPart(triedSnap, false);
		if (answer.snap)
			return answer;

		return SnapInfo();
	}

	// Refreshes the raw snap primitive from the weak part pointer, clearing it if the part is gone.
	void RunDragger::smartPtrHackPre()
	{
		boost::shared_ptr<PartInstance> part = snapPart.lock();
		if (PartInstance::nonNullInWorkspace(part))
			snapInfo.snap = part->getPrimitive();
		else
			snapInfo.snap = NULL;
	}

	// Saves the current snap primitive back into a weak part pointer.
	void RunDragger::smartPtrHackPost()
	{
		if (snapInfo.snap)
			snapPart = shared_from(PartInstance::fromPrimitive(snapInfo.snap));
		else
			snapPart.reset();
	}

	// Starts dragging a part, recording the grab point, stopping its motion and turning it upright.
	void RunDragger::init(Workspace* workspace, boost::weak_ptr<PartInstance> part, const G3D::Vector3& hitPoint)
	{
		this->workspace = workspace;
		dragPart = part;
		drag = part.lock()->getPrimitive();
		dragPointLocal = drag->getCoordinateFrame().pointToObjectSpace(hitPoint);
		drag->setVelocity(Velocity::zero());
		snapInfo = SnapInfo();
		turnUpright(dragPart.lock().get());
	}

	bool RunDragger::fallOffPart(bool& changed)
	{
		G3D::Array<NormalId> tried;
		while (snapInfo.snap)
		{
			Face snapFace = snapInfo.snap->getFaceInWorld(snapInfo.surface);
			Face dragFace = drag->getFaceInWorld(dragSurface);
			if (Face::hasOverlap(snapFace, dragFace, -0.01f))
				break;
			tried.append(snapInfo.surface);
			snapInfo = createSnapSurface(snapInfo.snap, &tried);
			if (!snapInfo.snap)
				break;
			changed = moveDragPart();
		}
		return snapInfo.snap == NULL;
	}

	// Moves the dragged part along the mouse ray, trying snap targets until one fits.
	bool RunDragger::snap(const G3D::Ray& ray)
	{
		smartPtrHackPre();
		mouseRay = ray;
		G3D::CoordinateFrame original = drag->getCoordinateFrame();
		G3D::Array<Primitive*> tried;

		if (snapInfo.snap)
			snapInfo.updateHitFromSurface(mouseRay);
		else
			snapInfo = findSnap(tried);

		while (snapInfo.snap)
		{
			if (!notTried(snapInfo.snap, tried))
				break;
			tried.append(snapInfo.snap);
			bool moved = moveDragPart();
			if (fallOffPart(moved) || colliding() || rayHitsCloserPart() || tooCloseToCamera())
			{
				snapInfo = findSnap(tried);
			}
			else
			{
				smartPtrHackPost();
				return moved;
			}
		}

		findNoSnapPosition(original);
		smartPtrHackPost();
		return false;
	}

	// Aligns the dragged face to the snap face on the integer grid and reports whether it fits.
	bool RunDragger::snapDragPart()
	{
		Face snapFace = snapInfo.snap->getFaceInWorld(snapInfo.surface);
		Face dragFace = drag->getFaceInWorld(dragSurface);
		G3D::Vector3 snapCorner = snapFace[0];
		G3D::Vector3 dragCorner = dragFace[0];
		G3D::CoordinateFrame snapCoord(snapInfo.snap->getCoordinateFrame().rotation, snapCorner);
		G3D::Vector3 dragInSnap = snapCoord.pointToObjectSpace(dragCorner);
		G3D::Vector3 snapped = Math::iRoundVector3(dragInSnap);
		G3D::Vector3 offset = snapCoord.pointToWorldSpace(snapped) - dragCorner;
		G3D::CoordinateFrame newCoord = drag->getCoordinateFrame();
		newCoord.translation += offset;
		dragPart.lock()->setCoordinateFrame(newCoord);
		if (snapped != snapInfo.lastDragSnap)
		{
			snapInfo.lastDragSnap = snapped;
			return true;
		}
		return false;
	}

	// Aligns the part to the snap surface and moves it to follow the mouse along that face.
	bool RunDragger::moveDragPart()
	{
		const G3D::CoordinateFrame& snapCoord = snapInfo.snap->getCoordinateFrame();
		G3D::Vector3 snapNormal = Math::getWorldNormal(snapInfo.surface, snapCoord);
		G3D::Matrix3 dragRotation = drag->getCoordinateFrame().rotation;
		G3D::Matrix3 aligned = Math::alignAxesClosest(dragRotation, snapCoord.rotation);
		G3D::Matrix3 relative = dragRotation.transpose() * aligned;
		G3D::Matrix3 rotation = snapCoord.rotation * relative.transpose();
		Math::orthonormalizeIfNecessary(rotation);
		G3D::CoordinateFrame dragCoord(rotation, drag->getCoordinateFrame().translation);
		drag->setCoordinateFrame(dragCoord);
		dragSurface = Math::getClosestObjectNormalId(-snapNormal, rotation);
		G3D::Ray dragRay =
		    G3D::Ray::fromOriginAndDirection(dragCoord.pointToWorldSpace(dragPointLocal), mouseRay.direction);
		G3D::Ray rayInDrag = dragCoord.toObjectSpace(dragRay);
		Extents dragExtents = drag->getExtentsLocal();
		G3D::Plane plane = dragExtents.getPlane(dragSurface);
		Math::intersectRayPlane(rayInDrag, plane, dragHitLocal);
		G3D::Vector3 clipped = dragHitLocal.clamp(dragExtents.min() * 100.0f, dragExtents.max() * 100.0f);
		dragCoord.translation = (dragCoord.translation - dragCoord.pointToWorldSpace(clipped)) + snapInfo.hitWorld;
		dragPart.lock()->setCoordinateFrame(dragCoord);
		return snapDragPart();
	}

	MegaDragger::MegaDragger(
	    PartInstance* mousePartPtr, const std::vector<PVInstance*>& pvInstances, RootInstance* rootInstance)
	    : mousePart(shared_from(mousePartPtr)),
	      dragParts(),
	      joined(true),
	      rootInstance(rootInstance),
	      contactManager(rootInstance->getWorld()->getContactManager())
	{
		DragUtilities::pvsToParts(pvInstances, dragParts);
	}

	MegaDragger::MegaDragger(PartInstance* mousePartPtr, const std::vector<boost::weak_ptr<PartInstance> >& partArray,
	    RootInstance* rootInstance)
	    : mousePart(shared_from(mousePartPtr)),
	      dragParts(partArray),
	      joined(true),
	      rootInstance(rootInstance),
	      contactManager(rootInstance->getWorld()->getContactManager())
	{
	}

	// Finishes the drag by rejoining the parts if that has not already happened.
	MegaDragger::~MegaDragger()
	{
		if (!joined)
		{
			DragUtilities::joinAndStopDragging(dragParts);
		}
	}

	// Unjoins the parts for dragging and makes the camera ignore the part under the mouse.
	void MegaDragger::startDragging()
	{
		DragUtilities::unJoinAndSetDragging(dragParts);

		if (PartInstance::nonNullInWorkspace(mousePart.lock()))
		{
			rootInstance->setCameraIgnoreParts(mousePart.lock().get());
		}
		joined = false;
	}

	void MegaDragger::continueDragging()
	{
		DragUtilities::unJoinAndSetDragging(dragParts);
	}

	// Rejoins the parts, restores the camera and sets the insert point above what was dragged.
	void MegaDragger::finishDragging()
	{
		rootInstance->clearCameraIgnoreParts();
		DragUtilities::joinAndStopDragging(dragParts);
		if (DragUtilities::anyPartAlive(dragParts))
		{
			rootInstance->setInsertPoint(DragUtilities::computeExtents(dragParts).topCenter());
		}
		joined = true;
	}

	// Returns the point the mouse ray hits on another object or the ground, ignoring the dragged parts.
	G3D::Vector3 MegaDragger::hitObjectOrPlane(const UIEvent& uiEvent)
	{
		G3D::Vector3 result;
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);
		DragUtilities::hitObjectOrPlane(
		    contactManager, MouseCommand::getUnitMouseRay(uiEvent, rootInstance), &primitives, result);
		return result;
	}

	// Snaps the dragged parts to the grid if the part under the mouse is not aligned.
	void MegaDragger::alignAndCleanParts()
	{
		if (PartInstance::nonNullInWorkspace(mousePart.lock()))
		{
			PartInstance* part = mousePart.lock().get();

			if (!part->aligned())
			{
				G3D::CoordinateFrame snap = part->worldSnapLocation();
				G3D::CoordinateFrame snapToGrid = Math::snapToGrid(snap, Dragger::dragSnap());
				DragUtilities::move(dragParts, snap, snapToGrid);
			}
		}
		DragUtilities::clean(dragParts);
	}

	// Returns the collision-safe version of a move that lets the dragged parts drop.
	G3D::Vector3 MegaDragger::safeMoveYDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveYDrop(primitives, tryDrag, contactManager);
		return result;
	}

	// Returns the collision-safe version of a move without dropping the dragged parts.
	G3D::Vector3 MegaDragger::safeMoveNoDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveNoDrop(primitives, tryDrag, contactManager);
		return result;
	}

	// Rotates the dragged parts without letting them end up inside other geometry.
	void MegaDragger::safeRotate(const G3D::Matrix3& rotMatrix)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		Dragger::safeRotate(primitives, rotMatrix, contactManager);
	}

	bool MegaDragger::mousePartAlive()
	{
		return PartInstance::nonNullInWorkspace(mousePart.lock());
	}

	bool MegaDragger::anyDragPartAlive()
	{
		return DragUtilities::anyPartAlive(dragParts);
	}

	// Moves the dragged parts along a line as far as is safe and returns the movement made.
	G3D::Vector3 MegaDragger::safeMoveAlongLine(const G3D::Vector3& delta)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);
		if (primitives.size() > 0)
		{
			G3D::Vector3 result = Dragger::safeMoveAlongLine(primitives, delta, contactManager);
			return result;
		}
		return G3D::Vector3::zero();
	}
}
