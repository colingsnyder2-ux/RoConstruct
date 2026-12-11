// =============================================================================
// NMX_ExplosionDoBlast.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/NMX_ExplosionDoBlast.cpp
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

// INFERRED: the 1/4560 and 0.5 constants (exe 00845c68 = 0x3965f36d, 00819bac = 0.5f); direction() falls back to unitY for a zero offset.
#include "v8datamodel/Explosion.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"
#include "v8kernel/Body2008.h"

// INFERRED: the donor PartInstance.h / ForceField.h / Workspace.h pull in the donor Primitive / World / Body, which collide with the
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
