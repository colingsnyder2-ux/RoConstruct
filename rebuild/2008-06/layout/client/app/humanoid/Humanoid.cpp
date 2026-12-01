// 2008-06 native RBX::Humanoid recovery: renderMultiplayer 005db680 (734 bytes, byte-exact).
#include "humanoid/Humanoid2008.h"
#include "v8tree/Service.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Teams.h"
#include "util/Color.h"
#include "util/Rect.h"
#include "RbxGraphics/Adorn.h"

namespace RBX
{
	// 005db680 (734 bytes): name tag and health bar of another player's character. Read from the target:
	// getHead 005d8a10, PartInstance::getCoordinateFrame 00598cb0 + 1.5f (0081e37c) up, Adorn::getViewport (slot 4),
	// GCamera::project 00510d00, GCamera::getCoordinateFrame 005107b0; drawn only under 100.0f (008163a4) and head
	// transparency (+0x1e8) under 0.99f (0083d7e0). Font size 12 / 10 / 8 below 20.0f (008222f0) / 50.0f (00819ba4).
	// ServiceProvider::find<Teams> 0049ab50 + Teams::getTeamColorForHumanoid 005d6180, else Color3::white 00514a60;
	// outline Color3::black 005149f0. The parent's name (+0x104 -> +0x110) through Adorn::drawFont2D (slot 13),
	// Vector3::xy (ICF 005185d0). The bar is fontSize * 4 wide and fontSize / 2 high (both int, fild'd), split at
	// health (+0x1a8) / maxHealth (+0x1ac): Rect2D::xyxy 004f35d0 and Adorn::rect2d (slot 11) with RBX::Color::lightGreen
	// 005d7560 then Color3::red 005148b0 (ICF with Vector3::unitX). Each bar is a Rect of two Vector2 corners, and the
	// Color3 -> Color4 temporary is built before the xyxy call, so the call is `rect2d(rect.toRect2D(), Color::x())`
	// with the Color3 implicitly converted (right-to-left argument evaluation).
	void Humanoid::renderMultiplayer(Adorn* adorn, const G3D::GCamera& camera)
	{
		PartInstance* head = getHead();
		if (head)
		{
			G3D::Vector3 headPosition = head->getCoordinateFrame().translation;
			headPosition.y += 1.5f;
			G3D::Vector3 screen = camera.project(headPosition, adorn->getViewport());
			float distance = (camera.getCoordinateFrame().translation - headPosition).magnitude();

			if (distance < 100.0f && head->getTransparencyXml() < 0.99f)
			{
				int fontSize = 8;
				if (distance < 20.0f)
					fontSize = 12;
				else if (distance < 50.0f)
					fontSize = 10;

				Teams* teams = ServiceProvider::find<Teams>(this);
				G3D::Color3 color = teams ? teams->getTeamColorForHumanoid(this) : G3D::Color3::white();

				adorn->drawFont2D(getParent()->getName(), screen.xy(), fontSize, G3D::Color4(color, 1.0f),
								  G3D::Color4(G3D::Color3::black(), 1.0f), Adorn::XALIGN_CENTER, Adorn::YALIGN_BOTTOM,
								  Adorn::PROPORTIONAL_SPACING);

				float width = (float)(fontSize * 4);
				G3D::Vector2 low(screen.x - 0.5f * width, screen.y);
				G3D::Vector2 high = low + G3D::Vector2(width, (float)(fontSize / 2));
				float healthX = low.x + relativeHealth() * width;

				Rect greenBarRect(low, G3D::Vector2(healthX, high.y));
				Rect redBarRect(G3D::Vector2(healthX, low.y), high);

				adorn->rect2d(greenBarRect.toRect2D(), Color::lightGreen());
				adorn->rect2d(redBarRect.toRect2D(), G3D::Color3::red());
			}
		}
	}
}

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include "humanoid/HumanoidState.h"

namespace RBX {
namespace HUMAN {

// 00644670 (thiscall, ret 4): the 17 transition event ids. Case bodies are laid out in source order, not id order.
bool HumanoidState::canTransition(int event)
{
    switch (event)
    {
    case 0:  return humanoid->imDead;
    case 1:  return humanoid->getJump();
    case 4:  return humanoid->getSit();
    case 5:  return !humanoid->getSit();
    case 6:  return tipped();
    case 7:  return upright();
    case 8:  return floorFound;
    case 9:  return !floorFound;
    case 2:  return humanoid->getStrafe();
    case 3:  return !humanoid->getStrafe();
    case 11: return floorPart.get() != NULL;
    case 10: return floorPart.get() == NULL;
    case 12: return onFloorStep();
    case 13: return !onFloorStep();
    case 15: return value0c <= 0.0f;
    case 14: return flag11;
    case 16: return sub_00643eb0();
    default: return false;
    }
}

}
}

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
