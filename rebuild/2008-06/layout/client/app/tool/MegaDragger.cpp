// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "tool/Dragger.h"
#include "v8world/ContactManager2008.h"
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

	// 0060e630 ??0MegaDragger@RBX@@QAE@PAVPartInstance@1@ABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@PAVRootInstance@1@@Z
	// (vector copy constructor 0060e450).
	MegaDragger::MegaDragger(PartInstance* mousePartPtr, const std::vector<boost::weak_ptr<PartInstance> >& partArray,
	    RootInstance* rootInstance)
	    : mousePart(shared_from(mousePartPtr)),
	      dragParts(partArray),
	      joined(true),
	      rootInstance(rootInstance),
	      contactManager(rootInstance->getWorld()->getContactManager())
	{
	}

	// 0060e700 ??1MegaDragger@RBX@@QAE@XZ (called by ~PartDragTool 00665bd0): when not joined, joinAndStopDragging
	// 0060ef30 on dragParts (+8); then the vector destructor 00590550 and the mousePart weak_ptr (+0/+4) release.
	MegaDragger::~MegaDragger()
	{
		if (!joined)
		{
			DragUtilities::joinAndStopDragging(dragParts);
		}
	}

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

	// 0060e100
	G3D::Vector3 MegaDragger::safeMoveYDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveYDrop(primitives, tryDrag, contactManager);
		return result;
	}

	// 0060e180
	G3D::Vector3 MegaDragger::safeMoveNoDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveNoDrop(primitives, tryDrag, contactManager);
		return result;
	}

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
