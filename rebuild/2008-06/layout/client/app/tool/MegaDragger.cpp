// =============================================================================
// MegaDragger.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/MegaDragger.cpp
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

// MegaDragger drag/move methods (2008-06). Identities from work/2008-06/identity-registry.json
// (decorated-signature + identity-closure votes); callees: DragUtilities 0060eb30/0060ead0/0060f2d0,
// Dragger::safeMoveYDrop 00610830, Dragger::safeMoveNoDrop 00610930, MouseCommand::getUnitMouseRay 00615c30,
// ICameraOwner::setCameraIgnoreParts 00641f40, RootInstance::setInsertPoint 00590030.
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "tool/Dragger.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/RootInstance.h"
#include "v8datamodel/MouseCommand.h"

namespace RBX
{
	// 0060e540 ??0MegaDragger@RBX@@QAE@PAVPartInstance@1@ABV?$vector@PAVPVInstance@RBX@@...@PAVRootInstance@1@@Z
	// (shared_from<PartInstance> 00618a40; new(4) vector proxy; joined +0x20, rootInstance +0x24, contactManager
	// +0x28 = world (+0x2e4) ->contactManager (+0x84); then pvsToParts 0060e920, which the registry names
	// collectDragParts after an identical folded body).
	MegaDragger::MegaDragger(PartInstance* mousePartPtr, const std::vector<PVInstance*>& pvInstances, RootInstance* rootInstance)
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
	MegaDragger::MegaDragger(PartInstance* mousePartPtr, const std::vector<boost::weak_ptr<PartInstance> >& partArray, RootInstance* rootInstance)
		: mousePart(shared_from(mousePartPtr)),
		  dragParts(partArray),
		  joined(true),
		  rootInstance(rootInstance),
		  contactManager(rootInstance->getWorld()->getContactManager())
	{
	}

	// 0060e700 ??1MegaDragger@RBX@@QAE@XZ (called by ~PartDragTool 00665bd0): when not joined, joinAndStopDragging
	// 0060ef30 on dragParts (+8); then the vector destructor 00590550 and the mousePart weak_ptr (+0/+4) release.
	// Donor tools/rbxgs tool/MegaDragger.cpp (RBXASSERT compiled out).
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
		DragUtilities::hitObjectOrPlane(contactManager, MouseCommand::getUnitMouseRay(uiEvent, rootInstance), &primitives, result);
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
}

namespace RBX {
bool MegaDragger::mousePartAlive()
	{
		return PartInstance::nonNullInWorkspace(mousePart.lock());
	}
}

namespace RBX {
bool MegaDragger::anyDragPartAlive() { return DragUtilities::anyPartAlive(dragParts); }
G3D::Vector3 MegaDragger::safeMoveAlongLine(const G3D::Vector3& delta) {
    G3D::Array<Primitive*> primitives;
    DragUtilities::partsToPrimitives(dragParts, primitives);
    if (primitives.size() > 0) {
        G3D::Vector3 result = Dragger::safeMoveAlongLine(primitives, delta, contactManager);
        return result;
    }
    return G3D::Vector3::zero();
}
}
