// Humanoid.cpp
// Humanoid character: health, movement, limbs, joints, state stepping, nameplates and camera fading.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/Humanoid2008.h"
#include "AppDraw/DrawAdorn.h"
#include "Network/Players.h" // findLocalCharacter 0049aca0 (getLocalHumanoidFromContext 005d9bb0)
#include "v8datamodel/Workspace.h"    // native (read only): getWorldIfInWorkspace 005a3390, findWorkspace 005a3380
#include "v8datamodel/Teams.h" // native (read only): getTeamColorForHumanoid 005d6180
#include "util/Color.h"        // Color::lightGreen 005d7560
#include "reflection/reflection.inl"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/JointInstance.h"
#include "humanoid/HumanoidStates1.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/Selection.h" // FilteredSelection<PartInstance> (getIgnorePrims 005db9e0)

namespace RBX
{
	char sHumanoid[] = "Humanoid"; // 009537e8 (.data; doDeclare 0048a2c0, classDescriptor 005c0860)

	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint;     // 0097a4cc
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection;   // 0097a4e8
	extern Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity; // 0097a2d8
	extern Reflection::PropDescriptor<Humanoid, bool> propJump;                    // 0097a26c
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint;     // 0097a4b0
	extern Reflection::PropDescriptor<Humanoid, bool> propSit;                     // 0097a3ec
	extern Reflection::PropDescriptor<Humanoid, bool> propStrafe;                  // 0097a5c0
	extern Reflection::PropDescriptor<Humanoid, float> propHealth;                 // defined in Humanoid2008
	extern Reflection::PropDescriptor<Humanoid, float> propMaxHealth;              // defined in Humanoid2008

	static Reflection::BoundFuncDesc<Humanoid, void(float), 1> func_TakeDamage(&Humanoid::takeDamage, "TakeDamage",
	    "amount",
	    Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a288
	extern Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2>
	    func_MoveTo; // 0097a408

	Humanoid::Humanoid()
	    : health(100.0f),
	      maxHealth(100.0f),
	      walkMode(DIRECTION_MOVE),
	      walkTimer(0),
	      walkRotationalVelocity(0.0f),
	      jump(false),
	      imDead(false),
	      hadHeadJoint(false),
	      sit(false),
	      strafe(false),
	      world(NULL)
	{
		setName("Humanoid");
	}

	Humanoid::~Humanoid() {}

	bool Humanoid::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const ModelInstance*>(instance) != NULL;
	}

	// Returns the model that is the humanoid's parent, or null.
	ModelInstance* Humanoid::getCharacterFromHumanoid(Humanoid* humanoid)
	{
		if (humanoid)
		{
			if (ModelInstance* character = dynamic_cast<ModelInstance*>(humanoid->getParent()))
				return character;
		}

		return NULL;
	}

	PartInstance* Humanoid::getTorsoSlow() const
	{
		return dynamic_cast<PartInstance*>(getParent()->findFirstChildByName("Torso"));
	}

	// Returns the humanoid inside a model, or null if the object is not a character.
	Humanoid* Humanoid::modelIsCharacter(const Instance* testModel)
	{
		if (testModel)
		{
			if (const ModelInstance* model = dynamic_cast<const ModelInstance*>(testModel))
				return model->findModifierOfType<Humanoid>();
		}

		return NULL;
	}

	Humanoid* Humanoid::getLocalHumanoidFromContext(const Instance* context)
	{
		return modelIsCharacter(Network::Players::findLocalCharacter(context));
	}

