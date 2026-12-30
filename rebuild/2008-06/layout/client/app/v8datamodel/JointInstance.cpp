// JointInstance.cpp
// JointInstance, Weld, Rotate, RotateP, RotateV, Motor, and Glue.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8tree/ServiceFind.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters.h"
#include "v8datamodel/PhysicsService.h"
#include "util/Log.h"
#include "GlobalSettingsValues.h"
#include "v8datamodel/ForceField.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Message.h"
#include "Network/Players.h"
#include "gui/GuiBuilder.h"
#include <boost/algorithm/string/trim.hpp>
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/Sparkles.h"
#include "tool/Dragger.h"
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Decal.h"
#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"
#include "CameraCommands.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/Rocket.h"
#include "v8kernel/Kernel.h"
#include "v8datamodel/JointsService.h"
#include "v8tree/InstanceAncestry.h"


namespace RBX
{
	const char sWeld[] = "Weld";

	const char sRotateP[] = "RotateP";

	const char sRotate[] = "Rotate";
}

extern const float toleranceScale;
const float toleranceScale = 0.03490658504f; // 0083f6d4, 2 degrees in radians

namespace RBX
{
	const char sJointInstance[] = "JointInstance";

	const char sMotor[] = "Motor";

	const char sRotateV[] = "RotateV";

	const char sGlue[] = "Glue";

	// reads PartInstance::showSpanningTree.
	bool JointInstance::shouldRender3dAdorn() const
	{
		return PartInstance::showSpanningTree;
	}

	PartInstance* JointInstance::getPart0() const
	{
		return part[0].lock().get();
	}

	// the same for part[1] (+0x148).
	PartInstance* JointInstance::getPart1() const
	{
		return part[1].lock().get();
	}

	bool JointInstance::askSetParent(const Instance* instance) const
	{
		return instance->getDescriptor() == Instance::classDescriptor() ||
		       instance->getDescriptor() == PartInstance::classDescriptor();
	}

