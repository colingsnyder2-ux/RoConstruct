// Body.cpp
// Rigid body in the physics kernel: hierarchy, mass, inertia, forces and coordinate frames.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8kernel/Body2008.h"
#include "util/Controller.h"
#include "reflection/enumconverter.h"

namespace RBX
{
	Body* Body::worldBody; // 0097bec4

	static boost::once_flag worldBodyFlag = BOOST_ONCE_INIT; // 0097bed8 (call_once flag of getWorldBody)

	// 006149c0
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

	// 00613ef0
	Body* Body::calcRoot()
	{
		return parent ? parent->calcRoot() : this;
	}

	// Returns a new state index from a global counter that wraps back to 1.
	// 00613f20
	int Body::getNextStateIndex()
	{
		// initializer; a zero-initialized static would be .bss and fail the referenced-data check).
		static int p = 1; // 0095a898
		if (++p == INT_MAX)
			p = 1;
		return p;
	}

	// 00613f40
	void Body::advanceStateIndex()
	{
		stateIndex = getNextStateIndex();
	}

	// Marks the centre of mass dirty, propagating up to the root's simulation body.
	// 00613f70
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
	// 00613fb0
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
	// 00614040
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
	// 006140b0
	void Body::setMass(float _mass)
	{
		if (mass != _mass)
		{
			makeCofmDirty();
			mass = _mass;
		}
	}

	// Changes the moment of inertia and dirties the centre of mass.
	// 00614110
	void Body::setMoment(const G3D::Matrix3& _momentInBody)
	{
		if (moment != _momentInBody)
		{
			makeCofmDirty();
			moment = _momentInBody;
		}
	}

	// Integrates one physics step, or just clears forces if the body is being throttled.
	// 00614200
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
	// 006142d0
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
	// 00614380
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

	// 00614400
	void Body::setCoordinateFrame(const G3D::CoordinateFrame& worldCord)
	{
		setPv(PV(worldCord, getVelocity()));
	}

	// 00614480
	G3D::Vector3 Body::getBranchCofmPos() const
	{
		return cofm ? getCoordinateFrame().pointToWorldSpace(cofm->getCofmInBody()) : getCoordinateFrame().translation;
	}

	// 006144e0
	G3D::CoordinateFrame Body::getBranchCofmCoordinateFrame() const
	{
		return G3D::CoordinateFrame(getPV().position.rotation, getBranchCofmPos());
	}

	// Sets the new root on this body and all its descendants.
	// 00614530
	void Body::resetRoot(Body* newRoot)
	{
		root = newRoot;
		for (int i = 0; i < children.size(); i++)
			children[i]->resetRoot(newRoot);
	}

	// 00614560
	G3D::Matrix3 Body::getIWorldAtPoint(const G3D::Vector3& point) const
	{
		return Math::getIWorldAtPoint(getPos(), point, getIWorld(), getMass());
	}

	// 006145e0
	G3D::Matrix3 Body::getBranchIWorldAtPoint(const G3D::Vector3& point) const
	{
		return Math::getIWorldAtPoint(getBranchCofmPos(), point, getBranchIWorld(), getBranchMass());
	}

	// Returns the body's rotational plus linear kinetic energy.
	// 00614670
	float Body::kineticEnergy() const
	{
		// named result (the direct return schedules the matrix-row products differently)
		float calc = (pv.velocity.rotational.dot(getIWorld() * pv.velocity.rotational) +
		                 pv.velocity.linear.dot(pv.velocity.linear) * mass) /
		             2;
		return calc;
	}

	// Removes a child, freeing the composite mass object if none are left.
	// 00614760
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
	// 006147f0
	void Body::onChildAdded(Body* child)
	{
		makeCofmDirty();
		children.fastAppend(child);
		if (!cofm)
			cofm = new Cofm(this);
	}

	// Moves the body under a new parent, updating roots, mass and simulation bodies.
	// 006148b0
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
	// 00614ac0
	Body::~Body()
	{
		if (parent)
			setParent(NULL);
		delete simBody;
		simBody = NULL;
	}

	// 00614b40 (boost::call_once target of getWorldBody)
	void Body::initWorldBody()
	{
		worldBody = new Body();
	}

	// 00614bb0
	Body* Body::getWorldBody()
	{
		boost::call_once(&initWorldBody, worldBodyFlag);
		return worldBody;
	}

	// Recomputes a child body's position and velocity from its parent when stale.
	// 00599360
	void Body::updatePV() const
	{
		if (parent)
		{
			const Body* rootNow = root; // root read once per state-index read (edi in the target)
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
		// 00615070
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
		// 00615280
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