	// Adds or removes the humanoid from the world kernel when it enters or leaves the workspace.
	void Humanoid::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);
		World* worldInWorkspace = Workspace::getWorldIfInWorkspace(this);
		if (worldInWorkspace != world)
		{
			if (world)
				world->getKernel().removeConnector2ndPass(this);
			world = worldInWorkspace;
			if (world)
			{
				currentState.reset(HUMAN::HumanoidState::createDefault(this));
				world->getKernel().insertConnector2ndPass(this);
				onLocalHumanoidEnteringWorkspace();
			}
		}
	}

	// Points a custom camera at the local player's humanoid when it enters the workspace.
	void Humanoid::onLocalHumanoidEnteringWorkspace()
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (this == modelIsCharacter(Network::Players::findLocalCharacter(this)))
		{
			if (workspace->getCamera()->getCameraType() == Camera::CUSTOM_CAMERA &&
			    workspace->getCamera()->getCameraSubject() != this)
				workspace->getCamera()->setCameraSubject(this);
		}
	}

	// Draws the name and health overlay above every character except the local one.
	void Humanoid::render2d(Adorn* adorn)
	{
		if (this != modelIsCharacter(Network::Players::findLocalCharacter(this)))
		{
			Workspace* workspace = Workspace::findWorkspace(this);
			if (workspace)
				renderMultiplayer(adorn, workspace->getGCamera());
		}
	}

	G3D::CoordinateFrame Humanoid::getTopOfHead() const
	{
		return G3D::CoordinateFrame(G3D::Vector3(0.0f, 0.5f, 0.0f));
	}

	// Returns the fixed offset and orientation of a held tool relative to the right arm.
	G3D::CoordinateFrame Humanoid::getRightArmGrip() const
	{
		G3D::CoordinateFrame cframe;
		cframe.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		cframe.translation = G3D::Vector3(0.0f, -1.0f, 0.0f);

		return cframe;
	}

	PartInstance* Humanoid::findRightArm() const
	{
		return static_cast<PartInstance*>(getParent() ? getParent()->findFirstChildByName("Right Arm") : NULL);
	}

	void Humanoid::renderWaypoint(Adorn* adorn, const G3D::Vector3& waypoint)
	{
		DrawAdorn::cylinder(adorn, G3D::CoordinateFrame(waypoint), 1, 0.2f, 1.0f, G3D::Color3::green());
	}

	void Humanoid::computeForce(const float dt, bool throttling)
	{
		if (world)
			currentState->onComputeForce(dt);
	}

	inline G3D::Vector3 Humanoid::getIntendedMovementVector()
	{
		return getIntendedMovementVector(false);
	}

	G3D::Vector3 Humanoid::updateWalkDirection()
	{
		return getIntendedMovementVector(true);
	}

	float Humanoid::getIntendedRotationAboutYAxis()
	{
		return currentState.get() ? currentState->getIntendedRotationAboutYAxis() : 0.0f;
	}

	// Resets state and moves the step listener from the old run service to the new one.
	void Humanoid::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
		{
			currentState.reset();
			Listener<RunService, Stepped>* listener = this;
			if (RunService* runService = oldProvider->create<RunService>())
				runService->Notifier<RunService, Stepped>::removeListener(listener);
		}

		if (newProvider)
		{
			Listener<RunService, Stepped>* listener = this;
			if (RunService* runService = newProvider->create<RunService>())
				runService->Notifier<RunService, Stepped>::addListener(listener);
		}
	}

	// Clamps and stores health, firing Died the first time it reaches zero.
	void Humanoid::setHealth(float value)
	{
		float clamped = G3D::clamp(value, 0.0f, maxHealth);
		if (health != clamped)
		{
			health = clamped;
			raisePropertyChanged(propHealth);
			if (health == 0.0f && !imDead)
			{
				imDead = true;
				event_Died.fire(this);
			}
		}
	}

	// Sets maximum health and notifies if it changed.
	void Humanoid::setMaxHealth(float value)
	{
		if (maxHealth != value)
		{
			maxHealth = value;
			raisePropertyChanged(propMaxHealth);
		}
	}

	// Stores the walk direction flattened to the ground plane and normalised.
	void Humanoid::setWalkDirection(const G3D::Vector3& value)
	{
		if (walkDirection != value)
		{
			if (value == G3D::Vector3::zero())
			{
				walkDirection = value;
			}
			else
			{
				walkDirection = G3D::Vector3(value.x, 0.0f, value.z).direction();
				walkMode = DIRECTION_MOVE;
			}

			raisePropertyChanged(propWalkDirection);
		}
	}

	// Sets the walk target point and switches to point or click-to-move walking.
	void Humanoid::setWalkToPoint(const G3D::Vector3& value)
	{
		if (walkToPoint != value)
		{
			walkToPoint = value;
			raisePropertyChanged(propWalkToPoint);
		}

		walkMode = (walkMode == HAS_PART) ? CLICK_TO_MOVE : HAS_POINT;
		walkTimer = (walkMode == CLICK_TO_MOVE) ? 240 : 0;
	}

	// Sets whether the character strafes, notifying on change.
	void Humanoid::setStrafe(bool value)
	{
		if (strafe != value)
		{
			strafe = value;
			raisePropertyChanged(propStrafe);
		}
	}

	// Sets the jump request flag, notifying on change.
	void Humanoid::setJump(bool value)
	{
		if (jump != value)
		{
			jump = value;
			raisePropertyChanged(propJump);
		}
	}

	// Sets the sit flag, notifying on change.
	void Humanoid::setSit(bool value)
	{
		if (sit != value)
		{
			sit = value;
			raisePropertyChanged(propSit);
		}
	}

