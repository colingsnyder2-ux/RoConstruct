// Body.cpp
// Rigid-body kinematics, center of mass, and base physics joint helpers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Controller.h"
#include "reflection/enumconverter.h"

#include <G3D/Vector3int16.h>
#include "v8kernel/Connector.h"
namespace RBX
{
	Body* Body::worldBody;

	static boost::once_flag worldBodyFlag = BOOST_ONCE_INIT; // 0097bed8 (call_once flag of getWorldBody)

	Body::Body()
	    : leafBodyIndex(-1),
	      numConnectors(0),
	      unreadFlag(false),
	      root(NULL),
	      parent(NULL),
	      index(-1),
	      cofm(NULL),
	      simBody(NULL),
	      canThrottle(true),
	      link(NULL),
	      moment(
	          G3D::Matrix3::identity()), // 00614a1b calls 00513e20 Matrix3::identity (fld1 diagonal), not zero 00513dc0
	      mass(0.0f),
	      stateIndex(getNextStateIndex())
	{
		root = this;
		simBody = new SimBody(this);
	}

	Body* Body::calcRoot()
	{
		return parent ? parent->calcRoot() : this;
	}

	// Returns a new state index from a global counter that wraps back to 1.
	int Body::getNextStateIndex()
	{
		static int p = 1;
		if (++p == INT_MAX)
			p = 1;
		return p;
	}

	void Body::advanceStateIndex()
	{
		stateIndex = getNextStateIndex();
	}

	// Marks the centre of mass dirty, propagating up to the root's simulation body.
	void Body::makeCofmDirty()
	{
		if (!cofm || !cofm->getIsDirty())
		{
			if (getParent())
			{
				getParent()->makeCofmDirty();
			}
			else
			{
				if (simBody)
					simBody->makeDirty();
			}
			if (cofm)
				cofm->makeDirty();
		}
	}

	// Sets position and velocity of a root body and invalidates cached state.
	void Body::setPv(const PV& _pv)
	{
		if (!parent)
		{
			pv = _pv;
			if (simBody)
				simBody->makeDirty();
			advanceStateIndex();
		}
	}

	// Sets the velocity of a root body and invalidates cached state.
	void Body::setVelocity(const Velocity& worldVelocity)
	{
		if (!getParent())
		{
			pv.velocity = worldVelocity;
			advanceStateIndex();
			if (simBody)
				simBody->makeDirty();
		}
	}

	// Changes the mass and dirties the centre of mass.
	void Body::setMass(float _mass)
	{
		if (mass != _mass)
		{
			makeCofmDirty();
			mass = _mass;
		}
	}

	// Changes the moment of inertia and dirties the centre of mass.
	void Body::setMoment(const G3D::Matrix3& _momentInBody)
	{
		if (moment != _momentInBody)
		{
			makeCofmDirty();
			moment = _momentInBody;
		}
	}

	// Integrates one physics step, or just clears forces if the body is being throttled.
	void Body::step(bool throttling)
	{
		if (throttling && canThrottle)
		{
			simBody->resetAccumulators();
		}
		else
		{
			simBody->step();
			pv = cofm == NULL ? simBody->pv : simBody->getOwnerPV();
			advanceStateIndex();
		}
	}

	// Attaches the body to its parent with a fixed offset, dropping any link.
	void Body::setMeInParent(const G3D::CoordinateFrame& _meInParent)
	{
		if (link)
		{
			link->setBody(NULL);
			link = NULL;
		}
		if (getParent())
		{
			meInParent = _meInParent;
			makeCofmDirty();
			root->advanceStateIndex();
		}
	}

	// Attaches the body to its parent through a link.
	void Body::setMeInParent(Link* _link)
	{
		if (link && link != _link)
			link->setBody(NULL);
		if (getParent())
		{
			link = _link;
			link->setBody(this);
			makeCofmDirty();
			root->advanceStateIndex();
		}
	}

	void Body::setCoordinateFrame(const G3D::CoordinateFrame& worldCord)
	{
		setPv(PV(worldCord, getVelocity()));
	}

	G3D::Vector3 Body::getBranchCofmPos() const
	{
		return cofm ? getCoordinateFrame().pointToWorldSpace(cofm->getCofmInBody()) : getCoordinateFrame().translation;
	}

