// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the 1/4560 and 0.5 constants (exe 00845c68 = 0x3965f36d, 00819bac = 0.5f); direction() falls back to unitY for a zero offset.
#include "v8datamodel/Explosion.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"
#include "v8kernel/Body2008.h"

namespace RBX
{
	class PartInstance : public Instance
	{
	public:
		static PartInstance* fromPrimitive(Primitive* primitive);   // 00599f80
		void destroyJoints();                                       // 00598c70
	};
	class ForceField
	{
	public:
		static bool isProtected(Instance* instance);                // 0062d3d0
	};
	class Workspace
	{
	public:
		static World* getWorldIfInWorkspace(const Instance* instance);   // 005a0560
	};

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
					G3D::Vector3 direction = (delta == G3D::Vector3::zero()) ? G3D::Vector3::unitY() : delta.direction();
					float radius = primitive->getRadius();
					Body* body = primitive->getBody();
					float radiusSquared = radius * radius;
					G3D::Vector3 impulse = direction * blastPressure * radiusSquared * (1.0f / 4560.0f);

					body->accumulateImpulse(impulse, primitive->getCoordinateFrame().translation);
					primitive->getBody()->accumulateRotImpulse(impulse * 0.5f * radius);
				}
			}
		}
	}
}
