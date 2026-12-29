// Accoutrement.cpp
// Character accoutrements (hats, clothing) and Freefall/Flying/Jumping/GettingUp humanoid states.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointInstance.h"
#include "humanoid/Humanoid.h"
#include "tool/DragUtilities.h"
#include "Network/Players.h"
#include "ActiveDocView.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	const char sAccoutrement[] = "Accoutrement";
	const char sHat[] = "Hat";

	template <>
	Reflection::ClassDescriptor& Reflection::Described<Accoutrement, sAccoutrement,
	    FactoryProduct<Accoutrement, Instance, sAccoutrement> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sAccoutrement);
		return descriptor;
	}

	template <>
	Reflection::ClassDescriptor&
	Reflection::Described<Hat, sHat, FactoryProduct<Hat, Accoutrement, sHat> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Accoutrement::classDescriptor(), sHat);
		return descriptor;
	}

	// Property descriptors.
	Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint("AttachmentPoint", "Appearance",
	    &Accoutrement::getAttachmentPoint, &Accoutrement::setAttachmentPoint,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentPos("AttachmentPos", "Appearance",
	    &Accoutrement::getAttachmentPos, &Accoutrement::setAttachmentPos, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentForward("AttachmentForward", "Appearance",
	    &Accoutrement::getAttachmentForward, &Accoutrement::setAttachmentForward, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentUp("AttachmentUp", "Appearance",
	    &Accoutrement::getAttachmentUp, &Accoutrement::setAttachmentUp, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentRight("AttachmentRight", "Appearance",
	    &Accoutrement::getAttachmentRight, &Accoutrement::setAttachmentRight, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, int> prop_BackendAccoutrementState("BackendAccoutrementState",
	    "Appearance", &Accoutrement::getBackendAccoutrementState, &Accoutrement::setBackendAccoutrementState,
	    Reflection::PropertyDescriptor::STREAMING);

	Accoutrement::Accoutrement() : backendAccoutrementState(NOTHING)
	{
		setName(
		    sAccoutrement);
	}

	Accoutrement::~Accoutrement() {}

	const G3D::CoordinateFrame& Accoutrement::getAttachmentPoint() const
	{
		return attachmentPoint;
	}

	// INFERRED: noinline; 005b2510 calls 005b0920 out of line.
	__declspec(noinline) void Accoutrement::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	const G3D::Vector3 Accoutrement::getAttachmentPos() const
	{
		return attachmentPoint.translation;
	}

	const G3D::Vector3 Accoutrement::getAttachmentForward() const
	{
		return attachmentPoint.lookVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentUp() const
	{
		return attachmentPoint.upVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentRight() const
	{
		return attachmentPoint.rightVector();
	}

	// Forwards camera-near distance to children that care.
	void Accoutrement::onCameraNear(float distance)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (ICameraSubject* subject = dynamic_cast<ICameraSubject*>(getChild(i)))
				subject->onCameraNear(distance);
		}
	}

	// Draws selection highlights for renderable children.
	void Accoutrement::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	// Updates the backend wear state and notifies listeners.
	void Accoutrement::setBackendAccoutrementState(int value)
	{
		if (value != backendAccoutrementState)
		{
			backendAccoutrementState = (AccoutrementState)value;
			raisePropertyChanged(prop_BackendAccoutrementState);
		}
	}

	void Accoutrement::setDesiredState(AccoutrementState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			if (backendAccoutrementState < desiredState)
			{
				switch (backendAccoutrementState)
				{
					case IN_CHARACTER:
						upTo_Equipped();
						break;
					case IN_WORKSPACE:
						upTo_InCharacter();
						break;
					case HAS_HANDLE:
						upTo_InWorkspace();
						break;
					case NOTHING:
						connectTouchEvent();
						break;
					default:
						break;
				}
				setBackendAccoutrementState(backendAccoutrementState + HAS_HANDLE);
			}
			else if (desiredState < backendAccoutrementState)
			{
				switch (backendAccoutrementState)
				{
					case EQUIPPED:
						downFrom_Equipped();
						break;
					case IN_CHARACTER:
						downFrom_InCharacter();
						break;
					case IN_WORKSPACE:
						downFrom_InWorkspace();
						break;
					case HAS_HANDLE:
						downFrom_HasHandle();
						break;
					default:
						break;
				}
				setBackendAccoutrementState(backendAccoutrementState - HAS_HANDLE);
			}
		} while (desiredState != backendAccoutrementState);
	}

	// Welds the handle to the wearer's head and stops it colliding.
	void Accoutrement::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* head = humanoid->getHead();
		PartInstance* handle = getHandle();
		if (handle)
			handle->setCanCollide(false);

		buildWeld(head, handle, humanoid->getTopOfHead(), attachmentPoint, "HeadWeld");
	}

	// Removes the head weld and places the dropped hat above the character.
	void Accoutrement::downFrom_Equipped()
	{
		ModelInstance* character = NULL;

		if (weld)
		{
			PartInstance* part = weld->getPart0();
			if (part)
				character = dynamic_cast<ModelInstance*>(part->getParent());

			weld->setParent(NULL);
			weld.reset();
		}

		if (Humanoid::modelIsCharacter(character))
		{
			G3D::CoordinateFrame cf = character->getLocation();
			G3D::Vector3 pos = cf.translation;
			pos.y += 4.0f;
			pos += cf.lookVector() * 8.0f;

			PartInstance* handle = getHandle();
			if (handle)
			{
				handle->setCanCollide(true);
				handle->moveToPoint(pos);
				handle->setRotationalVelocity(G3D::Vector3(1.0f, 1.0f, 1.0f));
			}
		}

		onCameraNear(999.0f);
		connectTouchEvent();
	}

	// Listens for the handle being touched, if there is a handle.
	void Accoutrement::connectTouchEvent()
	{
		if (PartInstance* handle = getHandle())
			handleTouched = PartInstance::event_Touched.connect(
			    handle, boost::bind(&Accoutrement::onEvent_HandleTouched, this, _1), 10);
		else
			handleTouched.disconnect();
	}

	// Lets a character with a torso and no accoutrement pick this one up when it touches the handle.
	// handleTouched.
	void Accoutrement::onEvent_HandleTouched(boost::shared_ptr<Instance> other)
	{
		if (backendAccoutrementState == IN_WORKSPACE)
		{
			Instance* character = other->getParent();

			if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
			{
				if (humanoid->getTorso() && !character->findFirstChildOfType<Accoutrement>())
					setParent(character);
			}
		}
	}

	// shared_ptr is released on return.
	void Accoutrement::onEvent_AddedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
			updateDesiredState();
	}

	// Updates state when a child such as the weld is removed on the server.
	void Accoutrement::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(NOTHING, ServiceProvider::findServiceProvider(this));
			updateDesiredState();
		}
	}

	// Drops every other accoutrement on the model into the workspace.
	void Accoutrement::dropAllOthers(ModelInstance* model, Accoutrement* accoutrement)
	{
		Workspace* workspace = Workspace::findWorkspace(model);
		if (workspace)
		{
			while (Accoutrement* other = model->findFirstChildOfType<Accoutrement>())
			{
				if (other != accoutrement)
					other->setParent(workspace);
			}
		}
	}

	void Accoutrement::setAttachmentPos(const G3D::Vector3& v)
	{
		setAttachmentPoint(G3D::CoordinateFrame(attachmentPoint.rotation, v));
	}

	Hat::Hat()
	{
		setName(
		    sHat);
	}

	// Loads XML properties but ignores the saved backend wear state.
	void Accoutrement::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		const Name* name = NULL;
		if (const XmlAttribute* attrib = propertyElement->findAttribute(name_name))
		{
			if (attrib->getValue(name))
			{
				if (name->name == "BackendAccoutrementState")
					return;
			}
		}
		Instance::readProperty(propertyElement, binder);
	}

	const PartInstance* Accoutrement::getHandleConst() const
	{
		return dynamic_cast<PartInstance*>(findFirstChildByName("Handle"));
	}

	const G3D::CoordinateFrame Accoutrement::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	void Accoutrement::setAttachmentPoint(const G3D::CoordinateFrame& value)
	{
		if (value != attachmentPoint)
		{
			attachmentPoint = value;
			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();
			raisePropertyChanged(prop_AttachmentPoint);
			if (weld)
				weld->setC1(attachmentPoint);
		}
	}

	// Rebuilds the attachment point's rotation so that it faces along the given direction.
	void Accoutrement::setAttachmentForward(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 oldX = c.rotation.getColumn(0);
		G3D::Vector3 oldY = c.rotation.getColumn(1);
		G3D::Vector3 z = -v.direction();
		G3D::Vector3 x = oldY.cross(z);
		x.unitize();
		G3D::Vector3 y = z.cross(x);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	// The x87 order needs both copies of the first cross product.
	void Accoutrement::setAttachmentUp(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col0 = c.rotation.getColumn(0);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 y = v.direction();
		G3D::Vector3 yc = y;
		G3D::Vector3 oldX = col0;
		G3D::Vector3 z = oldX.cross(yc);
		z.unitize();
		G3D::Vector3 yy = y;
		G3D::Vector3 zc = z;
		G3D::Vector3 x = yy.cross(zc);
		x.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	// The copies of the direction and the old column are needed for the x87 order.
	void Accoutrement::setAttachmentRight(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col1 = c.rotation.getColumn(1);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 x = v.direction();
		G3D::Vector3 xc = x;
		G3D::Vector3 oldY = col1;
		G3D::Vector3 z = xc.cross(oldY);
		z.unitize();
		G3D::Vector3 xx = x;
		G3D::Vector3 zc = z;
		G3D::Vector3 y = zc.cross(xx);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	XmlElement* Accoutrement::write()
	{
		if (!writeUnlocked)
			return new XmlElement(tag_External, InstanceHandle(this));
		else
			return Instance::write();
	}

	// EQUIPPED with a torso, else NOTHING; IN_WORKSPACE when the parent is no character.
	Accoutrement::AccoutrementState Accoutrement::computeDesiredState(Instance* testParent)
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);
		if (!humanoid)
			return IN_WORKSPACE;
		if (!humanoid->getTorso())
			return NOTHING;
		return EQUIPPED;
	}

	Accoutrement::AccoutrementState Accoutrement::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;
		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;
		return computeDesiredState(getParent());
	}

	void Accoutrement::updateDesiredState()
	{
		setDesiredState(computeDesiredState(), ServiceProvider::findServiceProvider(this));
	}

	void Accoutrement::onAncestorChanged(const AncestorChanged& event)
	{
		const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
		const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);
		if (oldProvider)
		{
			if (Network::Players::backendProcessing(oldProvider, true))
				setDesiredState(NOTHING, oldProvider);
			else
				backendAccoutrementState = NOTHING;
		}
		Instance::onAncestorChanged(event);
		if (newProvider && Network::Players::backendProcessing(newProvider, true))
			updateDesiredState();
	}

	// INFERRED: askSetParent is inline in Accoutrement.h; its address is taken to emit the out-of-line copy.
	bool (Accoutrement::* const accoutrementAskSetParentAnchor)(
	    const Instance*) const = (bool (Accoutrement::*)(const Instance*) const)0;

	// Watches the wearing character for children being added or removed.
	// INFERRED: noinline; setDesiredState calls 005b1e50 out of line.
	void Accoutrement::upTo_InCharacter()
	{
		characterChildAdded = Instance::event_childAdded.connect(
		    getParent(), boost::bind(&Accoutrement::onEvent_AddedBackend, this, _1), 10);
		characterChildRemoved = Instance::event_childRemoved.connect(
		    getParent(), boost::bind(&Accoutrement::onEvent_RemovedBackend, this, _1), 10);
	}

	// INFERRED: defining ~Accoutrement here emits the secondary-base adjustor thunk.

	// INFERRED: adjustor{196} thunk for a secondary base; emitted by defining the virtual ~Accoutrement out of line
	// (assumes the header declares it).

	// INFERRED: adjustor{16} thunk for a secondary base, emitted by the out-of-line ~Accoutrement.

	// INFERRED: getActiveDocDataModel (name for 004306c0 chosen from the function's behavior)
}