	G3D::CoordinateFrame Body::getBranchCofmCoordinateFrame() const
	{
		return G3D::CoordinateFrame(getPV().position.rotation, getBranchCofmPos());
	}

	// Sets the new root on this body and all its descendants.
	void Body::resetRoot(Body* newRoot)
	{
		root = newRoot;
		for (int i = 0; i < children.size(); i++)
			children[i]->resetRoot(newRoot);
	}

	G3D::Matrix3 Body::getIWorldAtPoint(const G3D::Vector3& point) const
	{
		return Math::getIWorldAtPoint(getPos(), point, getIWorld(), getMass());
	}

	G3D::Matrix3 Body::getBranchIWorldAtPoint(const G3D::Vector3& point) const
	{
		return Math::getIWorldAtPoint(getBranchCofmPos(), point, getBranchIWorld(), getBranchMass());
	}

	// Returns the body's rotational plus linear kinetic energy.
	float Body::kineticEnergy() const
	{
		// named result (the direct return schedules the matrix-row products differently)
		float calc = (pv.velocity.rotational.dot(getIWorld() * pv.velocity.rotational) +
		                 pv.velocity.linear.dot(pv.velocity.linear) * mass) /
		             2;
		return calc;
	}

	// Removes a child, freeing the composite mass object if none are left.
	void Body::onChildRemoved(Body* child)
	{
		children.fastRemove(child);
		if (numChildren() == 0)
		{
			delete cofm;
			cofm = NULL;
		}
		makeCofmDirty();
	}

	// Adds a child and creates the composite mass object if needed.
	void Body::onChildAdded(Body* child)
	{
		makeCofmDirty();
		children.fastAppend(child);
		if (!cofm)
			cofm = new Cofm(this);
	}

	// Moves the body under a new parent, updating roots, mass and simulation bodies.
	void Body::setParent(Body* newParent)
	{
		if (parent != newParent)
		{
			if (link)
			{
				link->setBody(NULL);
				link = NULL;
			}
			if (getParent())
			{
				parent->onChildRemoved(this);
			}
			else
			{
				delete simBody;
				simBody = NULL;
			}
			parent = newParent;
			if (newParent)
				newParent->onChildAdded(this);
			else
				simBody = new SimBody(this);
			Body* myRoot = getParent() ? getParent()->calcRoot() : this;
			myRoot->advanceStateIndex();
			resetRoot(myRoot);
		}
	}

	// Detaches from the parent and deletes the simulation body.
	Body::~Body()
	{
		if (parent)
			setParent(NULL);
		delete simBody;
		simBody = NULL;
	}

	void Body::initWorldBody()
	{
		worldBody = new Body();
	}

	Body* Body::getWorldBody()
	{
		boost::call_once(&initWorldBody, worldBodyFlag);
		return worldBody;
	}

	// Recomputes a child body's position and velocity from its parent when stale.
	void Body::updatePV() const
	{
		if (parent)
		{
			const Body* rootNow = root; // root read once per state-index read
			rootNow->updatePV();
			if (stateIndex != rootNow->stateIndex)
			{
				parent->updatePV();
				const G3D::CoordinateFrame& meInParentNow = link ? link->getChildInParent() : meInParent;
				recoveredPVLocalFrame(parent->getPV(), meInParentNow, pv);
				const Body* rootAfter = root;
				rootAfter->updatePV();
				stateIndex = rootAfter->stateIndex;
			}
		}
	}

	namespace Reflection
	{
		// Registers the names of the controller input type enum values.
		template<>
		EnumDesc<Controller::InputType>::EnumDesc() : EnumDescriptor("InputType", typeid(Controller::InputType))
		{
			addPair(Controller::NO_INPUT, "NoInput");
			addPair(Controller::LEFT_TRACK_INPUT, "LeftTread");
			addPair(Controller::RIGHT_TRACK_INPUT, "RightTread");
			addPair(Controller::RIGHT_LEFT_INPUT, "Steer");
			addPair(Controller::BACK_FORWARD_INPUT, "Throtle");
			addPair(Controller::UP_DOWN_INPUT, "UpDown");
			addPair(Controller::BUTTON_1_INPUT, "Action1");
			addPair(Controller::BUTTON_2_INPUT, "Action2");
			addPair(Controller::BUTTON_3_INPUT, "Action3");
			addPair(Controller::BUTTON_4_INPUT, "Action4");
			addPair(Controller::BUTTON_3_4_INPUT, "Action5");
			addPair(Controller::CONSTANT_INPUT, "Constant");
			addPair(Controller::SIN_INPUT, "Sin");
		}

