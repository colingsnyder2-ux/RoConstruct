// GeometryService.cpp
// Spatial queries on the workspace: parts in a box and ray hit points.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters.h"

namespace RBX
{
	char sGeometryService[] =
	    "Geometry";

	GeometryService::GeometryService() : Base(static_cast<const char*>(sGeometryService)), workspace(NULL) {}

	void GeometryService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (newProvider)
			workspace = newProvider->create<Workspace>();
	}

	// Collects the parts touching a box.
	void GeometryService::getPartsTouchingExtents(
	    const Extents& extents, const Primitive* ignore, G3D::Array<PartInstance*>& result)
	{
		if (workspace)
		{
			ContactManager& contactManager = workspace->getWorld()->getContactManager();
			primitives.fastClear();
			contactManager.getPrimitivesTouchingExtents(extents, ignore, primitives);
			for (int i = 0; i < primitives.size(); ++i)
				result.append(PartInstance::fromPrimitive(primitives[i]));
		}
	}

	// Casts a ray that ignores one model and non-colliding parts and returns the hit point.
	G3D::Vector3 GeometryService::getHitLocationFilterStairs(Instance* filterModel, G3D::Ray ray)
	{
		if (!workspace)
			return G3D::Vector3::ZERO;

		FilterStairs filter(filterModel);
		ContactManager& contactManager = workspace->getWorld()->getContactManager();
		G3D::Vector3 hitPoint(0.0f, 0.0f, 0.0f);
		std::vector<const Primitive*> ignore;
		Primitive* hit = contactManager.getHit(ray, &ignore, &filter, hitPoint);
		if (!hit)
			hitPoint = ray.unit().origin + ray.direction;

		return hitPoint;
	}
}

#include "v8datamodel/PhysicsService.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	const char sPhysicsService[] = "PhysicsService";

	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventAdded(
	    "AssemblyAdded", "part");
	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventRemoved(
	    "AssemblyRemoved", "part");

	PhysicsService::~PhysicsService() {}

	// Announces and records a part whose physics turned on.
	void PhysicsService::onAdded(PartInstance* part)
	{
		eventAdded.fire(this, shared_from(part));
		std::pair<std::set<PartInstance*>::iterator, bool> result = parts.insert(part);
	}

	void PhysicsService::onRemoved(PartInstance* part)
	{
		parts.erase(part);
		eventRemoved.fire(this, shared_from(part));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOn event)
	{
		onAdded(PartInstance::fromPrimitive(event.primitive));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOff event)
	{
		onRemoved(PartInstance::fromPrimitive(event.primitive));
	}

	// Moves the physics on and off listeners from the old world to the new one.
	void PhysicsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (Workspace* workspace = ServiceProvider::find<Workspace>(oldProvider))
		{
			World* world = workspace->getWorld();
			Notifier<World, AssemblyPhysicsOn>::disconnect(world, this);
			Notifier<World, AssemblyPhysicsOff>::disconnect(world, this);
		}
		if (Workspace* workspace = ServiceProvider::find<Workspace>(newProvider))
		{
			World* world = workspace->getWorld();
			Notifier<World, AssemblyPhysicsOn>::connect(world, this);
			Notifier<World, AssemblyPhysicsOff>::connect(world, this);
		}
	}
}
