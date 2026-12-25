// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/Rocket.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8kernel/Kernel2008.h"
#include "util/Object.inl"
#include "Network/Players.h"

namespace RBX
{
	char sBodyPosition[] = "BodyPosition";               // 0095c6e8
	char sBodyVelocity[] = "BodyVelocity";               // 0095c6f8
	char sBodyGyro[] = "BodyGyro";                       // 0095c708
	char sBodyAngularVelocity[] = "BodyAngularVelocity"; // 0095c714
	char sBodyForce[] = "BodyForce";                     // 0095c728
	char sBodyThrust[] = "BodyThrust";                   // 0095c734

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.

	void registerBodyMovers()
	{
		BodyGyro::className();
		BodyPosition::className();
		BodyVelocity::className();
		BodyAngularVelocity::className();
		BodyForce::className();
		BodyThrust::className();
		Rocket::className();
	}

	BodyMover::BodyMover(const char* name) : Instance(name), world(NULL), part() {}

	BodyMover::~BodyMover() {}

	bool BodyMover::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != NULL;
	}

	void BodyMover::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			Notifier<RunService, Stepped>::disconnect(oldProvider->create<RunService>(), this);
		if (newProvider)
			Notifier<RunService, Stepped>::connect(newProvider->create<RunService>(), this);
	}

	void BodyMover::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		if (event.child == this)
			part = shared_from<PartInstance>(dynamic_cast<PartInstance*>(event.newParent));

		World* worldIfInWorkspace = part.lock() ? Workspace::getWorldIfInWorkspace(this) : NULL;
		if (world != worldIfInWorkspace)
		{
			if (world)
				world->getKernel().removeConnector2ndPass(this);
			world = worldIfInWorkspace;
			if (worldIfInWorkspace)
				worldIfInWorkspace->getKernel().insertConnector2ndPass(this);
		}
	}

	Body* BodyMover::getBody(int i)
	{
		if (i == 0 && part.lock())
			return part.lock()->getPrimitive()->getBody();
		return NULL;
	}

	Reflection::BoundProp<float, 1> BodyGyro::prop_kP(
	    "P", "Goals", &BodyGyro::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> BodyGyro::prop_kD(
	    "D", "Goals", &BodyGyro::kD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyGyro::prop_maxTorque(
	    "maxTorque", "Goals", &BodyGyro::maxTorque, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::CoordinateFrame, 1> BodyGyro::prop_cframe(
	    "cframe", "Goals", &BodyGyro::cframe, Reflection::PropertyDescriptor::STANDARD);

	BodyGyro::BodyGyro() : Base(sBodyGyro), kP(3000.0f), kD(500.0f), maxTorque(400000.0f, 0.0f, 400000.0f), cframe() {}

	void BodyGyro::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();
		computeBalance(body);
		computeOrientation(body);
	}

	Reflection::BoundProp<float, 1> BodyPosition::prop_kP(
	    "P", "Goals", &BodyPosition::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> BodyPosition::prop_kD(
	    "D", "Goals", &BodyPosition::kD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyPosition::prop_maxForce(
	    "maxForce", "Goals", &BodyPosition::maxForce, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyPosition::prop_position(
	    "position", "Goals", &BodyPosition::position, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForceOld(
	    &BodyPosition::getLastForce, "lastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForce(
	    &BodyPosition::getLastForce, "GetLastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);

	BodyPosition::BodyPosition()
	    : Base(sBodyPosition),
	      kP(10000.0f),
	      kD(1250.0f),
	      maxForce(4000.0f, 4000.0f, 4000.0f),
	      position(0.0f, 50.0f, 0.0f),
	      lastForce()
	{
	}

	G3D::Vector3 BodyPosition::getLastForce()
	{
		return lastForce;
	}

	Reflection::BoundProp<float, 1> BodyVelocity::prop_kP(
	    "P", "Goals", &BodyVelocity::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyVelocity::prop_maxForce(
	    "maxForce", "Goals", &BodyVelocity::maxForce, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyVelocity::prop_velocity(
	    "velocity", "Goals", &BodyVelocity::velocity, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceVOld(
	    &BodyVelocity::getLastForce, "lastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceV(
	    &BodyVelocity::getLastForce, "GetLastForce", Reflection::FunctionDescriptor::NeedTrustedCaller);

	BodyVelocity::BodyVelocity()
	    : Base(sBodyVelocity),
	      kP(1250.0f),
	      maxForce(4000.0f, 4000.0f, 4000.0f),
	      velocity(0.0f, 2.0f, 0.0f),
	      lastForce()
	{
	}

	bool BodyVelocity::preventBodySleep() const
	{
		return velocity != G3D::Vector3::zero();
	}

	G3D::Vector3 BodyVelocity::getLastForce()
	{
		return lastForce;
	}

	Reflection::BoundProp<float, 1> BodyAngularVelocity::prop_kP(
	    "P", "Goals", &BodyAngularVelocity::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyAngularVelocity::prop_maxTorque(
	    "maxTorque", "Goals", &BodyAngularVelocity::maxTorque, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyAngularVelocity::prop_angularVelocity(
	    "angularvelocity", "Goals", &BodyAngularVelocity::angularVelocity, Reflection::PropertyDescriptor::STANDARD);

	BodyAngularVelocity::BodyAngularVelocity()
	    : Base(sBodyAngularVelocity),
	      kP(1250.0f),
	      maxTorque(4000.0f, 4000.0f, 4000.0f),
	      angularVelocity(0.0f, 2.0f, 0.0f),
	      lastTorque()
	{
	}

	bool BodyAngularVelocity::preventBodySleep() const
	{
		return angularVelocity != G3D::Vector3::zero();
	}

	Reflection::BoundProp<G3D::Vector3, 1> BodyForce::prop_Force(
	    "force", "Goals", &BodyForce::force, Reflection::PropertyDescriptor::STANDARD);

	BodyForce::BodyForce() : Base(sBodyForce), force(G3D::Vector3::unitY()) {}

	bool BodyForce::preventBodySleep() const
	{
		return force != G3D::Vector3::zero();
	}

	Reflection::BoundProp<G3D::Vector3, 1> BodyThrust::prop_force(
	    "force", "Goals", &BodyThrust::force, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyThrust::prop_location(
	    "location", "Goals", &BodyThrust::location, Reflection::PropertyDescriptor::STANDARD);

	BodyThrust::BodyThrust() : Base(sBodyThrust), force(G3D::Vector3::unitY()), location(G3D::Vector3::zero()) {}

	bool BodyThrust::preventBodySleep() const
	{
		return force != G3D::Vector3::zero();
	}
}

template class boost::weak_ptr<RBX::PartInstance>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::RunService, RBX::Stepped>*,
    std::allocator<RBX::Listener<RBX::RunService, RBX::Stepped>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::RunService, RBX::Stepped>*,
    std::allocator<RBX::Listener<RBX::RunService, RBX::Stepped>*> >;

template void RBX::Name::callDoDeclare<RBX::sBodyGyro>();
template void RBX::Name::callDoDeclare<RBX::sBodyForce>();
template void RBX::Name::callDoDeclare<RBX::sBodyThrust>();
template void RBX::Name::callDoDeclare<RBX::sBodyPosition>();
template void RBX::Name::callDoDeclare<RBX::sBodyVelocity>();
template void RBX::Name::callDoDeclare<RBX::sBodyAngularVelocity>();

#define NATIVE_PRIMITIVE_NATIVE_BODY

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
			G3D::Vector3 targetWorld =
			    target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
			pos = pos - targetWorld;
			if (pos.squaredMagnitude() <= targetRadius * targetRadius)
			{
				Rocket::event_ReachedTarget.fire(this);
				firedEvent = true;
			}
		}
	}

	void BodyPosition::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 pAccel = (position - body->getCoordinateFrame().translation) * kP;
		pAccel = pAccel + (body->getVelocity().linear * -kD);
		Body* root = body->getRoot();
		lastForce = pAccel * root->getBranchMass();
		lastForce = lastForce.clamp(-maxForce, maxForce);

		body->getRoot()->accumulateForceAtBranchCofm(lastForce);
	}

	void Rocket::computeForce(const float dt, bool throttling)
	{
		if (!active)
			return;

		Body* body = part.lock()->getPrimitive()->getBody();

		G3D::Vector3 targetPos = target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
		G3D::Vector3 targetDelta = targetPos - body->getCoordinateFrame().translation;
		G3D::Vector3 pAccel, targetDir;
		targetDir = targetDelta.direction();
		pAccel = targetDelta * kThrustP;
		Body* root = body->getRoot();

		G3D::Vector3 force = root->getBranchMass() * pAccel;

		if (root->getVelocity().linear.squaredMagnitude() > maxSpeed * maxSpeed)
		{
			G3D::Vector3 dir = root->getVelocity().linear.direction();
			float dotProduct;
			dotProduct = dir.dot(force);
			if (dotProduct > 0.0f)
			{
				force -= dotProduct * dir;
				force -= root->getBranchMass() * (root->getVelocity().linear - maxSpeed * dir) / dt;
			}
		}

		G3D::Vector3 adjustedVelocity = (root->getBranchMass() * kThrustD) * root->getVelocity().linear;
		force -= adjustedVelocity;

		force -= body->getBranchForce();

		Math::fixDenorm(force);

		force = force.clamp(
		    G3D::Vector3(-maxThrust, -maxThrust, -maxThrust), G3D::Vector3(maxThrust, maxThrust, maxThrust));

		root->accumulateForceAtBranchCofm(force);

		G3D::Vector3 unitForce = force.squaredMagnitude() > 0.000001f ? force.fastDirection() : G3D::Vector3::zero();
		G3D::Vector3 forceCartoon = (1.0f - cartoonFactor) * unitForce;
		G3D::Vector3 newDirection = forceCartoon + (targetDir * cartoonFactor);
		turn(body, newDirection.direction());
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
struct Local_0062f800
{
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

// removed: prop_SkyRt is initialized by its gated unit.

// INFERRED: the vendor version is `RBXASSERT(world==NULL); RBXASSERT(part==NULL);`. Under /DNDEBUG both asserts
// INFERRED: the 2008 Body is selected the same way as in the sibling BodyMovers.cpp. That file also adds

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

	char sRocket[] = "RocketPropulsion"; // 0095c740

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.

	Reflection::RefPropDescriptor<Rocket, PartInstance> Rocket::prop_Target(
	    "Target", "Goals", &Rocket::getTarget, &Rocket::setTarget, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> Rocket::prop_targetOffset("TargetOffset", "Goals", &Rocket::targetOffset,
	    &Rocket::onGoalChanged, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_targetRadius("TargetRadius", "Goals", &Rocket::targetRadius,
	    &Rocket::onGoalChanged, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_MaxSpeed(
	    "MaxSpeed", "Thrust", &Rocket::maxSpeed, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_MaxThrust(
	    "MaxThrust", "Thrust", &Rocket::maxThrust, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_ThrustP(
	    "ThrustP", "Thrust", &Rocket::kThrustP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_ThrustD(
	    "ThrustD", "Thrust", &Rocket::kThrustD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_TurnP(
	    "TurnP", "Turn", &Rocket::kTurnP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_TurnD(
	    "TurnD", "Turn", &Rocket::kTurnD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> Rocket::prop_MaxTorque(
	    "MaxTorque", "Turn", &Rocket::maxTorque, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> Rocket::prop_CartoonFactor(
	    "CartoonFactor", "Goals", &Rocket::cartoonFactor, Reflection::PropertyDescriptor::STANDARD);

	Reflection::BoundFuncDesc<Rocket, void(void), 0> Rocket::func_Fire(
	    &Rocket::fire, "Fire", Reflection::FunctionDescriptor::NeedTrustedCaller);
	Reflection::BoundFuncDesc<Rocket, void(void), 0> Rocket::func_Abort(
	    &Rocket::abort, "Abort", Reflection::FunctionDescriptor::NeedTrustedCaller);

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

template void RBX::Name::callDoDeclare<RBX::sRocket>();

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyGyro, RBX::BodyMover,
    RBX::sBodyGyro>::Creator::create() const;

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyPosition, RBX::BodyMover,
    RBX::sBodyPosition>::Creator::create() const;
