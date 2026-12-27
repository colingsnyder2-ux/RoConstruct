// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "util/Object.inl"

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
	extern const char sJointInstance[];
	const char sJointInstance[] = "JointInstance"; // 0083e030

	extern const char sMotor[];
	const char sMotor[] = "Motor"; // 0083e070

	extern const char sRotateV[];
	const char sRotateV[] = "RotateV"; // 0083e068

	extern const char sGlue[];
	const char sGlue[] = "Glue"; // 0083e050

	// 005e27a0: reads PartInstance::showSpanningTree (00975f8f).
	bool JointInstance::shouldRender3dAdorn() const
	{
		return PartInstance::showSpanningTree;
	}

	// 005e2a10: locks part[0] (+0x140) through weak_ptr::lock 005cab00 and returns the raw pointer.
	PartInstance* JointInstance::getPart0() const
	{
		return part[0].lock().get();
	}

	// 005e2a70: the same for part[1] (+0x148).
	PartInstance* JointInstance::getPart1() const
	{
		return part[1].lock().get();
	}

	// 005e3790: parent must be a plain Instance (0040ad80) or a PartInstance (0059c7f0), compared through the
	// out-of-line descriptor operator== 0056fe10.
	bool JointInstance::askSetParent(const Instance* instance) const
	{
		return instance->getDescriptor() == Instance::classDescriptor() ||
		       instance->getDescriptor() == PartInstance::classDescriptor();
	}

	// 005e2af0: assembly joints (Joint::getJointType(e) >= ANCHOR_JOINT, inline in 2008) draw a 20-wide line between
	// the two part positions, green (005148e0) when active and red (005148b0, folded with Vector3::unitX) otherwise.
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

	// 005e3870
	JointInstance::JointInstance(Joint* joint) : joint(joint)
	{
		joint->setJointOwner(this);

		PartInstance* part0 = PartInstance::fromPrimitive(joint->getPrimitive(0));
		PartInstance* part1 = PartInstance::fromPrimitive(joint->getPrimitive(1));

		part[0] = shared_from(part0);
		part[1] = shared_from(part1);
	}

	// 005e2e10: setPart(0 / 1, NULL) 005e2cd0, Joint::setJointOwner(NULL) 006454a0, delete joint (slot 0), joint = NULL;
	// then ~weak_ptr[2] (005576e0), ~IRenderable 0047d410 and ~Instance 0055a540.
	JointInstance::~JointInstance()
	{
		setPart(0, NULL);
		setPart(1, NULL);

		joint->setJointOwner(NULL);
		delete joint;
		joint = NULL;
	}

	// 005e2cd0: compares the locked part (weak_ptr::lock 005cab00) with value; on a change stores shared_from(value)
	// 00618a40 and calls Joint::setPrimitive (slot 4) with the embedded Primitive (PartInstance +0x228) or NULL.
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

	// Built with the 2008 StageType values of the opt-in kernel-stages IStage (native-flags): the original
	// 005e3a80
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

// INFERRED: allocator (called with 0x120) reached through a fixed-name extern.

	// 005e49a0: vendor JointInstance.cpp default constructor.
	// INFERRED: base ctor (005e4010) is DescribedCreatable<Glue, JointInstance, sGlue>(Joint*).
}

static RBX::Reflection::RefPropDescriptor<RBX::JointInstance, RBX::PartInstance> prop_Part0("Part0", "Data",
    &RBX::JointInstance::getPart0, &RBX::JointInstance::setPart0, RBX::Reflection::PropertyDescriptor::STANDARD);
static RBX::Reflection::RefPropDescriptor<RBX::JointInstance, RBX::PartInstance> prop_Part1("Part1", "Data",
    &RBX::JointInstance::getPart1, &RBX::JointInstance::setPart1, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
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

	// Template base follows the JointInstance.h declaration (binary RTTI binds DescribedCreatable<Snap, JointInstance, sSnap>).
	Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint)
	{
		setName(sWeld);
	} // 005e4710

	Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint())
	{
		setName(sWeld);
	} // 005e4810

	Snap::Snap(Joint* joint) : DescribedCreatable<Snap, JointInstance, sSnap>(joint)
	{
		setName(sSnap);
	}

	Snap::Snap() : DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint())
	{
		setName(sSnap);
	}
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Glue, RBX::JointInstance,
    RBX::sGlue>::Creator::create() const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Weld, RBX::JointInstance,
    RBX::sWeld>::Creator::create() const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Snap, RBX::JointInstance,
    RBX::sSnap>::Creator::create() const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Rotate, RBX::JointInstance,
    RBX::sRotate>::Creator::create() const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RotateV, RBX::JointInstance,
    RBX::sRotateV>::Creator::create() const;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RotateP, RBX::JointInstance,
    RBX::sRotateP>::Creator::create() const;

const float toleranceBase = 1.0f;

namespace RBX
{
	float Motor::getCurrentAngle() const { return static_cast<const MotorJoint*>(joint)->getCurrentAngle(); }
	float Motor::getDesiredAngle() const { return static_cast<MotorJoint*>(joint)->desiredAngle; }

	static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle("CurrentAngle", "Data", &Motor::getCurrentAngle,
	    &Motor::setCurrentAngle, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle("DesiredAngle", "Data", &Motor::getDesiredAngle,
	    &Motor::setDesiredAngle, Reflection::PropertyDescriptor::STANDARD);

	void Motor::setCurrentAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		if (value != static_cast<const MotorJoint*>(joint)->getCurrentAngle())
		{
			mj->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}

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
}

static RBX::Reflection::PropDescriptor<RBX::Motor, float> prop_MaxVelocity("MaxVelocity", "Data",
    &RBX::Motor::getMaxVelocity, &RBX::Motor::setMaxVelocity, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	Motor::Motor(Joint* joint) : DescribedCreatable<Motor, JointInstance, sMotor>(joint) {}
	float Motor::getMaxVelocity() const { return static_cast<MotorJoint*>(joint)->maxVelocity; }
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
}

static RBX::Reflection::PropDescriptor<RBX::JointInstance, G3D::CoordinateFrame> prop_C1(
    "C1", "Data", &RBX::JointInstance::getC1, &RBX::JointInstance::setC1, RBX::Reflection::PropertyDescriptor::STANDARD);
static RBX::Reflection::PropDescriptor<RBX::JointInstance, G3D::CoordinateFrame> prop_C0(
    "C0", "Data", &RBX::JointInstance::getC0, &RBX::JointInstance::setC0, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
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

	template RBX::DescribedCreatable<class RBX::Snap, class RBX::JointInstance, RBX::sSnap>::DescribedCreatable(Joint*);
}
