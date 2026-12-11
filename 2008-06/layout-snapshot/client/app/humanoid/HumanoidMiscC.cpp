// =============================================================================
// Humanoid__AutoRecover_005d7d20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/Humanoid__AutoRecover_005d7d20.cpp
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

#include "humanoid/Humanoid2008.h"

#include "v8datamodel/PartInstance.h"

// INFERRED: The supplied verified analog is empty. This destructor body follows
// the native class layout, but its byte-exact code generation is unverified.
__forceinline RBX::Humanoid::~Humanoid()
{
}

extern "C" void __fastcall fn_005d7d20(RBX::Humanoid* self, int unusedEdx)
{
	self->RBX::Humanoid::~Humanoid();
}

namespace RBX
{
float Humanoid::getIntendedRotationAboutYAxis()
{
	HUMAN::HumanoidState* state = currentState.get();

	if (state) {
		return state->getIntendedRotationAboutYAxis();
	}

	return 0.0f;
}
}

namespace RBX
{
RBX::Primitive* Humanoid::getTorsoPrimitive() const
{
	PartInstance* part = getTorso();
	return part ? part->getPrimitive() : 0;
}
}

namespace RBX
{
G3D::Vector3 Humanoid::getIntendedMovementVector(bool setWalkMode)
{
	G3D::Vector3 result = G3D::Vector3::zero();

	if (walkMode == DIRECTION_MOVE) {
		result = walkDirection;
	}
	else if (walkMode == CLICK_TO_MOVE) {
		PartInstance* torso = getTorso();
		G3D::Vector3 worldPosition;

		if (torso != NULL && hasWalkToPoint(worldPosition)) {
			const G3D::Vector3& translation = torso->getCoordinateFrame().translation;

			G3D::Vector3 delta = worldPosition - translation;

			worldPosition.x = delta.x;
			worldPosition.y = delta.y + 3.0f;
			worldPosition.z = delta.z;

			float distance = (worldPosition.z * worldPosition.z + worldPosition.x * worldPosition.x) +
							 worldPosition.y * worldPosition.y;

			worldPosition.y = 0;

			if (sqrtf(distance) < 2.0f) {
				if (setWalkMode) {
					walkMode = DIRECTION_MOVE;
				}

				result = G3D::Vector3::zero();
			}
			else {
				result = worldPosition.unit();
			}
		}
	}

	return result;
}
}