		// Registers the names of the controller type enum values.
		template<>
		EnumDesc<Controller::ControllerType>::EnumDesc()
		    : EnumDescriptor("ControllerType", typeid(Controller::ControllerType))
		{
			addPair(Controller::PLAYER_CONTROLLER, "Player");
			addPair(Controller::PRIMARY_CONTROLLER, "KeyboardRight");
			addPair(Controller::SECONDARY_CONTROLLER, "KeyboardLeft");
			addPair(Controller::PAD_ONE_CONTROLLER, "Joypad1");
			addPair(Controller::PAD_TWO_CONTROLLER, "Joypad2");
			addPair(Controller::AI_CHASE_CONTROLLER, "Chase");
			addPair(Controller::AI_FLEE_CONTROLLER, "Flee");
			addPair(Controller::NO_CONTROLLER, "None");
		}
	}
}

// INFERRED: RBX::Body::getDepth (placeholder name for 005e7370)

// Returns how many levels down the body is in its parent chain.
int RBX::Body::getDepth() const
{
	if (const Body* p = getParent())
		return p->getDepth() + 1;
	return 1;
}

namespace RBX
{
	__forceinline G3D::Vector3 getClippedSortedSize(const G3D::Vector3& v)
	{
		return v.max(G3D::Vector3(1.0f, 1.0f, 1.0f));
	}

	// Returns the joint spring stiffness for a part of the given size and shape.
	const float Constants::getJointK(const G3D::Vector3& gridSize, bool ball)
	{
		G3D::Vector3 sortedSize = Math::sortVector3(gridSize);
		G3D::Vector3 clippedSize = getClippedSortedSize(sortedSize);

		float JointKMultiplier = getJointKMultiplier(clippedSize, ball);

		if (sortedSize.x < 1.0)
			JointKMultiplier *= sortedSize.x;

		return JointKMultiplier * 960000.0f;
	}

	// Maps elasticity to a stepped multiplier.
	const float Constants::getElasticMultiplier(float elasticity)
	{
		if (elasticity < 0.05f)
			return 0.28f;
		else if (elasticity < 0.26f)
			return 0.42f;
		else if (elasticity < 0.51f)
			return 0.57f;
		else if (elasticity < 0.76f)
			return 0.8f;
		else
			return 1.0f;
	}

	// Looks up the stiffness multiplier for a clipped part size, for balls or blocks.
	const float Constants::getJointKMultiplier(const G3D::Vector3& clippedSortedSize, bool ball)
	{
		G3D::Vector3int16 size(clippedSortedSize);

		if (ball)
		{
			switch (size.x)
			{
				case 1:
					return 0.23f;
				case 2:
					return 1.49f;
				case 3:
					return 4.43f;
				case 4:
					return 11.5f;
				default:
					return (float)(size.x * size.x * size.x) * 0.175f;
			}
		}

		int x = size.x;

		switch (x)
		{
			case 1:
				switch (size.y)
				{
					case 1:
						switch (size.z)
						{
							case 1:
								return 0.91f;
							case 2:
								return 1.61f;
							case 3:
								return 2.0f;
							case 4:
								return 2.13f;
							default:
								return (float)size.z * 0.4f;
						}
					case 2:
					{
						int z = size.z;

						switch (z)
						{
							case 2:
								return 3.5f;
							case 3:
								return 4.16f;
							case 4:
								return 4.79f;
						}

						return (float)z < 15.0f ? (float)z * 0.9f : (float)z * 0.75f;
					}
					case 3:
						return (float)size.z < 7.0f ? (float)size.z * 1.66f : (float)size.z * 1.18f;
					case 4:
						return (float)size.z < 7.0f ? (float)size.z * 2.26f : (float)size.z * 1.53f;
					default:
						return ((float)size.y * 0.3f + 0.66f) * (float)size.z;
				}
			case 2:
				break;
			default:
				return (float)(size.z * size.y * x) * 0.25f;
		}

		int y = size.y;
		float value;

		switch (y)
		{
			case 2:
			{
				int z = size.z;

				switch (z)
				{
					case 2:
						return 7.34f;
					case 3:
						return 9.9f;
					case 4:
						return 11.22f;
				}

				value = (float)z;
				if (value < 15.0f)
					return value * 1.9f;
				break;
			}
			case 3:
			{
				int z = size.z;

				switch (z)
				{
					case 3:
						return 15.0f;
					case 4:
						return 19.0f;
				}

				value = (float)z;
				if (value < 15.0f)
					return value + value;
				break;
			}
			default:
				return ((float)y * 0.66f) * size.z;
		}

		return value * 1.5f;
	}