boost::shared_ptr<RBX::DataModel> getActiveDocDataModel()
{
	return activeDocDataModel;
}

namespace RBX
{
	void Hat::dropAll(ModelInstance* character)
	{
		Accoutrement::dropAllOthers(character, 0);
	}

	bool Accoutrement::writeUnlocked;
}

#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidStates.h"

namespace RBX
{
	namespace HUMAN
	{
		const char sFreefall[] = "Freefall";
		const char sJumping[] = "Jumping";
		const char sGettingUp[] = "GettingUp";

		// Fires FreeFalling and drops head and torso friction to zero.
		Freefall::Freefall(Humanoid* humanoid) : Base(humanoid, 300.0f, 50.0f), torsoFriction(0.0f), headFriction(0.0f)
		{
			Humanoid::event_FreeFalling.fire(humanoid, true);
			if (humanoid->getHead())
			{
				headFriction = humanoid->getHead()->getFriction();
				humanoid->getHead()->setFriction(0.0f);
			}
			if (humanoid->getTorso())
			{
				torsoFriction = humanoid->getTorso()->getFriction();
				humanoid->getTorso()->setFriction(0.0f);
			}
		}

		// Fires FreeFalling off and restores head and torso friction.
		Freefall::~Freefall()
		{
			Humanoid::event_FreeFalling.fire(getHumanoid(), false);
			if (getHumanoid()->getHead())
			{
				Humanoid* owner = getHumanoid();
				owner->getHead()->setFriction(headFriction);
			}
			if (getHumanoid()->getTorso())
			{
				Humanoid* owner = getHumanoid();
				owner->getTorso()->setFriction(torsoFriction);
			}
		}

