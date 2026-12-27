// MegaDragger.cpp
// Drags a set of parts together, moving and rotating them without overlapping the world.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "tool/Dragger.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/RootInstance.h"
#include "v8datamodel/MouseCommand.h"

namespace RBX
{
	// 0060e540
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

	// 0060e630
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
	// 0060e700
	MegaDragger::~MegaDragger()
	{
		if (!joined)
		{
			DragUtilities::joinAndStopDragging(dragParts);
		}
	}

	// Unjoins the parts for dragging and makes the camera ignore the part under the mouse.
	// 0060de00
	void MegaDragger::startDragging()
	{
		DragUtilities::unJoinAndSetDragging(dragParts);

		if (PartInstance::nonNullInWorkspace(mousePart.lock()))
		{
			rootInstance->setCameraIgnoreParts(mousePart.lock().get());
		}
		joined = false;
	}

	// 0060dd60
	void MegaDragger::continueDragging()
	{
		DragUtilities::unJoinAndSetDragging(dragParts);
	}

	// Rejoins the parts, restores the camera and sets the insert point above what was dragged.
	// 0060e780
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
	// 0060dec0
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
	// 0060df80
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
	// 0060e100
	G3D::Vector3 MegaDragger::safeMoveYDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveYDrop(primitives, tryDrag, contactManager);
		return result;
	}

	// Returns the collision-safe version of a move without dropping the dragged parts.
	// 0060e180
	G3D::Vector3 MegaDragger::safeMoveNoDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveNoDrop(primitives, tryDrag, contactManager);
		return result;
	}

	// Rotates the dragged parts without letting them end up inside other geometry.
	// 0060e310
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