	const float Constants::getKmsMaxJointForce(float grid1, float grid2)
	{
		int grid1int = std::max(1, G3D::iRound(grid1));
		int grid2int = std::max(1, G3D::iRound(grid2));

		int width = std::max(grid1int, grid2int);
		int overlap = std::min(grid1int, grid2int);

		float force;

		if (width < 7)
		{
			force = MAX_LEGO_JOINT_FORCES_MEASURED[width];
		}
		else
		{
			force = MAX_LEGO_JOINT_FORCES_MEASURED[6] * (width / 7.0f);
		}

		force *= 0.5f;

		return force * overlap * 7500.0f;
	}

	// defined after its reader, so the initializer is not visible to it.
	const float Constants::MAX_LEGO_JOINT_FORCES_MEASURED[7] = {0.0f, 1.098f, 2.134f, 2.427f, 3.191f, 4.571f, 4.681f};

	// RBX::Constants::uiDt 006492f0: the 30 Hz UI step. INFERRED: written 1/30 (the exe holds the folded float).

	const float Constants::uiDt()
	{
		return 1.0f / 30.0f;
	}

	const float Constants::kernelDt()
	{
		return 1.0f / 4560.0f;
	}

	const int Constants::uiStepsPerSec()
	{
		return 30;
	}

	const int Constants::kernelStepsPerWorldStep()
	{
		return 19;
	}

	const float Constants::worldDt()
	{
		return 1.0f / 240.0f;
	}

	const int Constants::worldStepsPerUiStep()
	{
		return 8;
	}

	const int Constants::worldStepsPerSec()
	{
		return 240;
	}

	// Applies spring force between two points and breaks past the force limit.
	void PointToPointBreakConnector::computeForce(const float dt, bool throttling)
	{
		if (!broken)
		{
			const G3D::Vector3& force = (point1->getWorldPos() - point0->getWorldPos()) * -k;
			broken = Math::taxiCabMagnitude(force) > breakForce;
			point0->accumulateForce(-force);
			point1->accumulateForce(force);
		}
	}

	bool ContactConnector::isGeoPairWithinTolerance()
	{
		return geoPair.isWithinPointPlaneTolerance();
	}

	// Computes the hinge axis, current angle and angular speed between the two bodies.
	void RotateConnector::computeParams(G3D::Vector3& normal, float& rotation, float& rotVel)
	{
		G3D::Vector3 ray0base0_delta = ray0->getWorldPos() - base0->getWorldPos();
		normal = ray0base0_delta;
		normal.unitize();
		G3D::Vector3 ref0base0_delta = ref0->getWorldPos() - base0->getWorldPos();
		G3D::Vector3 ref1base0_delta = ref1->getWorldPos() - base0->getWorldPos();

		float funnyCalculation1 = normal.dot(ref0base0_delta);
		float funnyCalculation2 = normal.dot(ref1base0_delta);

		G3D::Vector3 ref0base0_delta_funny = ref0base0_delta - (normal * funnyCalculation1);
		G3D::Vector3 ref1base0_delta_funny = ref1base0_delta - (normal * funnyCalculation2);

		int oldWindings = windings;

		float tripleProdThing = ref0base0_delta_funny.cross(ref1base0_delta_funny).dot(normal);
		float dotThing = ref1base0_delta_funny.dot(ref0base0_delta_funny);

		float result = atan2(tripleProdThing, dotThing);

		if (lastRotation > G3D::halfPi())
		{
			if (result < -G3D::halfPi())
				windings = oldWindings + 1;
		}
		else if (lastRotation < -G3D::halfPi())
		{
			if (result > G3D::halfPi())
				windings = oldWindings - 1;
		}

		rotation = windings * Math::twoPi() + result;
		rotVel = rotation - (Math::twoPi() * oldWindings + lastRotation);
		lastRotation = result;
	}

