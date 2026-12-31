// native-flags: /I{headers}/variants/misc /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/boost-function-pod-vtable
// NOT BYTE-EXACT: 717 B (same size as 00629d60); first divergence at insn 117 (00629ee0): the exe sums the direction() squared terms as z*z, y*y, x*x on the x87 stack, ours emits y*y first (hand-written z/y/x sums and if/else forms were worse).
// 2008-06 RBX::Explosion::doBlast(const G3D::Array<Primitive*>&) 00629d60 (inactive evidence; private member declared in v8datamodel/Explosion.h).
// Shape from the exe: if blastPressure > 0: world = Workspace::getWorldIfInWorkspace (005a0560); pass 1 destroys the joints of every
// primitive with radius < 2 * blastRadius unless ForceField::isProtected (0062d3d0); World::update (005e9520); pass 2 ticklePrimitive(p, true)
// (005e9410), impulse = direction * blastPressure * r * r * (1/4560) applied through Body::accumulateImpulse (00629bb0), then a rotImpulse
// += impulse * 0.5 * r through the scratch Body::accumulateRotImpulse (inline SimBody update + add).
// INFERRED: the 1/4560 and 0.5 constants (exe 00845c68 = 0x3965f36d, 00819bac = 0.5f); direction() falls back to unitY for a zero offset.
#include "v8datamodel/Explosion.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"
#include "v8kernel/Body2008.h"

// INFERRED: the donor PartInstance.h / ForceField.h / Workspace.h pull in the donor Primitive / World / Body, which collide with the
// native 2008 v8world headers this unit needs for the Body layout; these are the minimal member declarations the exe calls.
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
}

namespace RBX
{
	void Explosion::doBlast(const G3D::Array<Primitive*>& primitives)
	{
		if (blastPressure > 0.0f)
		{
			World* world = Workspace::getWorldIfInWorkspace(this);
			if (!world) return;   // BROWSER: a Hit script removed the explosion (or its map) during signalBlast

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
