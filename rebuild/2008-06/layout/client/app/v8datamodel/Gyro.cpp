// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/Rocket.h"
#include "v8datamodel/PartInstance.h"
#include "util/Math.h"
#include <math.h>
#include "util/Object.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Workspace.h"
#include "Network/Players.h"

namespace RBX
{
	void BodyMover::onEvent(const RunService* source, Stepped event)
	{
		if (world && part.lock() && preventBodySleep())
			world->ticklePrimitive(part.lock()->getPrimitive(), true);
	}

	void Rocket::onEvent(const RunService* source, Stepped event)
	{
		BodyMover::onEvent(source, event);

		if (world && part.lock() && active && !firedEvent)
		{
			G3D::Vector3 pos = part.lock()->getCoordinateFrame().translation;
			G3D::Vector3 targetWorld = target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
			pos = pos - targetWorld;
			if (pos.squaredMagnitude() <= targetRadius * targetRadius)
			{
				Rocket::event_ReachedTarget.fire(this);
				firedEvent = true;
			}
		}
	}

	void BodyVelocity::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (velocity - body->getVelocity().linear) * kP;

		lastForce = pAccel * body->getRoot()->getBranchMass();
		lastForce = lastForce.clamp(-maxForce, maxForce);

		body->getRoot()->accumulateForceAtBranchCofm(lastForce);
	}

	void BodyAngularVelocity::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (angularVelocity - body->getVelocity().rotational) * kP;

		lastTorque = pAccel * body->getRoot()->getBranchMass();
		lastTorque = lastTorque.clamp(-maxTorque, maxTorque);

		body->getRoot()->accumulateTorque(lastTorque);
	}

	void BodyGyro::computeOrientation(Body* body)
	{
		if (G3D::fuzzyEq(maxTorque.y, 0.0f))
			return;

		Body* root = body->getRoot();

		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();

		G3D::Vector3 localZNegAxis = body->getCoordinateFrame().vectorToObjectSpace(cframe.lookVector());

		float desiredTorqueY = -(root->getBranchIBodyV3().y * localZNegAxis.x * kP);

		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

		if (fabs(desiredTorqueY - torqueBody.y) < root->getBranchIBodyV3().y * maxTorque.y)
			torqueBody.y = desiredTorqueY;
		else
			torqueBody.y = torqueBody.y + desiredTorqueY;

		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		torqueBody.y = torqueBody.y - kD * root->getBranchIBodyV3().y * angVelBody.y;

		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;

		root->accumulateTorque(addedTorque);
	}

}

void RBX::Rocket::abort()
{
	active = (char)0;
}

extern "C" char g_008470e4[];
extern "C" char g_008470f0[];
extern "C" char g_0084710c[];
extern "C" char g_0084711c[];
extern "C" char g_0084712c[];
extern "C" char g_0084713c[];
extern "C" char g_0084714c[];
extern "C" char g_0084715c[];
extern "C" char g_0084716c[];
extern "C" char g_00847174[];
extern "C" char g_0084717c[];
extern "C" char g_0084718c[];

// INFERRED: no class header was available, so a file-local layout type stands in for the derived BodyMover object.
struct Local_0062f800 {
	volatile unsigned int data[82];
};

extern "C" void __fastcall fn_0062e320(Local_0062f800* self, int unusedEdx, const char* name);

extern "C" Local_0062f800* __fastcall fn_0062f800(Local_0062f800* self, int unusedEdx, const char* name)
{
	// Forward the incoming edx so the compiler emits no extra register setup before the call.
	fn_0062e320(self, unusedEdx, name);
	self->data[0x000 / 4] = (unsigned)g_0084718c;
	self->data[0x010 / 4] = (unsigned)g_0084717c;
	self->data[0x014 / 4] = (unsigned)g_00847174;
	self->data[0x020 / 4] = (unsigned)g_0084716c;
	self->data[0x024 / 4] = (unsigned)g_0084715c;
	self->data[0x044 / 4] = (unsigned)g_0084714c;
	self->data[0x064 / 4] = (unsigned)g_0084713c;
	self->data[0x084 / 4] = (unsigned)g_0084712c;
	self->data[0x0a4 / 4] = (unsigned)g_0084711c;
	self->data[0x0c4 / 4] = (unsigned)g_0084710c;
	self->data[0x130 / 4] = (unsigned)g_008470f0;
	self->data[0x138 / 4] = (unsigned)g_008470e4;
	return self;
}

// INFERRED: G3D Vector3::isZero() -> fuzzyEq(squaredMagnitude(), 0.0f)
namespace G3D
{
	double eps(double a, double b);
}

extern "C" bool __fastcall fn_006662f0(const float* self, int unusedEdx)
{
	float sq = self[0] * self[0] + self[1] * self[1] + self[2] * self[2];
	double d = sq;
	return (d == 0.0) || (fabs(d - 0.0) <= G3D::eps(d, 0.0));
}

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

// removed: prop_SkyRt is initialized by its gated unit.

// INFERRED: the vendor version is `RBXASSERT(world==NULL); RBXASSERT(part==NULL);`. Under /DNDEBUG both asserts
// INFERRED: the 2008 Body is selected the same way as in the sibling BodyMovers.cpp. That file also adds

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Rocket, RBX::BodyMover,
    RBX::sRocket>::Creator::create() const;
template boost::shared_ptr<RBX::BodyGyro> RBX::Creatable<RBX::Instance>::create<RBX::BodyGyro>();
template boost::shared_ptr<RBX::BodyThrust> RBX::Creatable<RBX::Instance>::create<RBX::BodyThrust>();

#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX
{
	inline void SimBody::accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		force += _force;
		torque += (worldPos - pv.position.translation).cross(_force);
	}

	void BodyThrust::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 worldForce = body->getCoordinateFrame().vectorToWorldSpace(force);
		G3D::Vector3 worldPos = body->getCoordinateFrame().pointToWorldSpace(location);
		body->accumulateForce(worldForce, worldPos);
	}
}

// INFERRED: SimBody::update is private; declared as an extern "C" fastcall helper (0x00658d20).
extern "C" void __fastcall fn_00658d20(void* self);

namespace RBX
{
// INFERRED: the 2008 layout differs from the header, so members are accessed at the raw offsets seen in the disassembly.
// The adjusted 'this' of this override sits 0x130 bytes into the object, so 'force' is at +0x18 and the
// weak_ptr is at +0x10 relative to it. Both are therefore derived from &force.
void BodyForce::computeForce(const float dt, bool throttling)
{
	boost::weak_ptr<Instance>* wp = (boost::weak_ptr<Instance>*)((char*)&force - 8);

	// INFERRED: Instance(+0x2c8) -> primitive, (+0x10) -> world/owner node
	char* node = *(char**)(*(char**)((char*)wp->lock().get() + 0x2c8) + 0x10);

	char* simBody = *(char**)(*(char**)(node + 0x10) + 0x2c);
	if (simBody)
	{
		if (*(char*)(simBody + 8))
			fn_00658d20(simBody);

		float* acc = (float*)(simBody + 0x84);
		acc[0] = force.x + acc[0];
		acc[1] = force.y + acc[1];
		acc[2] = force.z + acc[2];
	}
}

}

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

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyGyro, RBX::BodyMover, RBX::sBodyGyro>::Creator::create() const;

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyPosition, RBX::BodyMover, RBX::sBodyPosition>::Creator::create() const;
