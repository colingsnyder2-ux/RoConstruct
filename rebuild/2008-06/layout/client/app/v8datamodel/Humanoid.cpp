// =============================================================================
// Humanoid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Humanoid.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "humanoid/Humanoid2008.h"
#include "v8tree/Service.h"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"
#include "AppDraw/DrawAdorn.h"
#include "Network/Players.h"   // findLocalCharacter 0049aca0 (getLocalHumanoidFromContext 005d9bb0)
#include <G3D/g3dmath.h>
#include "v8datamodel/PartInstance.h"   // getIntendedMovementVector(bool) 005d9a50: getCoordinateFrame 00598cb0
#include "v8datamodel/Workspace.h"      // native (read only): getWorldIfInWorkspace 005a3390, findWorkspace 005a3380
#include "v8datamodel/Camera.h"         // native (read only): getCameraSubject 005cc420, setCameraSubject 005cde10
#include "v8kernel/Kernel.h"
#include "v8datamodel/Teams.h"          // native (read only): getTeamColorForHumanoid 005d6180
#include "util/Color.h"                 // Color::lightGreen 005d7560
#include "RbxGraphics/Adorn.h"
#include "util/Rect.h"

namespace RBX
{

	// Template members the shared headers only declare (same definitions as Seat.cpp / NetworkPlayer.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	namespace Reflection
	{
		// Declared (not defined) in reflection/reflection.h (same definition as NetworkPlayers.cpp).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 2>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			Security security)
			: FuncDesc<Class>(name, security),
			function(function),
			default1(),
			default2()
		{
			declareSignature(arg1Name, arg2Name);
		}
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint(
		"WalkToPoint",
		"Control",
		&Humanoid::getWalkToPoint,
		&Humanoid::setWalkToPoint,
		Reflection::PropertyDescriptor::STREAMING); // 0097a4cc
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection(
		"WalkDirection",
		"Control",
		&Humanoid::getWalkDirection,
		&Humanoid::setWalkDirection,
		Reflection::PropertyDescriptor::STREAMING); // 0097a4e8
	Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity(
		"WalkRotationalVelocity",
		"Control",
		&Humanoid::getWalkRotationalVelocity,
		&Humanoid::setWalkRotationalVelocity,
		Reflection::PropertyDescriptor::STREAMING); // 0097a2d8
	Reflection::PropDescriptor<Humanoid, bool> propJump("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump, Reflection::PropertyDescriptor::STREAMING);                       // 0097a26c
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint(
		"TargetPoint",
		"Control",
		&Humanoid::getTargetPoint,
		&Humanoid::setTargetPoint,
		Reflection::PropertyDescriptor::STREAMING); // 0097a4b0
	Reflection::PropDescriptor<Humanoid, bool> propSit("Sit", "Control", &Humanoid::getSit, &Humanoid::setSit, Reflection::PropertyDescriptor::STREAMING);                           // 0097a3ec
	Reflection::PropDescriptor<Humanoid, bool> propStrafe("Strafe", "Control", &Humanoid::getStrafe, &Humanoid::setStrafe, Reflection::PropertyDescriptor::STREAMING);               // 0097a5c0
	Reflection::PropDescriptor<Humanoid, float> propHealth("Health", "Game", &Humanoid::getHealth, &Humanoid::setHealth, Reflection::PropertyDescriptor::STANDARD);                    // 0097a460
	Reflection::PropDescriptor<Humanoid, float> propMaxHealth("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD);       // 0097a3d0

	static Reflection::BoundFuncDesc<Humanoid, void(float), 1> func_TakeDamage(
		&Humanoid::takeDamage,
		"TakeDamage",
		"amount",
		Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a288
	Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo(
		&Humanoid::moveTo2,
		"MoveTo",
		"location",
		"part",
		Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a408

	Reflection::SignalDesc<Humanoid, void(void)> Humanoid::event_Died("Died");
	Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Running("Running", "speed");
	Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Climbing("Climbing", "speed");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Jumping("Jumping", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_FreeFalling("FreeFalling", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_GettingUp("GettingUp", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Strafing("Strafing", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_FallingDown("FallingDown", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Seated("Seated", "active");
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::SignalDescImpl<1,void(float)>;
template class RBX::Reflection::TSignalDesc<void(float)>;
template class std::auto_ptr<RBX::HUMAN::HumanoidState>;
template void RBX::Name::callDoDeclare<RBX::sHumanoid>();

// ---- merged from Humanoid_renderMultiplayer.cpp ----
namespace RBX
{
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
