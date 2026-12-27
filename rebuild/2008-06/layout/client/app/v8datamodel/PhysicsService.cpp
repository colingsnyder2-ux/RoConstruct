// PhysicsService.cpp
// Service that tracks which parts currently have physics active.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/Workspace.h"
#include "util/Object.inl"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	const char sPhysicsService[] = "PhysicsService"; // 0083f858

	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventAdded(
	    "AssemblyAdded", "part");
	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventRemoved(
	    "AssemblyRemoved", "part");

	PhysicsService::~PhysicsService() {}

	// Announces and records a part whose physics turned on.
	void PhysicsService::onAdded(PartInstance* part)
	{
		eventAdded.fire(this, shared_from(part));
		// The named result keeps the original 0x18-byte frame (a discarded insert result uses 0x10).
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