	// Applies motor torque toward the goal angle.
	void RotateConnector::computeForce(const float dt, bool throttling)
	{
		G3D::Vector3 normal;
		float rotation;
		float rotVel;
		computeParams(normal, rotation, rotVel);

		float currentGoal = kernelInput.setGoal(rotation);

		float torqueMagnitude = (currentGoal - rotation) * k;
		G3D::Vector3 torque = normal * torqueMagnitude;

		ref0->getBody()->accumulateTorque(-torque);
		ref1->getBody()->accumulateTorque(torque);
	}

	int ContactConnector::numActiveConnectors;
	int ContactConnector::numInactiveConnectors;

	// Returns the share of contact connectors in use and resets the counters.
	float ContactConnector::percentConnectorsActive()
	{
		int sum = numActiveConnectors + numInactiveConnectors;
		float answer = (sum == 0) ? -1.0f : (float)numActiveConnectors / sum;
		numActiveConnectors = 0;
		numInactiveConnectors = 0;
		return answer;
	}

	// Computes contact spring and friction forces when the two shapes overlap.
	void ContactConnector::computeForce(const float dt, bool throttling)
	{
		PairParams params;
		geoPair.computeLengthNormalPosition(params);

		if (params.length < 0.0f)
		{
			numActiveConnectors++;
			float normalVel;
			G3D::Vector3 perpVel;
			geoPair.computeNormalPerpVel(normalVel, perpVel, params);
			frictionOffset += dt * perpVel;

			float frictionSpring = k * 0.2f;
			float mag = frictionOffset.magnitude() * frictionSpring;
			float maxFriction = kFriction * forceMagLast;

			if (maxFriction < mag && mag > 0.00000001)
				frictionOffset *= (maxFriction / mag);

			frictionOffset -= params.normal * frictionOffset.dot(params.normal);

			float newThreshold;
			if (threshold != 0)
			{
				newThreshold = (threshold + 0.01f) * 0.999f - 0.01f;
			}
			else
			{
				if (firstApproach == 0)
					newThreshold = 0;
				else
					newThreshold = params.length;
			}
			threshold = newThreshold;

			float newFirstApproach;
			if (firstApproach != 0)
				newFirstApproach = (firstApproach + 0.01f) * 0.999f - 0.01f;
			else
				newFirstApproach = params.length;
			firstApproach = newFirstApproach;

			float kApplied = normalVel < 0 ? k : kNeg;
			float springForce = (firstApproach - params.length) * kApplied;
			forceMagLast = springForce;
			forceMagLast = params.length <= threshold ? forceMagLast : 0.0f;

			G3D::Vector3 frictionForce = frictionOffset * frictionSpring;
			G3D::Vector3 force = (forceMagLast * params.normal) - frictionForce;
			geoPair.forceToBodies(force, params.position);
		}
		else
		{
			numInactiveConnectors++;
			firstApproach = 0;
			threshold = 0;
			forceMagLast = 0;
		}
	}

	bool ContactConnector::canThrottle() const
	{
		return geoPair.getBody(0)->getCanThrottle() && geoPair.getBody(1)->getCanThrottle();
	}

	// Sets contact stiffness and friction values and clears history.
	ContactConnector::ContactConnector(float _k, float _kNeg, float _kFriction) : geoPair()
	{
		k = _k;
		kNeg = _kNeg;
		kFriction = _kFriction;
		frictionOffset = G3D::Vector3::zero();
		firstApproach = 0;
		threshold = 0;
		forceMagLast = 0;
	}

