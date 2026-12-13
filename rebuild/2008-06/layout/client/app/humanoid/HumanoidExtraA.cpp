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

namespace RBX {
float Humanoid::getIntendedRotationAboutYAxis()
{
	HUMAN::HumanoidState* state = currentState.get();

	if (state) {
		return state->getIntendedRotationAboutYAxis();
	}

	return 0.0f;
}
}

namespace RBX {
RBX::Primitive* Humanoid::getTorsoPrimitive() const
{
	PartInstance* part = getTorso();
	return part ? part->getPrimitive() : 0;
}
}

namespace RBX {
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

#include <string>


// INFERRED: owner class is unknown; only the Instance* at offset 0x104 matters.
struct Fn5d7a90Owner {
    char pad[0x104];
    RBX::Instance* instance;
};

extern "C" RBX::Instance* __fastcall fn_005d7a90(Fn5d7a90Owner* self, int unusedEdx)
{
    // INFERRED: the original loads the pointer into a register for the null test and
    // reloads it from the member after the string temporary is built. A local copy used
    // only for the test reproduces that load pattern.
    RBX::Instance* p = self->instance;
    return p
        ? self->instance->findFirstChildByName(std::string("Right Arm"))
        : 0;
}