// INFERRED: 0x0069fd0e is an import thunk into rgmain.dll; Ogre::Renderable is a minimal declaration.

	inline RBX::Primitive* Humanoid::getTorsoPrimitive() const
	{
		PartInstance* part = getTorso();
		return part ? part->getPrimitive() : 0;
	}

	// Returns the direction the character wants to move from its walk direction or walk target.
	G3D::Vector3 Humanoid::getIntendedMovementVector(bool setWalkMode)
	{
		G3D::Vector3 result = G3D::Vector3::zero();

		if (walkMode == DIRECTION_MOVE)
		{
			result = walkDirection;
		}
		else if (walkMode == CLICK_TO_MOVE)
		{
			PartInstance* torso = getTorso();
			G3D::Vector3 worldPosition;

			if (torso && hasWalkToPoint(worldPosition))
			{
				G3D::Vector3 delta = worldPosition - torso->getCoordinateFrame().translation;
				worldPosition.x = delta.x;
				worldPosition.y = delta.y + 3.0f;
				worldPosition.z = delta.z;
				float distance = (worldPosition.z * worldPosition.z + worldPosition.x * worldPosition.x) +
				                 worldPosition.y * worldPosition.y;
				worldPosition.y = 0.0f; // 005d9a50 stores y = 0 before the single sqrtf compare
				if (sqrtf(distance) < 2.0f)
				{
					if (setWalkMode)
						walkMode = DIRECTION_MOVE;

					result = G3D::Vector3::zero();
				}
				else
				{
					result = worldPosition.unit();
				}
			}
		}

		return result;
	}

	// 005d7990
	PartInstance* Humanoid::getLocalHeadFromContext(const Instance* context)
	{
		return getHeadFromCharacter(Network::Players::findLocalCharacter(context));
	}