	// Applies spring force and breaks when pulled apart along the face normal too hard.
	void NormalBreakConnector::computeForce(const float dt, bool throttling)
	{
		if (!broken)
		{
			const G3D::Vector3& worldNormal = Math::getWorldNormal(normalIdBody0, point0->getBody()->getPV().position);
			const G3D::Vector3& force = -k * (point1->getWorldPos() - point0->getWorldPos());
			float forceDot = force.dot(worldNormal);
			broken = -forceDot > breakForce;
			forceToPoints(force);
		}
	}

	Body* PointToPointBreakConnector::getBody(int i)
	{
		return i == 0 ? point0->getBody() : point1->getBody();
	}

	RotateConnector::RotateConnector(Point* base0, Point* ray0, Point* ref0, Point* ref1, float kValue, float armLength)
	    : k(kValue * armLength * armLength),
	      base0(base0),
	      ray0(ray0),
	      ref0(ref0),
	      ref1(ref1),
	      lastRotation(0.0f),
	      windings(0)
	{
	}

	Body* RotateConnector::getBody(int i)
	{
		return i == 0 ? ref0->getBody() : ref1->getBody();
	}

	// Spring energy 0.5 * k * |p1 - p0|^2.
	float PointToPointBreakConnector::potentialEnergy()
	{
		float distance = (point1->getWorldPos() - point0->getWorldPos()).length();
		return k * distance * distance * 0.5f;
	}

	// True if a point-plane pair is still within 0.02 of touching.
	bool GeoPair::isWithinPointPlaneTolerance()
	{
		if (geoPairType == POINT_PLANE_PAIR)
		{
			PairParams params;
			computePointPlane(params);
			return params.length < 0.02f;
		}
		return true;
	}
}

#include "v8world/Joint.h"
#include "v8world/World.h"

#include "v8world/SimJob.h"
#include "util/StlExtra.h"
#include "v8world/Assembly.h"
#include "v8kernel/Kernel.h"
namespace RBX
{
	Joint::Joint(Primitive* prim0, Primitive* prim1, const G3D::CoordinateFrame& _jointCoord0,
	    const G3D::CoordinateFrame& _jointCoord1)
	    : Edge(prim0, prim1),
	      jointOwner(NULL),
	      active(false)
	{
		jointCoord0 = Math::snapToGrid(_jointCoord0, 0.1f);
		jointCoord1 = Math::snapToGrid(_jointCoord1, 0.1f);
	}

	Joint::Joint() : Edge(NULL, NULL), jointOwner(NULL), active(false), jointCoord0(), jointCoord1() {}

	Joint::~Joint() {}

	// Changes a connected primitive, telling the world before and after.
	void Joint::setPrimitive(int i, Primitive* p)
	{
		if (p != getPrimitive(i))
		{
			World* world = getWorld();
			if (world && getPrimitive(i))
				world->onJointPrimitiveNulling(this, getPrimitive(i));
			Edge::setPrimitive(i, p);
			if (world && p)
				world->onJointPrimitiveSet(this, p);
		}
	}

	// Changes one joint frame and tells the world.
	void Joint::setJointCoord(int i, const G3D::CoordinateFrame& c)
	{
		if (c != getJointCoord(i))
		{
			if (i == 0)
				jointCoord0 = c;
			else
				jointCoord1 = c;

			World* world = getWorld();
			if (world)
			{
				world->removeJoint(this);
				world->insertJoint(this);
			}
		}
	}

