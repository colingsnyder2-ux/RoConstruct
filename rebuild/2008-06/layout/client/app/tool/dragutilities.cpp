// =============================================================================
// dragutilities.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/dragutilities.cpp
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

// DragUtilities::moveAndClean (2008-06), between MegaDragger::finishDragging 0060e780 and DragUtilities::pvsToParts
// 0060e920. Identity: work/2008-06/identity-registry.json ?moveAndClean@DragUtilities@RBX@@SAXPAVPartInstance@2@ABVVector3@G3D@@@Z;
// the only caller is Dragger::movePrimitives 0060fef0 (via PartInstance::fromPrimitive 00599f80). The inactive
// lifetime trial (work/2008-06/shared-layouts/axis-move-tool-lifetime-trial.json) recorded this body exact as movePart.
// Callees: PartInstance::getCoordinateFrame 00598cb0, CoordinateFrame copy 00513220, PartInstance::aligned 005994c0,
// Math::snapToGrid(CoordinateFrame, float) 005deed0 with 0.1f (0081e704), PartInstance::setCoordinateFrame 0059d8a0.
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"
#include "util/Math.h"

namespace RBX
{
	// 0060e840
	void DragUtilities::moveAndClean(PartInstance* part, const G3D::Vector3& pos)
	{
		G3D::CoordinateFrame frame = part->getCoordinateFrame();
		frame.translation += pos;
		if (part->aligned())
		{
			frame = Math::snapToGrid(frame, 0.1f);
		}
		part->setCoordinateFrame(frame);
	}
}

// RBX::DragUtilities part-array helpers (2008-06 DragUtilities unit, after MegaDragger 0060dd60..0060e8ff).
// Identities from work/2008-06/identity-registry.json (decorated-signature votes); bodies after the donor
// tools/rbxgs tool/DragUtilities.cpp (join) and the target bytes (partsToPrimitives has no donor body).
// Callees: weak_ptr<Instance>::lock 005cab00 (folded), PartInstance::nonNullInWorkspace 005995f0,
// PartInstance::join 00598c90, G3D::Array<const void*>::append 0059a190 (folded), Workspace::getMyWorldFast 005a0560.
#include "v8datamodel/Workspace.h"

namespace RBX
{
	// 0060eb30 ?partsToPrimitives@DragUtilities@RBX@@SAPAVWorld@2@ABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@AAV?$Array@PAVPrimitive@RBX@@@G3D@@@Z
	World* DragUtilities::partsToPrimitives(const std::vector<boost::weak_ptr<PartInstance> >& parts, G3D::Array<Primitive*>& primitives)
	{
		World* answer = NULL;

		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
			{
				primitives.append(part->getPrimitive());
				if (!answer)
					answer = Workspace::getMyWorldFast(part.get());
			}
		}

		return answer;
	}

	// 0060ed40 ?join@DragUtilities@RBX@@SAXABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	void DragUtilities::join(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
				part->join();
		}
	}
}

// RBX::DragUtilities::anyPartAlive (2008-06 DragUtilities unit, between hitObjectOrPlane and partsToPrimitives 0060eb30).
// Identity: work/2008-06/identity-registry.json decorated signature; callers MegaDragger 0060dd74 / 0060e7d7.
// Callees: weak_ptr<Instance>::lock 005cab00 (folded), PartInstance::nonNullInWorkspace 005995f0 (shared_ptr by value).

namespace RBX
{
	// 0060ead0 ?anyPartAlive@DragUtilities@RBX@@SA_NABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	bool DragUtilities::anyPartAlive(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (size_t i = 0; i < parts.size(); i++)
		{
			if (PartInstance::nonNullInWorkspace(parts[i].lock()))
				return true;
		}
		return false;
	}
}

// RBX::DragUtilities::computeExtents (2008-06 DragUtilities unit, flags of DragUtilitiesJoin.cpp).
// Identity: registry 0060f2d0 ?computeExtents@DragUtilities@RBX@@SA?AVExtents@2@ABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
// (reference votes); callees partsToPrimitives 0060eb30 and Dragger::computeExtents(Array) 00610070; caller
// MegaDragger::finishDragging 0060e780. Donor tools/rbxgs tool/DragUtilities.cpp body.
#include "tool/Dragger.h"

namespace RBX
{
	// 0060f2d0
	Extents DragUtilities::computeExtents(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;

		partsToPrimitives(parts, primitives);
		return Dragger::computeExtents(primitives);
	}
}

// RBX::DragUtilities::unJoinAndSetDragging 0060ee30 (2008-06 DragUtilities unit, after join 0060ed40; callers
// MegaDragger::startDragging 0060de00 / continueDragging 0060dd60). Declared in tool/DragUtilities.h, defined by no
// other unit; its own unit only because DragUtilitiesJoin.cpp (flags copied from it) is not owned by this batch.
// Statement shape after the 2007 openrbx tool/DragUtilities.cpp. Callees: unJoinFromOutsiders 0060ec60, weak_ptr
// lock 005cab00 (folded), PartInstance::nonNullInWorkspace 005995f0 (shared_ptr by value), setDragging 0059dd20.

namespace RBX
{
	// 0060ee30
	void DragUtilities::unJoinAndSetDragging(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		unJoinFromOutsiders(parts);

		for (unsigned int i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();

			if (PartInstance::nonNullInWorkspace(part))
				part->setDragging(true);
		}
	}
}
