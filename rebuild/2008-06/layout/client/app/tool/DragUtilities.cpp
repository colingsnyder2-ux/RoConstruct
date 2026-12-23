// DragUtilities::moveAndClean (2008-06), between MegaDragger::finishDragging 0060e780 and DragUtilities::pvsToParts
// 0060e920. Identity: work/2008-06/identity-registry.json ?moveAndClean@DragUtilities@RBX@@SAXPAVPartInstance@2@ABVVector3@G3D@@@Z;
// the only caller is Dragger::movePrimitives 0060fef0 (via PartInstance::fromPrimitive 00599f80). The inactive
// lifetime trial recorded this body exact as movePart.
// Callees: PartInstance::getCoordinateFrame 00598cb0, CoordinateFrame copy 00513220, PartInstance::aligned 005994c0,
// Math::snapToGrid(CoordinateFrame, float) 005deed0 with 0.1f (0081e704), PartInstance::setCoordinateFrame 0059d8a0.
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"
#include "util/Math.h"
#include "v8datamodel/Workspace.h"
#include "tool/Dragger.h"
#include "v8world/World.h"
#include "v8world/Primitive.h"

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
// Callees: weak_ptr<Instance>::lock 005cab00 (folded), PartInstance::nonNullInWorkspace 005995f0,
// PartInstance::join 00598c90, G3D::Array<const void*>::append 0059a190 (folded), Workspace::getMyWorldFast 005a0560.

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

// ---- merged from DragUtilities_joinToOutsiders.cpp ----
namespace RBX
{
	// 0060ecd0 ?joinToOutsiders@DragUtilities@RBX@@SAXABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	void DragUtilities::joinToOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->createJointsToWorld(primitives);
	}

	// 0060ef30 ?joinAndStopDragging@DragUtilities@RBX@@SAXABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	//. Identity: its first call is joinToOutsiders 0060ecd0 (whose only caller it
	// is), then per part weak_ptr lock 005cab00, PartInstance::nonNullInWorkspace 005995f0, setDragging(false) 0059dd20
	// and, for a single part, setLinearVelocity 0059da10 / setRotationalVelocity 0059dad0 with the inline
	void DragUtilities::joinAndStopDragging(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		joinToOutsiders(parts);

		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
			{
				part->setDragging(false);
				if (parts.size() == 1)
				{
					part->setLinearVelocity(G3D::Vector3::zero());
					part->setRotationalVelocity(G3D::Vector3::zero());
				}
			}
		}
	}
}

// ---- merged from DragUtilities_unJoinFromOutsiders.cpp ----
namespace RBX
{
	void DragUtilities::unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->destroyJointsToWorld(primitives);
	}
}

// ---- merged from DragPrimitiveBounds.cpp ----
namespace RBX
{
void DragUtilities::clean(PartInstance* part)
{
    if (part->aligned()) {
        const G3D::CoordinateFrame& coord = part->getCoordinateFrame();
        G3D::CoordinateFrame snapped = Math::snapToGrid(coord, 0.1f);

        if (snapped != coord) {
            part->setCoordinateFrame(snapped);
        }
    }
}

void DragUtilities::clean(const std::vector<boost::weak_ptr<PartInstance> >& parts)
{
    for (unsigned int i = 0; i < parts.size(); i++) {
        boost::shared_ptr<PartInstance> part = parts[i].lock();

        if (part) {
            clean(part.get());
        }
    }
}

void DragUtilities::move(const std::vector<boost::weak_ptr<PartInstance> >& parts, G3D::CoordinateFrame from, G3D::CoordinateFrame to)
{
    for (unsigned int i = 0; i < parts.size(); i++) {
        boost::shared_ptr<PartInstance> part = parts[i].lock();

        if (part) {
            G3D::CoordinateFrame meInFrom = from.toObjectSpace(part->getCoordinateFrame());
            Math::orthonormalizeIfNecessary(meInFrom.rotation);
            part->setCoordinateFrame(to * meInFrom);
        }
    }
}

__declspec(noinline) void collectPrimitives(const Instance* object, std::vector<Primitive*>& output) {
    if (const PartInstance* part = dynamic_cast<const PartInstance*>(object))
        output.push_back(const_cast<Primitive*>(part->getPrimitive()));
    for (size_t i = 0; i < object->numChildren(); ++i)
        collectPrimitives(object->getChild(i), output);
}
void DragUtilities::getPrimitives(const Instance* object, std::vector<Primitive*>& output) {
    collectPrimitives(object, output);
}
Extents Dragger::computeExtents(const std::vector<Primitive*>& primitives) {
    Extents result = Extents::negativeInfiniteExtents();
    for (unsigned i = 0; i < primitives.size(); ++i) {
        Primitive* primitive = primitives[i];
        G3D::Vector3 half = primitive->getGeometry()->getGridSize() * 0.5f;
        Extents world = Extents(-half, half).toWorldSpace(primitive->getCoordinateFrame());
        result.unionWith(world);
    }
    return result;
}
}

template class std::_Vector_const_iterator<RBX::Primitive *,std::allocator<RBX::Primitive *> >;
template class std::_Vector_iterator<RBX::Primitive *,std::allocator<RBX::Primitive *> >;
