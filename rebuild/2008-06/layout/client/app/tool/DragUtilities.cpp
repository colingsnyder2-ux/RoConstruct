// DragUtilities.cpp
// Helpers for dragging parts: unjoining, grid cleanup, moving and searching for free space.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "tool/Dragger.h"
#include "v8world/ContactManager.h"

namespace RBX
{
	// Offsets a part by a delta, snapping it to the 0.1 grid if it is aligned.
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

	// Collects the primitives of the parts still in the workspace and returns their world.
	// 0060eb30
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

	// Joins each live part to its neighbours.
	// 0060ed40
	void DragUtilities::join(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
				part->join();
		}
	}

	// Returns true if any of the parts is still in the workspace.
	// 0060ead0
	bool DragUtilities::anyPartAlive(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		for (size_t i = 0; i < parts.size(); i++)
		{
			if (PartInstance::nonNullInWorkspace(parts[i].lock()))
				return true;
		}
		return false;
	}

	// Returns the combined bounding extents of the parts.
	// 0060f2d0
	Extents DragUtilities::computeExtents(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;

		partsToPrimitives(parts, primitives);
		return Dragger::computeExtents(primitives);
	}

	// Breaks joints to parts outside the set and marks every live part as being dragged.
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

	// Creates joints between the dragged parts and the rest of the world.
	// 0060ecd0
	void DragUtilities::joinToOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->createJointsToWorld(primitives);
	}

	// Joins the parts to their surroundings and clears their dragging flag.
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

	// Breaks joints between the given parts and the rest of the world.
	void DragUtilities::unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->destroyJointsToWorld(primitives);
	}

	// Snaps an aligned part's frame to a tenth-stud grid if it has drifted.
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

	// Grid-snaps every part in the list that still exists.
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

	// Moves parts so their placement relative to one frame is kept relative to another.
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

	// Gathers the primitives of all parts in an instance tree.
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

	// Computes the world bounding box around a set of primitives.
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

	// Moves primitives along a line only as far as they stay clear, returning the move made.
	G3D::Vector3 Dragger::safeMoveAlongLine(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& delta, ContactManager& contactManager)
	{
		if (primitives.size() == 0)
			return G3D::Vector3::zero();
		G3D::Vector3 result(G3D::Vector3::zero());
		if (delta != G3D::Vector3::zero())
			safePlaceAlongLine(primitives, G3D::Vector3::zero(), delta, result, contactManager);
		return result;
	}

	// Moves primitives toward a goal in grid steps and records the position reached.
	void Dragger::movePrimitivesGoal(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& goal, G3D::Vector3& previous)
	{
		G3D::Vector3 difference = goal - previous;
		G3D::Vector3 movement = Math::toGrid(difference, dragSnap());
		if (movement != G3D::Vector3::zero())
		{
			movePrimitives(primitives, movement);
			previous = goal;
		}
	}

	// Searches between start and end for the farthest position that does not collide.
	void Dragger::safePlaceAlongLine(const G3D::Array<Primitive*>& primitives, const G3D::Vector3& start,
	    const G3D::Vector3& end, G3D::Vector3& result, ContactManager& manager)
	{
		movePrimitivesGoal(primitives, end, result);
		if (!intersectingWorldOrOthers(primitives, manager))
			return;
		G3D::Vector3 average = (start + end) * 0.51f;
		G3D::Vector3 midpoint = Math::toGrid(average, dragSnap());
		movePrimitivesGoal(primitives, midpoint, result);
		bool intersecting = intersectingWorldOrOthers(primitives, manager);
		if (midpoint == end)
		{
			if (intersecting)
				movePrimitivesGoal(primitives, start, result);
		}
		else if (intersecting)
			safePlaceAlongLine(primitives, start, midpoint, result, manager);
		else
			safePlaceAlongLine(primitives, midpoint, end, result, manager);
	}

	G3D::Vector3 Dragger::toGrid(const G3D::Vector3& v)
	{
		return Math::toGrid(v, dragSnap());
	}

	// Moves every primitive's part by the given offset.
	// 0060fef0
	void Dragger::movePrimitives(const G3D::Array<Primitive*>& primitives, const G3D::Vector3& delta)
	{
		if (delta != G3D::Vector3::zero())
		{
			for (int i = 0; i < primitives.size(); ++i)
			{
				Primitive* primitive = primitives[i];
				PartInstance* part = PartInstance::fromPrimitive(primitive);
				DragUtilities::moveAndClean(part, delta);
			}
		}
	}

	// Returns the world-space bounding box covering all the primitives.
	// 00610070
	Extents Dragger::computeExtents(const G3D::Array<Primitive*>& primitives)
	{
		Extents result = Extents::negativeInfiniteExtents();
		for (int i = 0; i < primitives.size(); ++i)
		{
			Primitive* primitive = primitives[i];
			G3D::Vector3 half = primitive->getGeometry()->getGridSize() * 0.5f;
			Extents world = Extents(-half, half).toWorldSpace(primitive->getCoordinateFrame());
			result.unionWith(world);
		}
		return result;
	}

	__declspec(noinline) bool Dragger::intersectingWorldOrOthers(
	    const G3D::Array<Primitive*>& primitives, ContactManager& contactManager)
	{
		Extents group = computeExtents(primitives);
		return group.min().y < -0.01f || contactManager.intersectingOthers(primitives, 0.01f);
	}

	void Dragger::movePrimitivesDelta(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& delta, G3D::Vector3& movedSoFar)
	{
		movePrimitives(primitives, delta);
		movedSoFar = toGrid(movedSoFar + delta);
	}

	// Raises primitives in small steps until they stop intersecting.
	void Dragger::searchUpFine(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 0.1f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar) && intersectingWorldOrOthers(primitives, contactManager))
		{
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 0.1f, 0.0f), movedSoFar);
		}
	}

	// Lowers primitives in small steps until they touch something, then backs up.
	void Dragger::searchDownFine(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -0.1f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar))
		{
			if (intersectingWorldOrOthers(primitives, contactManager))
			{
				searchUpFine(primitives, movedSoFar, contactManager);
				return;
			}
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -0.1f, 0.0f), movedSoFar);
		}
	}

	// Raises primitives in large steps until clear, then settles back down finely.
	void Dragger::searchUpGross(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 1.2f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar))
		{
			if (!intersectingWorldOrOthers(primitives, contactManager))
			{
				searchDownFine(primitives, movedSoFar, contactManager);
				return;
			}
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, 1.2f, 0.0f), movedSoFar);
		}
	}

	// Lowers primitives in large steps until they hit something, then backs up finely.
	void Dragger::searchDownGross(
	    const G3D::Array<Primitive*>& primitives, G3D::Vector3& movedSoFar, ContactManager& contactManager)
	{
		movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -1.2f, 0.0f), movedSoFar);
		while (!Math::isNanInfDenormVector3(movedSoFar))
		{
			if (intersectingWorldOrOthers(primitives, contactManager))
			{
				searchUpFine(primitives, movedSoFar, contactManager);
				return;
			}
			movePrimitivesDelta(primitives, G3D::Vector3(0.0f, -1.2f, 0.0f), movedSoFar);
		}
	}

	// Moves primitives and then drops or lifts them so they rest on whatever is below.
	G3D::Vector3 Dragger::safeMoveYDrop(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& tryMove, ContactManager& contactManager)
	{
		if (primitives.size() == 0)
		{
			return G3D::Vector3::zero();
		}

		G3D::Vector3 moved = tryMove - G3D::Vector3(0.0f, 1.2f, 0.0f);
		moved = Math::toGrid(moved, 0.1f);

		movePrimitives(primitives, moved);

		if (intersectingWorldOrOthers(primitives, contactManager))
			searchUpGross(primitives, moved, contactManager);
		else
			searchDownGross(primitives, moved, contactManager);

		return moved;
	}

	// Moves primitives by an offset and pushes them up if they end up intersecting.
	G3D::Vector3 Dragger::safeMoveNoDrop(
	    const G3D::Array<Primitive*>& primitives, const G3D::Vector3& tryMove, ContactManager& contactManager)
	{
		G3D::Vector3 movedSoFar(0.0f, 0.0f, 0.0f);

		if (primitives.size() == 0)
		{
			return G3D::Vector3::zero();
		}

		if (tryMove != G3D::Vector3::zero())
		{
			movePrimitives(primitives, tryMove);
			movedSoFar += tryMove;
		}

		if (intersectingWorldOrOthers(primitives, contactManager))
			searchUpGross(primitives, movedSoFar, contactManager);

		return movedSoFar;
	}

	// computeExtents 00610070, center (0.5f 00819bac), toGrid inline (Math::toGrid 005dee10, 0.1f), identity 00513e20,
	// toObjectSpace 0060e8f0, CoordinateFrame * 00476700 twice, fromPrimitive 00599f80, setCoordinateFrame 0059d8a0.
	void Dragger::safeRotate(
	    const G3D::Array<Primitive*>& primitives, const G3D::Matrix3& rotate, ContactManager& contactManager)
	{
		if (primitives.size() != 0)
		{
			G3D::Vector3 center = toGrid(computeExtents(primitives).center());

			G3D::CoordinateFrame centerCoord(center);
			G3D::CoordinateFrame rotationCoord(rotate, G3D::Vector3::zero());

			for (int i = 0; i < primitives.size(); i++)
			{
				Primitive* primitive = primitives[i];
				G3D::CoordinateFrame primInCenter = centerCoord.toObjectSpace(primitive->getCoordinateFrame());
				G3D::CoordinateFrame newPrimInCenter = rotationCoord * primInCenter;
				G3D::CoordinateFrame primInWorld = centerCoord * newPrimInCenter;
				PartInstance* part = PartInstance::fromPrimitive(primitive);
				part->setCoordinateFrame(primInWorld);
			}
		}
	}
}
