// =============================================================================
// BodyMovers.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BodyMovers.cpp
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

#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8kernel/Kernel2008.h"

namespace RBX
{

	char sBodyPosition[] = "BodyPosition";               // 0095c6e8
	char sBodyVelocity[] = "BodyVelocity";               // 0095c6f8
	char sBodyGyro[] = "BodyGyro";                       // 0095c708
	char sBodyAngularVelocity[] = "BodyAngularVelocity"; // 0095c714
	char sBodyForce[] = "BodyForce";                     // 0095c728
	char sBodyThrust[] = "BodyThrust";                   // 0095c734

	// Template members the shared headers only declare (same definitions as Team.cpp / Message.cpp).
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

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

	BodyMover::BodyMover(const char* name)
		: Instance(name),
		  world(NULL),
		  part()
	{
	}

	BodyMover::~BodyMover()
	{
	}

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

	Reflection::BoundProp<float, 1> BodyGyro::prop_kP("P", "Goals", &BodyGyro::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> BodyGyro::prop_kD("D", "Goals", &BodyGyro::kD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyGyro::prop_maxTorque(
		"maxTorque",
		"Goals",
		&BodyGyro::maxTorque,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::CoordinateFrame, 1> BodyGyro::prop_cframe(
		"cframe",
		"Goals",
		&BodyGyro::cframe,
		Reflection::PropertyDescriptor::STANDARD);

	BodyGyro::BodyGyro()
		: Base(sBodyGyro),
		  kP(3000.0f),
		  kD(500.0f),
		  maxTorque(400000.0f, 0.0f, 400000.0f),
		  cframe()
	{
	}

	void BodyGyro::computeForce(const float dt, bool throttling)
	{
		Body* body = part.lock()->getPrimitive()->getBody();
		computeBalance(body);
		computeOrientation(body);
	}

	Reflection::BoundProp<float, 1> BodyPosition::prop_kP("P", "Goals", &BodyPosition::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<float, 1> BodyPosition::prop_kD("D", "Goals", &BodyPosition::kD, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyPosition::prop_maxForce(
		"maxForce",
		"Goals",
		&BodyPosition::maxForce,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyPosition::prop_position(
		"position",
		"Goals",
		&BodyPosition::position,
		Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForceOld(
		&BodyPosition::getLastForce,
		"lastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForce(
		&BodyPosition::getLastForce,
		"GetLastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);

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

	Reflection::BoundProp<float, 1> BodyVelocity::prop_kP("P", "Goals", &BodyVelocity::kP, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyVelocity::prop_maxForce(
		"maxForce",
		"Goals",
		&BodyVelocity::maxForce,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyVelocity::prop_velocity(
		"velocity",
		"Goals",
		&BodyVelocity::velocity,
		Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceVOld(
		&BodyVelocity::getLastForce,
		"lastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceV(
		&BodyVelocity::getLastForce,
		"GetLastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);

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
		"P",
		"Goals",
		&BodyAngularVelocity::kP,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyAngularVelocity::prop_maxTorque(
		"maxTorque",
		"Goals",
		&BodyAngularVelocity::maxTorque,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyAngularVelocity::prop_angularVelocity(
		"angularvelocity",
		"Goals",
		&BodyAngularVelocity::angularVelocity,
		Reflection::PropertyDescriptor::STANDARD);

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
		"force",
		"Goals",
		&BodyForce::force,
		Reflection::PropertyDescriptor::STANDARD);

	BodyForce::BodyForce()
		: Base(sBodyForce),
		  force(G3D::Vector3::unitY())
	{
	}

	bool BodyForce::preventBodySleep() const
	{
		return force != G3D::Vector3::zero();
	}

	Reflection::BoundProp<G3D::Vector3, 1> BodyThrust::prop_force(
		"force",
		"Goals",
		&BodyThrust::force,
		Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<G3D::Vector3, 1> BodyThrust::prop_location(
		"location",
		"Goals",
		&BodyThrust::location,
		Reflection::PropertyDescriptor::STANDARD);

	BodyThrust::BodyThrust()
		: Base(sBodyThrust),
		  force(G3D::Vector3::unitY()),
		  location(G3D::Vector3::zero())
	{
	}

	bool BodyThrust::preventBodySleep() const
	{
		return force != G3D::Vector3::zero();
	}
}

template class boost::weak_ptr<RBX::PartInstance>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::RunService,RBX::Stepped> *,std::allocator<RBX::Listener<RBX::RunService,RBX::Stepped> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::RunService,RBX::Stepped> *,std::allocator<RBX::Listener<RBX::RunService,RBX::Stepped> *> >;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Name::callDoDeclare<RBX::sBodyGyro>();
template void RBX::Name::callDoDeclare<RBX::sBodyForce>();
template void RBX::Name::callDoDeclare<RBX::sBodyThrust>();
template void RBX::Name::callDoDeclare<RBX::sBodyPosition>();
template void RBX::Name::callDoDeclare<RBX::sBodyVelocity>();
template void RBX::Name::callDoDeclare<RBX::sBodyAngularVelocity>();