	// Assembly joints draw a 20-wide line between the two part positions, green when active and red otherwise.
	void JointInstance::render3dAdorn(Adorn* adorn)
	{
		if (Joint::getJointType(joint) >= Joint::ANCHOR_JOINT)
		{
			G3D::Color3 color3;

			Primitive* prim0 = getPart0() ? getPart0()->getPrimitive() : NULL;
			Primitive* prim1 = getPart1() ? getPart1()->getPrimitive() : NULL;

			G3D::Vector3 vec0 = prim0 ? prim0->getCoordinateFrame().translation : G3D::Vector3::zero();

			G3D::Vector3 vec1 = prim1 ? prim1->getCoordinateFrame().translation : G3D::Vector3::zero();

			if (joint->getActive())
				color3 = G3D::Color3::green();
			else
				color3 = G3D::Color3::red();

			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());

			G3D::Color4 color4(color3);
			adorn->lineSegment(G3D::LineSegment::fromTwoPoints(vec0, vec1), color4, 20.0);
		}
	}

	// Wraps a physics joint, taking ownership of it and remembering the two connected parts.
	JointInstance::JointInstance(Joint* joint) : joint(joint)
	{
		joint->setJointOwner(this);

		PartInstance* part0 = PartInstance::fromPrimitive(joint->getPrimitive(0));
		PartInstance* part1 = PartInstance::fromPrimitive(joint->getPrimitive(1));

		part[0] = shared_from(part0);
		part[1] = shared_from(part1);
	}

	JointInstance::~JointInstance()
	{
		setPart(0, NULL);
		setPart(1, NULL);

		joint->setJointOwner(NULL);
		delete joint;
		joint = NULL;
	}

	void JointInstance::setPart(int i, PartInstance* value)
	{
		if (part[i].lock().get() != value)
		{
			Primitive* ptr;

			part[i] = shared_from(value);

			if (value)
				ptr = value->getPrimitive();
			else
				ptr = NULL;

			joint->setPrimitive(i, ptr);
		}
	}

	void JointInstance::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		World* oldWorld = joint->getWorld();
		World* wsWorld;

		Instance* parent = getParent();

		if (parent && parent->getDescriptor() == Instance::classDescriptor())
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(this);

			if (workspace)
				wsWorld = workspace->getWorld();
			else
				wsWorld = NULL;
		}
		else
		{
			wsWorld = Workspace::getWorldIfInWorkspace(this);
		}

		if (oldWorld != wsWorld)
		{
			if (oldWorld)
				oldWorld->removeJoint(joint);

			if (wsWorld)
				wsWorld->insertJoint(joint);
		}
	}

	static Reflection::RefPropDescriptor<JointInstance, PartInstance> prop_Part0("Part0", "Data",
	    &JointInstance::getPart0, &JointInstance::setPart0, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::RefPropDescriptor<JointInstance, PartInstance> prop_Part1("Part1", "Data",
	    &JointInstance::getPart1, &JointInstance::setPart1, Reflection::PropertyDescriptor::STANDARD);

	template<>
	const Name& NonFactoryProduct<Instance, sJointInstance>::getClassName() const
	{
		return Name::declare<sJointInstance>();
	}

	void JointInstance::setPart0(PartInstance* value)
	{
		setPart(0, value);
		raisePropertyChanged(prop_Part0);
	}

	void JointInstance::setPart1(PartInstance* value)
	{
		setPart(1, value);
		raisePropertyChanged(prop_Part1);
	}

	// Template base follows the JointInstance.h declaration (binary RTTI binds DescribedCreatable<Snap, JointInstance,
	// sSnap>).
	Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint)
	{
		setName(sWeld);
	}

	Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint())
	{
		setName(sWeld);
	}

	Snap::Snap(Joint* joint) : DescribedCreatable<Snap, JointInstance, sSnap>(joint)
	{
		setName(sSnap);
	}

	Snap::Snap() : DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint())
	{
		setName(sSnap);
	}

	const float toleranceBase = 1.0f;

	float Motor::getCurrentAngle() const { return static_cast<const MotorJoint*>(joint)->getCurrentAngle(); }
	float Motor::getDesiredAngle() const { return static_cast<MotorJoint*>(joint)->desiredAngle; }

	static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle("CurrentAngle", "Data", &Motor::getCurrentAngle,
	    &Motor::setCurrentAngle, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle("DesiredAngle", "Data", &Motor::getDesiredAngle,
	    &Motor::setDesiredAngle, Reflection::PropertyDescriptor::STANDARD);

	// Sets the motor's current angle.
	void Motor::setCurrentAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		if (value != static_cast<const MotorJoint*>(joint)->getCurrentAngle())
		{
			mj->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}

	// Sets the desired angle, ignoring changes within a small tolerance.
	void Motor::setDesiredAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		float previous = mj->desiredAngle;
		if (value != previous && !(fabs(value - previous) <= (fabs(value) + toleranceBase) * toleranceScale))
		{
			mj->desiredAngle = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}

	static Reflection::PropDescriptor<Motor, float> prop_MaxVelocity("MaxVelocity", "Data",
	    &Motor::getMaxVelocity, &Motor::setMaxVelocity, Reflection::PropertyDescriptor::STANDARD);

	Motor::Motor(Joint* joint) : DescribedCreatable<Motor, JointInstance, sMotor>(joint) {}
	float Motor::getMaxVelocity() const { return static_cast<MotorJoint*>(joint)->maxVelocity; }

	// Sets the motor's maximum velocity.
	void Motor::setMaxVelocity(float value)
	{
		if (value != getMaxVelocity())
		{
			static_cast<MotorJoint*>(joint)->maxVelocity = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}

	Glue::Glue(Joint* joint) : DescribedCreatable<Glue, JointInstance, sGlue>(joint) {}

	Glue::Glue() : DescribedCreatable<Glue, JointInstance, sGlue>(new GlueJoint()) {}

	Rotate::Rotate(Joint* joint) : DescribedCreatable<Rotate, JointInstance, sRotate>(joint) {}

	Rotate::Rotate() : DescribedCreatable<Rotate, JointInstance, sRotate>(new RotateJoint()) {}

	Motor::Motor() : DescribedCreatable<Motor, JointInstance, sMotor>(new MotorJoint())
	{
		setName(sMotor);
	}

	RotateV::RotateV(Joint* joint) : DescribedCreatable<RotateV, JointInstance, sRotateV>(joint) {}

	RotateV::RotateV() : DescribedCreatable<RotateV, JointInstance, sRotateV>(static_cast<Joint*>(new RotateVJoint()))
	{
	}

	RotateP::RotateP(Joint* joint) : DescribedCreatable<RotateP, JointInstance, sRotateP>(joint) {}

	RotateP::RotateP() : DescribedCreatable<RotateP, JointInstance, sRotateP>(static_cast<Joint*>(new RotatePJoint()))
	{
	}

	static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame>
		prop_C1("C1", "Data", &JointInstance::getC1, &JointInstance::setC1,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame>
		prop_C0("C0", "Data", &JointInstance::getC0, &JointInstance::setC0,
	    Reflection::PropertyDescriptor::STANDARD);

	void JointInstance::setC0(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(0, value);
		raisePropertyChanged(prop_C0);
	}

	void JointInstance::setC1(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(1, value);
		raisePropertyChanged(prop_C1);
	}

	const G3D::CoordinateFrame& JointInstance::getC0() const
	{
		return joint->getJointCoord(0);
	}

	const G3D::CoordinateFrame& JointInstance::getC1() const
	{
		return joint->getJointCoord(1);
	}

	// no assertion code in 2008; the owner is cast back to its JointInstance and unparented.
	void JointsService::onEvent(const World* source, AutoDestroy event)
	{
		IJointOwner* jointOwner = event.joint->getJointOwner();

		if (jointOwner)
			static_cast<JointInstance*>(jointOwner)->setParent(NULL);
	}

	// jump table on getJointType() (vtable +0x14); ANCHOR_JOINT and others fall through. The joint is read
	// once into a local (esi holds it across all six create calls; this is spilled instead).
	void JointsService::onEvent(const World* source, AutoJoin event)
	{
		Joint* joint = event.joint;
		boost::shared_ptr<JointInstance> ji;

		switch (joint->getJointType())
		{
		case Joint::SNAP_JOINT:
			ji = Creatable<Instance>::create<Snap>(joint);
			break;
		case Joint::WELD_JOINT:
			ji = Creatable<Instance>::create<Weld>(joint);
			break;
		case Joint::GLUE_JOINT:
			ji = Creatable<Instance>::create<Glue>(joint);
			break;
		case Joint::ROTATE_JOINT:
			ji = Creatable<Instance>::create<Rotate>(joint);
			break;
		case Joint::ROTATE_P_JOINT:
			ji = Creatable<Instance>::create<RotateP>(joint);
			break;
		case Joint::ROTATE_V_JOINT:
			ji = Creatable<Instance>::create<RotateV>(joint);
			break;
		}

		ji->setParent(this);
	}

	// Moves the auto-join and auto-destroy listeners to the new provider's world.
	void JointsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<World, AutoJoin>::disconnect(world, this);
		Notifier<World, AutoDestroy>::disconnect(world, this);
		world = NULL;
		if (newProvider)
		{
			Workspace* workspace = ServiceProvider::create<Workspace>(newProvider);
			if (workspace)
				world = workspace->getWorld();
		}
		Notifier<World, AutoJoin>::connect(world, this);
		Notifier<World, AutoDestroy>::connect(world, this);
	}

	// Starts drawing a newly added descendant if it is renderable.
	void JointsService::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);

		IRenderable* renderable = dynamic_cast<IRenderable*>(instance);
		if (renderable)
			onAdded(renderable);
	}

	// Stops drawing a descendant before it is removed.
	void JointsService::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		IRenderable* renderable = dynamic_cast<IRenderable*>(instance.get());
		if (renderable)
			onRemoving(renderable);

		Instance::onDescendentRemoving(instance);
	}

	// ServiceProvider find (unsplit; uses explicit name since JointsService is NonFactoryProduct<Instance,NULL>)

	bool Unlocked::unlocked(const Primitive* testMe)
	{
		return !PartInstance::fromPrimitiveConst(testMe)->getPartLocked();
	}

	FilterCharacterOcclusion::FilterCharacterOcclusion(int) {}

	// Counts only solid, mostly opaque parts.
	HitTestFilter::Result FilterCharacterOcclusion::filterResult(const Primitive* testMe) const
	{
		const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
		if (part->getCanCollide() && !(part->getTransparencyXml() > 0.95f))
			return HitTestFilter::INCLUDE_PRIM;
		return HitTestFilter::IGNORE_PRIM;
	}

	// Skips the local character when its head is hidden, otherwise stops the ray on it.
	HitTestFilter::Result PartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		if (character && head)
		{
			const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
			if (part->isDescendentOf(character.get()))
				return head->getIsTransparent() ? HitTestFilter::IGNORE_PRIM : HitTestFilter::STOP_TEST;
		}
		return HitTestFilter::INCLUDE_PRIM;
	}

	// Like the character filter, but also stops at locked parts.
	HitTestFilter::Result UnlockedPartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		HitTestFilter::Result result = PartByLocalCharacter::filterResult(testMe);
		if (result == HitTestFilter::INCLUDE_PRIM)
			result = Unlocked::unlocked(testMe) ? HitTestFilter::INCLUDE_PRIM : HitTestFilter::STOP_TEST;
		return result;
	}

	// Ignores the given model and non-colliding parts.
	HitTestFilter::Result FilterStairs::filterResult(const Primitive* testMe) const
	{
		if (model)
		{
			const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
			if (part->isDescendentOf(model.get()) || !part->getCanCollide())
				return HitTestFilter::IGNORE_PRIM;
		}
		return HitTestFilter::INCLUDE_PRIM;
	}

	PartByLocalCharacter::PartByLocalCharacter(Instance* root)
	{
		character = shared_from(Network::Players::findLocalCharacter(root));
		head = shared_from(Humanoid::getHeadFromCharacter(character.get()));
	}

	FilterStairs::FilterStairs(Instance* model)
	{
		this->model = shared_from(model);
	}
}