// 00644420

	// Template members the shared headers only declare.

	// Declared but not defined in reflection/reflection.h.

	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint("WalkToPoint", "Control",
	    &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4cc
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection("WalkDirection", "Control",
	    &Humanoid::getWalkDirection, &Humanoid::setWalkDirection,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4e8
	Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity("WalkRotationalVelocity", "Control",
	    &Humanoid::getWalkRotationalVelocity, &Humanoid::setWalkRotationalVelocity,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a2d8
	Reflection::PropDescriptor<Humanoid, bool> propJump("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a26c
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint("TargetPoint", "Control",
	    &Humanoid::getTargetPoint, &Humanoid::setTargetPoint,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4b0
	Reflection::PropDescriptor<Humanoid, bool> propSit(
	    "Sit", "Control", &Humanoid::getSit, &Humanoid::setSit, Reflection::PropertyDescriptor::STREAMING); // 0097a3ec
	Reflection::PropDescriptor<Humanoid, bool> propStrafe("Strafe", "Control", &Humanoid::getStrafe,
	    &Humanoid::setStrafe, Reflection::PropertyDescriptor::STREAMING); // 0097a5c0
	Reflection::PropDescriptor<Humanoid, float> propHealth("Health", "Game", &Humanoid::getHealth, &Humanoid::setHealth,
	    Reflection::PropertyDescriptor::STANDARD); // 0097a460
	Reflection::PropDescriptor<Humanoid, float> propMaxHealth("MaxHealth", "Game", &Humanoid::getMaxHealth,
	    &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD); // 0097a3d0

	Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo(
	    &Humanoid::moveTo2, "MoveTo", "location", "part",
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

	// Projects the head position to screen and draws the name and health bar when near and visible.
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

	namespace HUMAN
	{
		const int HumanoidState::transitionTable[][18] = {
		    {11, 13, 13, 13, 10, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 1, 13, 1},
		    {11, 13, 13, 13, 10, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 2},
		    {11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 3, 13, 13, 13, 3, 3, 13, 3},
		    {11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 13, 5, 13, 13, 13, 13, 13, 4},
		    {11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 13, 6, 13, 13, 13, 13, 13, 5},
		    {11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 6, 13, 6},
		    {11, 2, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 7, 13, 7},
		    {11, 2, 8, 13, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 8},
		    {11, 2, 13, 6, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 9},
		    {11, 2, 13, 13, 10, 13, 0, 13, 13, 6, 9, 9, 13, 13, 13, 13, 13, 10},
		    {11, 2, 13, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 11}};
	}

	float (Humanoid::* const forceGetMaxHealth)() const = &Humanoid::getMaxHealth;
}

namespace
{
	struct AddPrimitive
	{
		std::vector<RBX::Primitive*>* out;

		void operator()(boost::shared_ptr<RBX::Instance> child) const
		{
			if (RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(child.get()))
				out->push_back(part->getPrimitive());
		}
	};
}

namespace RBX
{
	// Collects the physics primitives of every part in the character model.
	void Humanoid::getPrimitives(std::vector<Primitive*>& primitives)
	{
		if (this)
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(getParent()))
			{
				AddPrimitive visitor = {&primitives};
				model->visitChildren(visitor);
			}
	}

	Reflection::RefPropDescriptor<Humanoid, PartInstance> propTorso(
	    "Torso", "Data", &Humanoid::getTorso, &Humanoid::setTorso, Reflection::PropertyDescriptor::UI); // 0097a538
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propLeftLeg("LeftLeg", "Data", &Humanoid::getLeftLeg,
	    &Humanoid::setLeftLeg, Reflection::PropertyDescriptor::UI); // 0097a3b0
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propRightLeg("RightLeg", "Data", &Humanoid::getRightLeg,
	    &Humanoid::setRightLeg, Reflection::PropertyDescriptor::UI); // 0097a5dc
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propWalkToPart("WalkToPart", "Control",
	    &Humanoid::getWalkToPart, &Humanoid::setWalkToPart,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a328

	// Returns the Head part, finding and caching it on first use.
	PartInstance* Humanoid::getHead() const
	{
		if (!head && getParent())
			head = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Head"));

		return head.get();
	}

	// Returns the Torso part, finding and caching it on first use.
	PartInstance* Humanoid::getTorso() const
	{
		if (!torso && getParent())
			torso = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Torso"));

		return torso.get();
	}

	// Returns the Left Leg part, finding and caching it on first use.
	PartInstance* Humanoid::getLeftLeg() const
	{
		if (!leftLeg && getParent())
			leftLeg = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Leg"));

		return leftLeg.get();
	}

	// Returns the Right Leg part, finding and caching it on first use.
	PartInstance* Humanoid::getRightLeg() const
	{
		if (!rightLeg && getParent())
			rightLeg = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Leg"));

		return rightLeg.get();
	}

	// Returns the Left Arm part, finding and caching it on first use.
	PartInstance* Humanoid::getLeftArm() const
	{
		if (!leftArm && getParent())
			leftArm = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Arm"));

		return leftArm.get();
	}

	// Returns the Right Arm part, finding and caching it on first use.
	PartInstance* Humanoid::getRightArm() const
	{
		if (!rightArm && getParent())
			rightArm = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Arm"));

		return rightArm.get();
	}

	void Humanoid::takeDamage(float amount)
	{
		if (getTorso() && !ForceField::isProtected(getTorso()))
			setHealth(health - amount);
	}

	// Sets the part to walk toward and switches to part-following walk mode.
	void Humanoid::setWalkToPart(PartInstance* value)
	{
		if (walkToPart.get() != value)
		{
			walkToPart = shared_from(value);
			raisePropertyChanged(propWalkToPart);
		}

		walkMode = (walkMode == HAS_POINT) ? CLICK_TO_MOVE : HAS_PART;
		walkTimer = (walkMode == CLICK_TO_MOVE) ? 240 : 0;
	}

	// Sets the left leg part and notifies on change.
	void Humanoid::setLeftLeg(PartInstance* value)
	{
		if (leftLeg.get() != value)
		{
			leftLeg = shared_from(value);
			raisePropertyChanged(propLeftLeg);
		}
	}

	// Sets the right leg part and notifies on change.
	void Humanoid::setRightLeg(PartInstance* value)
	{
		if (rightLeg.get() != value)
		{
			rightLeg = shared_from(value);
			raisePropertyChanged(propRightLeg);
		}
	}

	// Sets the torso part and notifies on change.
	void Humanoid::setTorso(PartInstance* value)
	{
		if (torso.get() != value)
		{
			torso = shared_from(value);
			raisePropertyChanged(propTorso);
		}
	}

	ContactManager* Humanoid::getContactManager()
	{
		return world ? &world->getContactManager() : NULL;
	}

	// Script entry for MoveTo that requires the given instance to be a Part.
	void Humanoid::moveTo2(G3D::Vector3 worldPosition, boost::shared_ptr<Instance> part)
	{
		PartInstance* p = dynamic_cast<PartInstance*>(part.get());
		if (!p)
			throw std::runtime_error("Argument error: A Part is required");

		moveTo(worldPosition, p);
	}

	const G3D::CoordinateFrame Humanoid::getLocation() const
	{
		return getHead() ? getHead()->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	// Walks to a world position, stored relative to a part so it follows that part.
	void Humanoid::moveTo(const G3D::Vector3& worldPosition, PartInstance* part)
	{
		if (part)
		{
			G3D::Vector3 local = part->getCoordinateFrame().pointToObjectSpace(worldPosition);

			walkToPoint = local + G3D::Vector3::unitX();
			walkToPart.reset();
			setWalkToPart(part);
			setWalkToPoint(local);
		}
	}

	// Updates the aim point, ignoring changes too small for its distance from the torso.
	void Humanoid::setTargetPoint(const G3D::Vector3& value)
	{
		float tolerance = 1.0f;
		if (getTorso())
		{
			float distance = Math::taxiCabMagnitude(getTorso()->getCoordinateFrame().translation - value);
			tolerance = std::max(2.0f, distance) * 0.01f;
		}

		if (Math::taxiCabMagnitude(value - targetPoint) > tolerance)
		{
			targetPoint = value;
			raisePropertyChanged(propTargetPoint);
		}
	}

	// Gives the walk target in world space if the target part is still in the workspace.
	bool Humanoid::hasWalkToPoint(G3D::Vector3& worldPosition) const
	{
		if (walkToPart && Workspace::findWorkspace(this) && Workspace::contextInWorkspace(walkToPart.get()))
		{
			worldPosition = walkToPart->getCoordinateFrame().pointToWorldSpace(walkToPoint);
			return true;
		}
		else
		{
			return false;
		}
	}

	PartInstance* Humanoid::getHeadFromCharacter(const ModelInstance* character)
	{
		return character ? dynamic_cast<PartInstance*>(character->findFirstChildByName("Head")) : NULL;
	}

	JointInstance* Humanoid::findRightShoulder() const
	{
		PartInstance* torso = getTorso();
		return torso ? rbx_static_cast<JointInstance*>(torso->findFirstChildByName("Right Shoulder")) : NULL;
	}

	// Creates a motor joint for animated limbs, otherwise a snap joint.
	boost::shared_ptr<JointInstance> newJoint(bool animated)
	{
		if (animated)
		{
			boost::shared_ptr<Motor> m = Creatable<Instance>::create<Motor>();
			m->setMaxVelocity(0.1f);
			return m;
		}
		else
		{
			boost::shared_ptr<Snap> s = Creatable<Instance>::create<Snap>();
			return s;
		}
	}

	// ModelInstance) while this header declares it out of line: the inline test below copies that body (INFERRED).
	void Humanoid::buildJoints()
	{
		ModelInstance* character = this ? dynamic_cast<ModelInstance*>(getParent()) : NULL;
		if (!character)
			return;

		PartInstance* head = getHead();
		PartInstance* torso = getTorso();
		PartInstance* rightArm = getRightArm();
		PartInstance* leftArm = getLeftArm();
		PartInstance* rightLeg = getRightLeg();
		PartInstance* leftLeg = getLeftLeg();

		if (!torso)
			return;

		boost::shared_ptr<JointInstance> rightShoulder = newJoint(true);
		boost::shared_ptr<JointInstance> leftShoulder = newJoint(true);
		boost::shared_ptr<JointInstance> rightHip = newJoint(true);
		boost::shared_ptr<JointInstance> leftHip = newJoint(true);
		boost::shared_ptr<JointInstance> neck = newJoint(false);

		rightShoulder->setName("Right Shoulder");
		leftShoulder->setName("Left Shoulder");
		rightHip->setName("Right Hip");
		leftHip->setName("Left Hip");
		neck->setName("Neck");

		rightShoulder->setPart0(torso);
		leftShoulder->setPart0(torso);
		rightHip->setPart0(torso);
		leftHip->setPart0(torso);
		neck->setPart0(torso);

		rightShoulder->setPart1(rightArm);
		leftShoulder->setPart1(leftArm);
		rightHip->setPart1(rightLeg);
		leftHip->setPart1(leftLeg);
		neck->setPart1(head);

		G3D::Matrix3 xPos = normalIdToMatrix3(NORM_X);
		G3D::Matrix3 xNeg = normalIdToMatrix3(NORM_X_NEG);
		G3D::Matrix3 yPos = normalIdToMatrix3(NORM_Y);

		G3D::CoordinateFrame rightShoulderP(xPos, G3D::Vector3(1.0f, 0.5f, 0.0f));
		G3D::CoordinateFrame leftShoulderP(xNeg, G3D::Vector3(-1.0f, 0.5f, 0.0f));
		G3D::CoordinateFrame rightHipP(xPos, G3D::Vector3(1.0f, -1.0f, 0.0f));
		G3D::CoordinateFrame leftHipP(xNeg, G3D::Vector3(-1.0f, -1.0f, 0.0f));
		G3D::CoordinateFrame neckP(yPos, G3D::Vector3(0.0f, 1.0f, 0.0f));

		G3D::CoordinateFrame rightArmP(xPos, G3D::Vector3(-0.5f, 0.5f, 0.0f));
		G3D::CoordinateFrame leftArmP(xNeg, G3D::Vector3(0.5f, 0.5f, 0.0f));
		G3D::CoordinateFrame rightLegP(xPos, G3D::Vector3(0.5f, 1.0f, 0.0f));
		G3D::CoordinateFrame leftLegP(xNeg, G3D::Vector3(-0.5f, 1.0f, 0.0f));
		G3D::CoordinateFrame headP(yPos, G3D::Vector3(0.0f, -0.5f, 0.0f));

		rightShoulder->setC0(rightShoulderP);
		leftShoulder->setC0(leftShoulderP);
		rightHip->setC0(rightHipP);
		leftHip->setC0(leftHipP);
		neck->setC0(neckP);

		rightShoulder->setC1(rightArmP);
		leftShoulder->setC1(leftArmP);
		rightHip->setC1(rightLegP);
		leftHip->setC1(leftLegP);
		neck->setC1(headP);

		rightShoulder->setParent(torso);
		leftShoulder->setParent(torso);
		rightHip->setParent(torso);
		leftHip->setParent(torso);
		neck->setParent(torso);
	}

	namespace HUMAN
	{
		Balancing::Balancing(Humanoid* humanoid, float kP, float kD) : HumanoidState(humanoid), kP(kP), kD(kD) {}

		const char sRunning[] = "Running";
		const char sLanded[] = "Landed";
		const char sClimbing[] = "Climbing";

		Running::Running(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.25f;
		}

		Landed::Landed(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.45f;
		}

		Climbing::Climbing(Humanoid* humanoid) : Base(humanoid) {}
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sRunning>::getName() const
	{
		return Name::declare<HUMAN::sRunning>();
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sLanded>::getName() const
	{
		return Name::declare<HUMAN::sLanded>();
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sClimbing>::getName() const
	{
		return Name::declare<HUMAN::sClimbing>();
	}

	namespace HUMAN
	{
		// Updates running physics and fires Running with the speed when it settles.
		void Running::onStep(float dt, Controller* controller)
		{
			RunningBase::onStep(dt, controller);
			if (onFloorStep())
				value0c = 0.25f;
			if (speedSettled())
				Humanoid::event_Running.fire(getHumanoid(), desiredVelocity.length());
		}

		// Updates climbing physics and fires Climbing with the speed when it settles.
		void Climbing::onStep(float dt, Controller* controller)
		{
			RunningBase::onStep(dt, controller);
			if (speedSettled())
				Humanoid::event_Climbing.fire(getHumanoid(), desiredVelocity.length());
		}
	}

	// 0045c600 (INFERRED name)
	void setCharacterRenderImportance(Instance* instance);

	// Draws the click-to-move destination marker for the local player's humanoid.
	void Humanoid::render3dAdorn(Adorn* adorn)
	{
		if (walkMode == CLICK_TO_MOVE)
		{
			const Instance* localCharacter = Network::Players::findLocalCharacter(this);
			const ModelInstance* model = localCharacter ? dynamic_cast<const ModelInstance*>(localCharacter) : NULL;
			Humanoid* localHumanoid = model ? model->findModifierOfType<Humanoid>() : NULL;

			if (this == localHumanoid && Workspace::findWorkspace(this))
			{
				G3D::Vector3 worldPosition;
				if (hasWalkToPoint(worldPosition))
				{
					PartInstance* head = getHead();
					if (head && head->getAlphaModifier() != 0.0f)
						renderWaypoint(adorn, worldPosition);
				}

				if (ModelInstance* character = getCharacterFromHumanoid(this))
					character->for_eachChild(&setCharacterRenderImportance);
			}
		}

		if (currentState.get())
			currentState->render3dAdorn(adorn);
	}

	// Returns the root body of the torso for index zero, otherwise null.
	Body* Humanoid::getBody(int i)
	{
		if (i == 0)
		{
			PartInstance* part = getTorso();
			Body* body = part ? part->getPrimitive()->getBody() : NULL;
			if (body)
				return (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10));
		}

		return NULL;
	}

	Primitive* Humanoid::getLeftLegPrimitive() const
	{
		PartInstance* part = getLeftLeg();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getRightLegPrimitive() const
	{
		PartInstance* part = getRightLeg();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getHeadPrimitive() const
	{
		PartInstance* part = getHead();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getLeftArmPrimitive() const
	{
		PartInstance* part = getLeftArm();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getRightArmPrimitive() const
	{
		PartInstance* part = getRightArm();
		return part ? part->getPrimitive() : NULL;
	}

	Body* Humanoid::getTorsoBody()
	{
		PartInstance* part = getTorso();
		return part ? part->getPrimitive()->getBody() : NULL;
	}

	Body* Humanoid::getRootBody()
	{
		Body* body = getTorsoBody();
		return body ? (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10)) : NULL;
	}

	// Returns the compass heading the torso faces, or zero without a torso.
	float Humanoid::getTorsoHeading() const
	{
		if (Primitive* primitive = getTorsoPrimitive())
		{
			return Math::getHeading(primitive->getCoordinateFrame().lookVector());
		}
		else
		{
			return 0.0f;
		}
	}

	// Kills the humanoid if the head is no longer jointed to the torso.
	void Humanoid::checkForJointDeath()
	{
		if (Primitive* headPrimitive = getHeadPrimitive())
		{
			if (Primitive* torsoPrimitive = getTorsoPrimitive())
			{
				for (Joint* current = headPrimitive->getFirstJoint(); current != NULL;
				    current = headPrimitive->getNextJoint(current))
				{
					if (current->otherPrimitive(headPrimitive) == torsoPrimitive)
					{
						hadHeadJoint = true;
						return;
					}
				}
			}
		}

		if (hadHeadJoint)
		{
			setHealth(0.0f);
		}
	}

	// Per step: advances the state machine, checks joint death and runs down the walk timer.
	void Humanoid::onEvent(const RunService* source, Stepped event)
	{
		if (world)
		{
			if (ModelInstance* character = dynamic_cast<ModelInstance*>(getParent()))
				HUMAN::HumanoidState::stepState(currentState, event.step, character->getTopPVController());

			if (getTorsoPrimitive())
				getTorsoPrimitive()->setCanCollide(false);

			checkForJointDeath();

			if (walkTimer > 0)
			{
				if (--walkTimer == 0)
					walkMode = DIRECTION_MOVE;
			}
		}
	}

	void collectAllDescendantCharacterPrims(boost::shared_ptr<Instance> descendent, std::vector<Primitive*>& primitives)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(descendent.get()))
			primitives.push_back(part->getPrimitive());
	}

	// Fades the character's parts, except tools, as the camera gets close.
	void Humanoid::tellCameraNear(float distance)
	{
		std::vector<Primitive*> primitives;
		Humanoid* humanoid = this;
		ModelInstance* character = NULL;
		if (humanoid)
			character = dynamic_cast<ModelInstance*>(humanoid->getParent());
		if (character)
			character->visitDescendents(boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives)));

		float alphaModifier = 1.0f;
		if (distance < 3.0f)
		{
			alphaModifier = 0.0f;
		}
		else if (distance < 6.0f)
		{
			alphaModifier = 0.5f;
		}

		for (size_t i = 0; i < primitives.size(); i++)
		{
			PartInstance* part = PartInstance::fromPrimitive(primitives[i]);

			if (!dynamic_cast<Tool*>(part->getParent()))
				part->setAlphaModifier(alphaModifier);
		}
	}

	// Adds the character's parts and selected parts to a hit-test ignore list.
	void Humanoid::getIgnorePrims(std::vector<const Primitive*>& ignore)
	{
		Humanoid* humanoid = this;
		ModelInstance* character = NULL;
		if (humanoid)
			character = dynamic_cast<ModelInstance*>(humanoid->getParent());
		if (character)
			character->visitDescendents(
			    boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref((std::vector<Primitive*>&)ignore)));

		if (FilteredSelection<PartInstance>* selection =
		        ServiceProvider::create<FilteredSelection<PartInstance> >(this))
		{
			const std::vector<PartInstance*>& parts = selection->items();
			for (std::vector<PartInstance*>::const_iterator it = parts.begin(); it != parts.end(); ++it)
				ignore.push_back((*it)->getPrimitive());
		}
	}

	// Turns the character toward the camera heading by setting its rotational walk velocity.
	void Humanoid::cameraSetWalkOrientation(float rad, bool noAdjust)
	{
		if (noAdjust)
		{
			setWalkRotationalVelocity(0.0f);
		}
		else
		{
			PartInstance* torso = getTorso();
			Body* body = (torso) ? torso->getPrimitive()->getBody() : NULL;

			if (body)
			{
				if (Body* root = (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10)))
				{
					G3D::Vector3 look = (root->getPV(), *reinterpret_cast<const PV*>(reinterpret_cast<const char*>(root) + 0x94)).position.lookVector();
					look.y = 0.0f;

					look.unitize();

					float lookAng = Math::radWrap(Math::angleToE0(G3D::Vector2(look.z, look.x)));
					float value = Math::radWrap(Math::radWrap(rad) - lookAng);

					if (fabs(value) < 0.1f)
						value = 0.0f;

					setWalkRotationalVelocity(value);
				}
			}
		}
	}
}
