// =============================================================================
// Rocket.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Rocket.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "v8datamodel/Rocket.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "Network/Players.h"

namespace RBX
{
	char sRocket[] = "RocketPropulsion"; // 0095c740

	// Template members the shared headers only declare (same definitions as BodyMovers.cpp).
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.

	Reflection::RefPropDescriptor<Rocket, PartInstance> Rocket::prop_Target(
		"Target",
		"Goals",
		&Rocket::getTarget,
		&Rocket::setTarget,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> Rocket::prop_targetOffset(
		"TargetOffset",
		"Goals",
		&Rocket::targetOffset,
		&Rocket::onGoalChanged,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_targetRadius(
		"TargetRadius",
		"Goals",
		&Rocket::targetRadius,
		&Rocket::onGoalChanged,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_MaxSpeed(
		"MaxSpeed",
		"Thrust",
		&Rocket::maxSpeed,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_MaxThrust(
		"MaxThrust",
		"Thrust",
		&Rocket::maxThrust,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_ThrustP("ThrustP", "Thrust", &Rocket::kThrustP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_ThrustD("ThrustD", "Thrust", &Rocket::kThrustD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_TurnP("TurnP", "Turn", &Rocket::kTurnP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_TurnD("TurnD", "Turn", &Rocket::kTurnD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> Rocket::prop_MaxTorque(
		"MaxTorque",
		"Turn",
		&Rocket::maxTorque,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_CartoonFactor(
		"CartoonFactor",
		"Goals",
		&Rocket::cartoonFactor,
		Reflection::PropertyDescriptor::STANDARD);

	Reflection::BoundFuncDesc<Rocket, void(void), 0> Rocket::func_Fire(
		&Rocket::fire,
		"Fire",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	Reflection::BoundFuncDesc<Rocket, void(void), 0> Rocket::func_Abort(
		&Rocket::abort,
		"Abort",
		Reflection::FunctionDescriptor::NeedTrustedCaller);

	Reflection::SignalDesc<Rocket, void(void)> Rocket::event_ReachedTarget("ReachedTarget");

	Rocket::Rocket()
		: Base(sRocket),
		active(false),
		target(),
		targetOffset(),
		targetRadius(4.0f),
		firedEvent(false),
		maxThrust(4000.0f),
		kThrustP(5.0f),
		kThrustD(0.001f),
		maxSpeed(30.0f),
		kTurnP(3000.0f),
		kTurnD(500.0f),
		maxTorque(400000.0f, 400000.0f, 0.0f),
		cartoonFactor(0.7f)
	{
	}

	void Rocket::fire()
	{
		if (!Workspace::findWorkspace(this))
			throw std::runtime_error("Rocket:Fire may only be called when the Rocket is in the Workspace");
		if (Network::Players::clientIsPresent(this, true))
			throw std::runtime_error("Rocket:Fire may not be called from a client");
		active = true;
	}

	void Rocket::setTarget(PartInstance* value)
	{
		if (target.get() != value)
		{
			target = shared_from<PartInstance>(value);
			firedEvent = false;
			raisePropertyChanged(Rocket::prop_Target);
		}
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Name::callDoDeclare<RBX::sRocket>();
