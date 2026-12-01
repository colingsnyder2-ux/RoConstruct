// =============================================================================
// PhysicsSenderPartItemUpdate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/PhysicsSenderPartItemUpdate.cpp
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

#define NATIVE_PRIMITIVE_NATIVE_BODY // part-embedded Primitive.h without the donor Clump.h / Edge.h
#define NATIVE_CLUMP_DECL            // the 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h (getMaxRadius)
#include "Network/PhysicsSenders2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8world/AssemblyLayout.h"
#include "util/Math.h"
#include <G3D/g3dmath.h>
#include <float.h>

namespace
{
	float physicsMinError = 3.0f;          // 0093cc38 INFERRED name: low bound of the error clamp in 004c9e30
	float physicsMaxError = 1000.0f;       // 0093cc3c INFERRED name: high bound of the error clamp in 004c9e30
	float physicsMaxAccumulated = 50.0f;   // 0093cc44 INFERRED name: high bound of the accumulated clamp in 004c9e30
}

namespace RBX
{
	namespace Network
	{
		bool PhysicsSender::PartItem::update(const G3D::CoordinateFrame& reference, ModelInstance* character, int newSequence)
		{
			if (lastSendStep >= newSequence)
				return false;

			Assembly* assembly = part->getPrimitive()->getAssembly();
			if (assembly)
				accumulated = G3D::clamp(assembly->getMaxRadius() * 2.0f, accumulated, physicsMaxAccumulated);
			float radius = assembly ? assembly->getMaxRadius() : 0.0f;

			error = Math::taxiCabMagnitude(part->getCoordinateFrame().translation - reference.translation) - radius;
			error = G3D::clamp(error, physicsMinError, physicsMaxError);

			if (lastSendStep == -1)
			{
				priority = accumulated * accumulated / error;
				lastFrame = part->getCoordinateFrame();
			}
			else if (part->isDescendentOf(character))
			{
				priority = DBL_MAX;
			}
			else
			{
				float delta = Math::taxiCabMagnitude(part->getCoordinateFrame().translation - lastFrame.translation);
				float rotation = (part->getCoordinateFrame().rotation != lastFrame.rotation) ? 1.0f : 0.0f;
				priority = (rotation + delta) / error * accumulated * accumulated;
			}
			lastSendStep = newSequence;
			return true;
		}
	}
}
