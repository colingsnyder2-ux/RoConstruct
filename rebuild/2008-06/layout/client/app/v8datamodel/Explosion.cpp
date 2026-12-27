// Explosion.cpp
// Explosion object: applies blast impulses to nearby parts, signals hits and draws the blast.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Explosion.h"

#include "v8datamodel/PartInstance.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Workspace.h"
#include "reflection/reflection.inl"
#include "reflection/signal.inl"
#include "v8datamodel/ForceField.h"

namespace RBX
{
	char sExplosion[] = "Explosion";

	Explosion::Explosion() : blastRadius(4.0f), blastPressure(500000.0f), age(0.0f)
	{
		setName("Explosion");
	}

	// Moves the step listener to the new run service.
	void Explosion::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<RunService, Stepped>::disconnect(
		    ServiceProvider::find<RunService>(oldProvider), dynamic_cast<Listener<RunService, Stepped>*>(this));
		Notifier<RunService, Stepped>::connect(
		    ServiceProvider::find<RunService>(newProvider), dynamic_cast<Listener<RunService, Stepped>*>(this));
	}

// INFERRED: 0062a290 is a 5-byte jump to RBX::FactoryProduct<class RBX::Explosion,class RBX::Instance,RBX::sExplosion>::~FactoryProduct<class RBX::Explosion,class RBX::Instance,RBX::sExplosion>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.

	static Reflection::PropDescriptor<Explosion, float> propBlastRadius("BlastRadius", "Data",
	    &Explosion::getBlastRadius, &Explosion::setBlastRadius, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Explosion::propBlastPressure(
	    "BlastPressure", "Data", &Explosion::blastPressure, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> Explosion::propPosition(
	    "Position", "Data", &Explosion::position, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<Explosion, void(boost::shared_ptr<Instance>, float)> signal_Hit("Hit", "part", "distance");

	bool Explosion::askSetParent(const Instance*) const
	{
		return true;
	}

	// Sets the blast radius, clamped to 0 through 100.
	void Explosion::setBlastRadius(float _blastRadius)
	{
		float newRadius = G3D::clamp(_blastRadius, 0.0f, 100.0f);
		if (blastRadius != newRadius)
		{
			blastRadius = newRadius;
			raisePropertyChanged(propBlastRadius);
		}
	}

	// Raises the Hit signal for each part inside the blast that is large enough to count.
	void Explosion::signalBlast(const G3D::Array<Primitive*>& primitives)
	{
		if (!signal_Hit.empty(this))
		{
			for (int i = 0; i < primitives.size(); i++)
			{
				Primitive* current = primitives[i];

				if (blastRadius * 2.0f > current->getRadius())
				{
					if (Instance* part = PartInstance::fromPrimitive(current))
					{
						float distance = (current->getCoordinateFrame().translation - position).magnitude();
						signal_Hit.fire(this, shared_from(part), distance);
					}
				}
			}
		}
	}

	// After a short delay, finds the parts in the blast radius and blows them once.
	void Explosion::onEvent(const RunService*, Stepped event)
	{
		age += event.step;
		if (age > 0.1f)
		{
			if (blastRadius > 0.0f)
			{
				G3D::Array<Primitive*> primitives;
				World* world = Workspace::getMyWorldFast(
				    this); // the original calls getMyWorldFast (calltarget_check), not getWorldIfInWorkspace
				float radius = blastRadius;
				Extents extents = Extents::fromCenterCorner(position, G3D::Vector3(radius, radius, radius));
				world->getContactManager().getPrimitivesTouchingExtents(extents, NULL, primitives);
				signalBlast(primitives);
				doBlast(primitives);
			}
			setParent(NULL);
		}
	}

	// Draws the explosion sphere.
	void Explosion::render3dAdorn(Adorn* adorn)
	{
		adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(position));
		float radius = blastRadius;
		adorn->explosion(
		    G3D::Sphere(G3D::Vector3::zero(), radius), G3D::Color4(G3D::Color3::red()), G3D::Color4::clear());
	}

	static __forceinline Body* prim2008Body(Primitive* p)
	{
		return *reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(p) + 0xa0);
	}

	// Adds a linear impulse to the root body's simulation.
	static __forceinline void body2008AccumulateImpulse(Body* body, const G3D::Vector3& impulse, const G3D::Vector3& worldPos)
	{
		Body* root = *reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10);
		SimBody* sb = *reinterpret_cast<SimBody* const*>(reinterpret_cast<const char*>(root) + 0x2c);
		if (sb)
			sb->accumulateImpulse(impulse, worldPos);
	}

	// Adds a rotational impulse to the root body's simulation.
	static __forceinline void body2008AccumulateRotImpulse(Body* body, const G3D::Vector3& v)
	{
		Body* root = *reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10);
		SimBody* sb = *reinterpret_cast<SimBody* const*>(reinterpret_cast<const char*>(root) + 0x2c);
		if (sb)
			sb->accumulateRotImpulse2008(v);
	}

	// Breaks joints and pushes parts in the blast according to the blast pressure.
	void Explosion::doBlast(const G3D::Array<Primitive*>& primitives)
	{
		if (blastPressure > 0.0f)
		{
			World* world = Workspace::getWorldIfInWorkspace(this);

			for (int i = 0; i < primitives.size(); i++)
			{
				Primitive* primitive = primitives[i];
				if (blastRadius * 2.0f > primitive->getRadius())
				{
					PartInstance* part = PartInstance::fromPrimitive(primitive);
					if (!ForceField::isProtected(part))
						part->destroyJoints();
				}
			}

			world->update();

			for (int i = 0; i < primitives.size(); i++)
			{
				Primitive* primitive = primitives[i];
				if (blastRadius * 2.0f > primitive->getRadius())
				{
					world->ticklePrimitive(primitive, true);

					G3D::Vector3 delta = primitive->getCoordinateFrame().translation - position;
					G3D::Vector3 direction =
					    (delta == G3D::Vector3::zero()) ? G3D::Vector3::unitY() : delta.direction();
					float radius = primitive->getRadius();
					Body* body = prim2008Body(primitive);
					float radiusSquared = radius * radius;
					G3D::Vector3 impulse = direction * blastPressure * radiusSquared * (1.0f / 4560.0f);

					body2008AccumulateImpulse(body, impulse, primitive->getCoordinateFrame().translation);
					body2008AccumulateRotImpulse(prim2008Body(primitive), impulse * 0.5f * radius);
				}
			}
		}
	}
}
