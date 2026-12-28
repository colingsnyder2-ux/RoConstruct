// MovingNoPhysicsBase.cpp
// Humanoid movement without physics: the torso is joint-anchored and moved by hand.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_SIMJOB_PENDING
#include "util/Units.h"
#include <algorithm>
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "humanoid/HumanoidStates3.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/PhysicsService.h"
#include "v8world/SimJobStage2008.h" // SimJobStage::removeSimJob 0064d1f0 (MovingNoPhysicsBase::release 0066ed50)
#include "v8tree/ServiceFind.h"

namespace RBX
{
	namespace HUMAN
	{
		const char sSeated[] = "Seated";
		const char sDead[] = "Dead";
		const char sFallingDown[] = "FallingDown";

		Seated::Seated(Humanoid* humanoid) : Base(humanoid)
		{
			Humanoid::event_Seated.fire(humanoid, true);
			setLimbFlag(true);
		}

		Dead::Dead(Humanoid* humanoid) : Base(humanoid)
		{
			if (ModelInstance* character = Humanoid::getCharacterFromHumanoid(humanoid))
				character->breakJoints();
		}

		Seated::~Seated()
		{
			Humanoid::event_Seated.fire(getHumanoid(), false);
		}

		FallingDown::FallingDown(Humanoid* humanoid) : Base(humanoid)
		{
			Humanoid::event_FallingDown.fire(getHumanoid(), true);
			value0c = 3.0f;
		}

		FallingDown::~FallingDown()
		{
			Humanoid::event_FallingDown.fire(getHumanoid(), false);
		}

		const char sMovingNoPhysicsBase[] = "MovingNoPhysicsBase";
		const char sRunningNoPhysics[] = "RunningNoPhysics";
		const char sStrafingNoPhysics[] = "StrafingNoPhysics";

		MovingNoPhysicsBase::~MovingNoPhysicsBase()
		{
			if (torso.get())
				release();
		}

		__declspec(noinline) Assembly* MovingNoPhysicsBase::getTorsoAssembly()
		{
			Primitive* primitive = getHumanoid()->getTorsoPrimitive();
			return primitive ? primitive->getAssembly() : 0;
		}

		Assembly* MovingNoPhysicsBase::getAssemblyConst()
		{
			return getTorsoAssembly();
		}

		Assembly* MovingNoPhysicsBase::getAssembly()
		{
			return getTorsoAssembly();
		}

		// Unanchors the torso and removes this controller from the sim and physics services.
		void MovingNoPhysicsBase::release()
		{
			if (torso->getPrimitive())
				torso->getPrimitive()->setJointAnchored(false);
			connection.disconnect();
			getHumanoid()->getWorld()->getSimJobStage().removeSimJob(this);
			physicsService->onRemoved(torso.get());
			torso.reset();
		}

		// Anchors the torso, watches its ancestry and registers it with the physics service.
		MovingNoPhysicsBase::MovingNoPhysicsBase(Humanoid* humanoid) : Base(humanoid), physicsService(0)
		{
			torso = shared_from(humanoid->getTorsoSlow());
			if (torso)
			{
				frame = torso->getCoordinateFrame();
				torso->getPrimitive()->setJointAnchored(true);
				connection = Instance::event_ancestryChanged.connect(
				    torso.get(), boost::bind(&MovingNoPhysicsBase::onTorsoAncestryChanged, this), 10);
				physicsService = ServiceProvider::find<PhysicsService>(humanoid);
				physicsService->onAdded(torso.get());
				humanoid->getWorld()->getSimJobStage().addSimJob(this);
			}
			Humanoid::event_Running.fire(humanoid, 0.0f);
		}

