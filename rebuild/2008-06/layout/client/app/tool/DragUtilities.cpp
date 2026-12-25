// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "tool/Dragger.h"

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

	// 0060eb30 ?partsToPrimitives@DragUtilities@RBX@@SAPAVWorld@2@ABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@AAV?$Array@PAVPrimitive@RBX@@@G3D@@@Z
	World* DragUtilities::partsToPrimitives(
	    const std::vector<boost::weak_ptr<PartInstance> >& parts, G3D::Array<Primitive*>& primitives)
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

	// 0060f2d0
	Extents DragUtilities::computeExtents(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;

		partsToPrimitives(parts, primitives);
		return Dragger::computeExtents(primitives);
	}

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

	// 0060ecd0 ?joinToOutsiders@DragUtilities@RBX@@SAXABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	void DragUtilities::joinToOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->createJointsToWorld(primitives);
	}

	// 0060ef30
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

	void DragUtilities::unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->destroyJointsToWorld(primitives);
	}

	void DragUtilities::clean(PartInstance* part)
	{
		if (part->aligned())
		{
			const G3D::CoordinateFrame& coord = part->getCoordinateFrame();
			G3D::CoordinateFrame snapped = Math::snapToGrid(coord, 0.1f);

			if (snapped != coord)
			{
				part->setCoordinateFrame(snapped);
			}
		}
	}

	void DragUtilities::clean(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (unsigned int i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();

			if (part)
			{
				clean(part.get());
			}
		}
	}

	void DragUtilities::move(
	    const std::vector<boost::weak_ptr<PartInstance> >& parts, G3D::CoordinateFrame from, G3D::CoordinateFrame to)
	{
		for (unsigned int i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();

			if (part)
			{
				G3D::CoordinateFrame meInFrom = from.toObjectSpace(part->getCoordinateFrame());
				Math::orthonormalizeIfNecessary(meInFrom.rotation);
				part->setCoordinateFrame(to * meInFrom);
			}
		}
	}

	__declspec(noinline) void collectPrimitives(const Instance* object, std::vector<Primitive*>& output)
	{
		if (const PartInstance* part = dynamic_cast<const PartInstance*>(object))
			output.push_back(const_cast<Primitive*>(part->getPrimitive()));
		for (size_t i = 0; i < object->numChildren(); ++i)
			collectPrimitives(object->getChild(i), output);
	}

	void DragUtilities::getPrimitives(const Instance* object, std::vector<Primitive*>& output)
	{
		collectPrimitives(object, output);
	}

	Extents Dragger::computeExtents(const std::vector<Primitive*>& primitives)
	{
		Extents result = Extents::negativeInfiniteExtents();
		for (unsigned i = 0; i < primitives.size(); ++i)
		{
			Primitive* primitive = primitives[i];
			G3D::Vector3 half = primitive->getGeometry()->getGridSize() * 0.5f;
			Extents world = Extents(-half, half).toWorldSpace(primitive->getCoordinateFrame());
			result.unionWith(world);
		}
		return result;
	}
}

template class std::_Vector_const_iterator<RBX::Primitive*, std::allocator<RBX::Primitive*> >;
template class std::_Vector_iterator<RBX::Primitive*, std::allocator<RBX::Primitive*> >;

namespace RBX
{
	// 0060e920: the two functions share one body in the shipped code
	void DragUtilities::pvsToParts(const std::vector<PVInstance*>& pvInstances, std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (unsigned int i = 0; i < pvInstances.size(); ++i)
			PartInstance::findParts(pvInstances[i], parts);
	}

	void DragUtilities::instancesToParts(const std::vector<Instance*>& instances, std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (unsigned int i = 0; i < instances.size(); ++i)
			PartInstance::findParts(instances[i], parts);
	}
}