	bool Joint::canBuildJointLoose(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.05f, 0.05f);
	}

	bool Joint::canBuildJointTight(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		return canBuildJoint(p0, p1, nId0, nId1, 0.01f, 0.01f);
	}

	IJointOwner* Joint::getJointOwner() const
	{
		return jointOwner;
	}

	bool Joint::canBuildJoint(
	    Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1, float angleMax, float planarMax)
	{
		if (!Math::fuzzyAxisAligned(p0->getCoordinateFrame().rotation, p1->getCoordinateFrame().rotation, angleMax))
			return false;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);
		if (!Face::hasOverlap(f0, f1, 0.35f))
			return false;

		if (!Face::overlapWithinPlanes(f0, f1, planarMax))
			return false;

		return true;
	}

	void Joint::setJointOwner(IJointOwner* value)
	{
		jointOwner = value;
	}

	// Reports whether both attachment frames coincide in the world.
	bool RigidJoint::isAligned()
	{
		G3D::CoordinateFrame c0 = getPrimitive(0)->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame c1 = getPrimitive(1)->getCoordinateFrame() * jointCoord1;
		return Math::fuzzyEq(c0, c1, 1e-5f, 1e-5f);
	}

	// Returns where the moving part must be to line up with the stationary one.
	G3D::CoordinateFrame RigidJoint::align(Primitive* pMove, Primitive* pStay)
	{
		const G3D::CoordinateFrame& cMove = getJointCoord(pMove == getPrimitive(0) ? 0 : 1);
		const G3D::CoordinateFrame& cStay = getJointCoord(pStay == getPrimitive(0) ? 0 : 1);
		G3D::CoordinateFrame jointWorld = pStay->getCoordinateFrame() * cStay;
		return jointWorld * cMove.inverse();
	}

	// Builds both attachment frames from the first part's face.
	void RigidJoint::faceIdToCoords(
	    Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1, G3D::CoordinateFrame& c0, G3D::CoordinateFrame& c1)
	{
		c0 = p0->getFaceCoordInObject(nId0);
		G3D::CoordinateFrame jointInWorld = p0->getCoordinateFrame() * c0;
		c1 = p1->getCoordinateFrame().toObjectSpace(jointInWorld);
	}

	// Returns the child's frame relative to the parent through the joint.
	G3D::CoordinateFrame RigidJoint::getChildInParent(Primitive* parent, Primitive* child)
	{
		const G3D::CoordinateFrame& c0 = getJointCoord(parent == getPrimitive(0) ? 0 : 1);
		const G3D::CoordinateFrame& c1 = getJointCoord(child == getPrimitive(0) ? 0 : 1);

		return c0 * c1.inverse();
	}

	// True if attached to a simulation job.
	bool MechanismTracker::tracking()
	{
		if (this->simJob)
			return true;
		return false;
	}

	// Returns the simulation job of a primitive's assembly, or null.
	SimJob* SimJob::getSimJobFromPrimitive(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return assembly->getSimJob();
		return 0;
	}

	SimJob::SimJob() {}

	AssemblySimJob::AssemblySimJob(Assembly* assembly) : assembly(assembly) {}

	// Detaches from the current simulation job.
	void MechanismTracker::stopTracking()
	{
		if (simJob)
		{
			fastRemoveShort(simJob->mechanisms, this);
			simJob = NULL;
		}
	}

	SimJob* MechanismTracker::getSimJob()
	{
		return simJob;
	}

	// Moves the tracker to another simulation job.
	void MechanismTracker::setSimJob(SimJob* job)
	{
		stopTracking();
		if (job)
		{
			job->mechanisms.push_back(this);
			simJob = job;
		}
	}

	// Moves every tracker from one job to another.
	void SimJob::transferMechanisms(SimJob* from, SimJob* to)
	{
		while (!from->mechanisms.empty())
		{
			from->mechanisms.back()->setSimJob(to);
		}
	}

	// Walks up or down the stage chain to the requested stage type.
	IStage* IPipelined::getStage(IStage::StageType stageType) const
	{
		IStage* stage = currentStage;
		while (stage->getStageType() != stageType)
		{
			stage = static_cast<int>(stage->getStageType()) > static_cast<int>(stageType) ? stage->getUpstream()
			                                                                              : stage->getDownstream();
		}
		return stage;
	}

	void IPipelined::removeFromPipeline(IStage*)
	{
		currentStage = NULL;
	}

	void IPipelined::putInKernel(Kernel* kernel)
	{
		currentStage = kernel;
	}

	void IPipelined::putInPipeline(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::putInStage(IStage* stage)
	{
		currentStage = stage;
	}

	void IPipelined::removeFromStage(IStage*)
	{
		currentStage = currentStage->getUpstream();
	}

	Kernel* IPipelined::getKernel() const
	{
		return static_cast<Kernel*>(getStage(static_cast<IStage::StageType>(7)));
	}

	void IPipelined::removeFromKernel()
	{
		currentStage = currentStage->getUpstream();
	}
}