		void Freefall::onStep(float dt, Controller* controller)
		{
			desiredYRotationalVelocity = controller->getValue(Controller::RIGHT_LEFT_INPUT) * 6.0f;
			desiredVelocity = computeWalkVelocity();
		}

		Jumping::Jumping(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.5f;
			Humanoid::event_Jumping.fire(humanoid, true);
		}

		Jumping::~Jumping()
		{
			Humanoid::event_Jumping.fire(getHumanoid(), false);
		}

		G3D::Vector3 clampAcceleration(
		    const G3D::Vector3& low, const G3D::Vector3& high, const G3D::Vector3& value)
		{
			return value.clamp(low, high);
		}

		// Pushes the body upward off the floor until it reaches jump speed, with a reaction on the floor.
		void Jumping::onComputeForce(float dt)
		{
			Flying::onComputeForce(dt);
			if (flag11)
				return;

			Body* body = getHumanoid()->getRootBody();
			if (!body)
			{
				flag11 = true;
				return;
			}
			float upwardForce = (50.0f - body->getVelocity().linear.y) * 5000.0f;
			if (upwardForce <= 0.0f)
			{
				flag11 = true;
				return;
			}
			if (!getFloorPrimitive())
				return;
			Body* floorBody = getFloorPrimitive()->getBody()->getRoot();
			dt = floorBody->getBranchMass();
			float mass = body->getBranchMass();
			dt = std::min(mass, dt) * upwardForce;
			float& force = dt;
			const float& branchForce = body->getBranchForce().y;
			if (force > branchForce)
			{
				force -= branchForce;
				G3D::Vector3 lift(0.0f, force, 0.0f);
				body->accumulateForceAtBranchCofm(lift);
				SimBody* floorSimBody = floorBody->getRootSimBody();
				lift.x = 0.0f;
				lift.y = -force;
				lift.z = 0.0f;
				if (floorSimBody)
					floorSimBody->accumulateForce(lift, floorTouchInWorld);
			}
		}