		// Moves and turns the anchored torso frame toward the walk velocity and floor height.
		void MovingNoPhysicsBase::onStep(float dt, Controller* controller)
		{
			Primitive* body = getHumanoid()->getTorsoPrimitive();
			if (!body)
				return;
			Velocity floor = getFloorVelocity(dt);
			G3D::Vector3 desired = computeWalkVelocity();
			float base = getDesiredAltitude() - 0.1f;
			G3D::Vector3 velocity = desired + floor.linear;
			float difference = base - frame.translation.y;
			if (fabs(difference) > 0.025f)
				velocity.y += Math::sign(difference);
			frame.translation += dt * velocity;
			if (getHumanoid()->getStrafe())
			{
				float rate = getHumanoid()->getWalkRotationalVelocity() * 16.0f;
				Math::rotateAboutYLocal(frame, rate * dt);
			}
			else if (desired.xz() != G3D::Vector2(0.0f, 0.0f))
			{
				Humanoid* humanoid = getHumanoid();
				float desiredHeading = Math::getHeading(velocity);
				float currentHeading = humanoid->getTorsoHeading();
				float rate = Math::radWrap(desiredHeading - currentHeading) * 8.0f;
				Math::rotateAboutYLocal(frame, rate * dt);
			}
			body->setCoordinateFrame(frame);
			if (!velocity.isZero())
				body->setVelocity(Velocity(velocity));
			if (speedSettled())
			{
				Humanoid* humanoid = getHumanoid();
				Humanoid::event_Running.fire(humanoid, desired.length());
			}
			applyFloorImpulse(dt);
		}

		// Pushes the floor's body with a force scaled by the lighter of torso and floor mass.
		void MovingNoPhysicsBase::applyFloorImpulse(float dt)
		{
			Body* root = getHumanoid()->getRootBody();
			if (!root)
				return;

			Primitive* floor = getFloorPrimitive();
			if (!floor)
				return;

			float rootMass = root->getBranchMass();
			float floorMass = floor->getBody()->getBranchMass();
			float mass = std::min(rootMass, floorMass);
			const G3D::Vector3& gravity = Constants::getKmsGravity();

			G3D::Vector3 force;
			force.x = 0;
			float gravityY = Units::kmsAccelerationToRbx(gravity).y;
			SimBody* simBody = floor->getBody()->getRootSimBody();
			force.y = gravityY * mass * dt * .5f;
			force.z = 0;
			if (simBody)
				simBody->accumulateImpulse(force, floorTouchInWorld);
		}

		// Releases the torso if it is no longer the humanoid's torso.
		void MovingNoPhysicsBase::onTorsoAncestryChanged()
		{
			PartInstance* current = getHumanoid()->getTorsoSlow();
			if (torso.get() != current)
				release();
		}

		RunningNoPhysics::RunningNoPhysics(Humanoid* humanoid) : Base(humanoid)
		{
			Humanoid::event_Running.fire(humanoid, 0.0f);
		}

		void RunningNoPhysics::onStep(float dt, Controller* controller)
		{
			MovingNoPhysicsBase::onStep(dt, controller);
		}

		StrafingNoPhysics::StrafingNoPhysics(Humanoid* humanoid) : Base(humanoid)
		{
			Humanoid::event_Strafing.fire(humanoid, false);
		}

		void StrafingNoPhysics::onStep(float dt, Controller* controller)
		{
			MovingNoPhysicsBase::onStep(dt, controller);
		}
	}

	template<>
	const Name& Named<HUMAN::HumanoidState, HUMAN::sSeated>::getName() const
	{
		return Name::declare<HUMAN::sSeated>();
	}

	template<>
	const Name& Named<HUMAN::HumanoidState, HUMAN::sDead>::getName() const
	{
		return Name::declare<HUMAN::sDead>();
	}

	template<>
	const Name& Named<HUMAN::HumanoidState, HUMAN::sFallingDown>::getName() const
	{
		return Name::declare<HUMAN::sFallingDown>();
	}
	template<>
	const Name& Named<HUMAN::HumanoidState, HUMAN::sMovingNoPhysicsBase>::getName() const
	{
		return Name::declare<HUMAN::sMovingNoPhysicsBase>();
	}

	template<>
	const Name& Named<HUMAN::MovingNoPhysicsBase, HUMAN::sRunningNoPhysics>::getName() const
	{
		return Name::declare<HUMAN::sRunningNoPhysics>();
	}

	template<>
	const Name& Named<HUMAN::MovingNoPhysicsBase, HUMAN::sStrafingNoPhysics>::getName() const
	{
		return Name::declare<HUMAN::sStrafingNoPhysics>();
	}
}