		// Turns and steers the falling body toward the desired velocity, with clamped torque and force.
		void Freefall::onComputeForce(float dt)
		{
			Balancing::onComputeForce(dt);
			Body* body = getHumanoid()->getRootBody();
			if (body)
			{
				float torqueY;
				{
					G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
					torqueY = (desiredYRotationalVelocity - body->getVelocity().rotational.y) * iBody.y * 7500.0f;
				}
				torqueY -= body->getBranchTorque().y;
				float maxTorqueY;
				{
					G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
					maxTorqueY = iBody.y * 120000.0f;
				}
				torqueY = G3D::clamp(torqueY, -maxTorqueY, maxTorqueY);
				body->accumulateTorque(G3D::Vector3(0.0f, torqueY, 0.0f));
				G3D::Vector3 accel = (desiredVelocity - body->getBranchVelocity().linear) * 1250.0f;
				G3D::Vector3 clamped = clampAcceleration(minMoveForce(), maxMoveForce(), accel);
				G3D::Vector3 force = clamped * body->getBranchMass();
				force.y = 0.0f;
				body->accumulateForceAtBranchCofm(force);
			}
		}

		GettingUp::GettingUp(Humanoid* humanoid) : Base(humanoid, 5000.0f, 300.0f)
		{
			Humanoid::event_GettingUp.fire(getHumanoid(), true);
		}

		GettingUp::~GettingUp()
		{
			Humanoid::event_GettingUp.fire(getHumanoid(), false);
		}
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sFreefall>::getName() const
	{
		return Name::declare<HUMAN::sFreefall>();
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sFlying>::getName() const
	{
		return Name::declare<HUMAN::sFlying>();
	}

	template<>
	const Name& Named<HUMAN::Flying, HUMAN::sJumping>::getName() const
	{
		return Name::declare<HUMAN::sJumping>();
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sGettingUp>::getName() const
	{
		return Name::declare<HUMAN::sGettingUp>();
	}
}
