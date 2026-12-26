// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#undef _RELEASEASSERT
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "leaves2008/Log2008.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "reflection/Metadata.h"
#include "v8world/SnapJoint.h"
#include "v8world/WeldJoint.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/ScriptMouseCommand.h"

namespace RBX
{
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
}

// INFERRED: allocator (called with 0x120) reached through a fixed-name extern.

namespace RBX
{
	// INFERRED: Joints2008.h redefines RBX::Joint, so it is not included. GlueJoint is declared
	// locally with its real constructor symbol (??0GlueJoint@RBX@@QAE@XZ, 00646b60), left external.
	// The constructor is a real C++ function that may throw, so `new GlueJoint()` gets the
	// state -1 -> 0 -> -1 EH frame seen in the original.
	class GlueJoint
	{
	public:
		GlueJoint();

		static void* operator new(size_t) { return ::operator new(0x120); }

		static void operator delete(void*) {}
	};

	// 005e49a0: vendor JointInstance.cpp default constructor.
	// INFERRED: base ctor (005e4010) is DescribedCreatable<Glue, JointInstance, sGlue>(Joint*).
}

static RBX::Reflection::RefPropDescriptor<RBX::AutoJoint, RBX::PartInstance> prop_Part0("Part0", "Data",
    &RBX::AutoJoint::getPart0, &RBX::AutoJoint::setPart0, RBX::Reflection::PropertyDescriptor::STANDARD);
static RBX::Reflection::RefPropDescriptor<RBX::AutoJoint, RBX::PartInstance> prop_Part1("Part1", "Data",
    &RBX::AutoJoint::getPart1, &RBX::AutoJoint::setPart1, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	void AutoJoint::setPart0(PartInstance* value)
	{
		setPart(0, value);
		raisePropertyChanged(prop_Part0);
	}

	void AutoJoint::setPart1(PartInstance* value)
	{
		setPart(1, value);
		raisePropertyChanged(prop_Part1);
	}
}

struct AggregateChunkTail
{
	char padding0[0x24];
	void* allocation;
	char padding1[8];
	void* begin;
	void* end;
	void* capacity;

	void finish();
	void sub_004b15e0();
};

void AggregateChunkTail::sub_004b15e0()
{
	if (begin)
		::operator delete(begin);

	begin = 0;
	end = 0;
	capacity = 0;

	::operator delete(allocation);
	finish();
}

namespace RBX
{
	template RBX::FactoryProduct<class RBX::Motor, class RBX::JointInstance, RBX::sMotor>::FactoryProduct(Joint*);
	template RBX::FactoryProduct<class RBX::Snap, class RBX::JointInstance, RBX::sSnap>::FactoryProduct(Joint*);
	template RBX::FactoryProduct<class RBX::Weld, class RBX::JointInstance, RBX::sWeld>::FactoryProduct(Joint*);
	template RBX::FactoryProduct<class RBX::Glue, class RBX::JointInstance, RBX::sGlue>::FactoryProduct(Joint*);
	template RBX::FactoryProduct<class RBX::Rotate, class RBX::JointInstance, RBX::sRotate>::FactoryProduct(Joint*);
	template RBX::FactoryProduct<class RBX::RotateP, class RBX::JointInstance, RBX::sRotateP>::FactoryProduct(Joint*);
	template RBX::FactoryProduct<class RBX::RotateV, class RBX::JointInstance, RBX::sRotateV>::FactoryProduct(Joint*);
}

// (setLogProvider, formatMem, formatTime, the file-local timeStamp, Log(), ~Log(), writeEntry) and the scalar
// deleting destructor 005a6fb0.
#define _CRT_SECURE_NO_DEPRECATE

// 005a6d10 (file-local; /O2 passes the stream in esi): the timestamp format strings 00834198 / 00834180.
static void timeStamp(std::ofstream& stream, bool includeDate)
{
	char buffer[256];

	SYSTEMTIME systemTime;
	GetLocalTime(&systemTime);

	if (includeDate)
	{
		sprintf(buffer, "%02u.%02u.%u ", systemTime.wDay, systemTime.wMonth, systemTime.wYear);
		stream << buffer;
	}

	sprintf(buffer, "%02u:%02u:%02u.%03u ", systemTime.wHour, systemTime.wMinute, systemTime.wSecond,
	    systemTime.wMilliseconds);
	stream << buffer;

	stream.flush();
}

namespace RBX
{
	// 00976b4c: Log::provider (setLogProvider 005a6bb0 stores it; the registry labels that address G3D::_internal::_debugHook)
	ILogProvider* Log::provider;

	void Log::setLogProvider(ILogProvider* provider)
	{
		Log::provider = provider;
	}

	std::string Log::formatMem(unsigned bytes)
	{
		char buffer[64];
		if (bytes < 1000)
			sprintf(buffer, "%dB", bytes);
		else if (bytes < 1000 * 1000)
			sprintf(buffer, "%dKB", bytes / 1000);
		else if (bytes < 1000 * 1000 * 1000)
			sprintf(buffer, "%dMB", bytes / (1000 * 1000));
		else
			sprintf(buffer, "%dGB", bytes / (1000 * 1000 * 1000));

		return buffer;
	}

	std::string Log::formatTime(double time)
	{
		char buffer[64];
		if (time == 0.0)
			sprintf(buffer, "0s");

		if (time < 0.0)
			sprintf(buffer, "%.3gs", time);
		else if (time >= 0.1)
			sprintf(buffer, "%.3gs", time);
		else
			sprintf(buffer, "%.3gms", time * 1000.0);

		return buffer;
	}

	static const char* information = "          ";
	static const char* warning = " Warning: ";
	static const char* error = " Error:   ";

	// 005a6ef0: the 2008 entry writes to its own stream and each severity prints one prefix (no fall-through).
	void Log::writeEntry(Severity severity, const char* message)
	{
		::timeStamp(stream, false);

		switch (severity)
		{
		case Information:
			stream << information;
			break;
		case Warning:
			stream << warning;
			break;
		case Error:
			stream << error;
			break;
		}

		stream << message;
		stream << '\n';
		stream.flush();
	}

	Log::Log(const char* logFile, const char* name)
	    : name(name),
	      worstSeverity(Information),
	      logFile(logFile),
	      stream(logFile, 2, 64)
	{
		::timeStamp(stream, true);
		stream << "Log \"" << name << "\"\n";
		stream.flush();
	}

	Log::~Log()
	{
		::timeStamp(stream, true);
		stream << "End Log\n";
	}
}

// 005df140

struct Matrix3;

// 0040d210 ??$create@VClasses@Metadata@Reflection@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VClasses@Metadata@Reflec: explicit template instantiation

namespace RBX
{
	// Template base follows the JointInstance.h declaration (binary RTTI binds DescribedCreatable<Snap, JointInstance, sSnap>).
	Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint)
	{
		setName(sWeld);
	} // 005e4710

	Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint())
	{
		setName(sWeld);
	} // 005e4810
}

template class RBX::FactoryProduct<class RBX::Motor, class RBX::JointInstance, RBX::sMotor>;
template class RBX::FactoryProduct<class RBX::Snap, class RBX::JointInstance, RBX::sSnap>;
template class RBX::FactoryProduct<class RBX::Weld, class RBX::JointInstance, RBX::sWeld>;
template class RBX::FactoryProduct<class RBX::Glue, class RBX::JointInstance, RBX::sGlue>;
template class RBX::FactoryProduct<class RBX::Rotate, class RBX::JointInstance, RBX::sRotate>;
template class RBX::FactoryProduct<class RBX::RotateP, class RBX::JointInstance, RBX::sRotateP>;
template class RBX::FactoryProduct<class RBX::RotateV, class RBX::JointInstance, RBX::sRotateV>;
template void RBX::Name::callDoDeclare<RBX::sLocalBackpackItem>();
template boost::shared_ptr<RBX::Reflection::Metadata::Classes> RBX::Creatable<RBX::Instance>::create<
    RBX::Reflection::Metadata::Classes>();

namespace RBX
{
	Snap::Snap(Joint* joint) : DescribedCreatable<Snap, JointInstance, sSnap>(joint)
	{
		setName(sSnap);
	}

	Snap::Snap() : DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint())
	{
		setName(sSnap);
	}

	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Glue, RBX::JointInstance,
    RBX::sGlue>::Creator::create() const;

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Weld, RBX::JointInstance,
    RBX::sWeld>::Creator::create() const;

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Motor, RBX::JointInstance,
    RBX::sMotor>::Creator::create() const;

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RotateV, RBX::JointInstance,
    RBX::sRotateV>::Creator::create() const;

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RotateP, RBX::JointInstance,
    RBX::sRotateP>::Creator::create() const;

// ---- merged from JointReflection.cpp ----
namespace R = RBX::Reflection;

template std::auto_ptr<R::TypedPropertyDescriptor<RBX::PartInstance*>::GetSet> R::PropDescriptor<RBX::JointInstance,
    RBX::PartInstance*>::getset(RBX::PartInstance* (RBX::JointInstance::*)() const,
    void (RBX::JointInstance::*)(RBX::PartInstance*));
template std::auto_ptr<R::TypedPropertyDescriptor<G3D::CoordinateFrame>::GetSet> R::PropDescriptor<RBX::JointInstance,
    G3D::CoordinateFrame>::getset(const G3D::CoordinateFrame& (RBX::JointInstance::*)() const,
    void (RBX::JointInstance::*)(const G3D::CoordinateFrame&));
template std::auto_ptr<R::TypedPropertyDescriptor<float>::GetSet> R::PropDescriptor<RBX::Motor, float>::getset(
    float (RBX::Motor::*)() const, void (RBX::Motor::*)(float));

template R::RefPropDescriptor<RBX::JointInstance, RBX::PartInstance>::RefPropDescriptor(const char*, const char*,
    RBX::PartInstance* (RBX::JointInstance::*)() const, void (RBX::JointInstance::*)(RBX::PartInstance*),
    R::PropertyDescriptor::Functionality);

namespace RBX
{
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template const Name& FactoryProduct<Camera, Instance, sCamera>::getClassName() const;
	// PartInstance: the layout Name.cpp object folded getClassName<PartInstance> into the boost::mutex singleton getter (Insert dialog sorts by class name -> strcmp on garbage).
	template const Name& FactoryProduct<PartInstance, PVInstance, sPart>::getClassName() const;
	template const Name& FactoryProduct<Glue, JointInstance, sGlue>::getClassName() const;
	template const Name& FactoryProduct<Motor, JointInstance, sMotor>::getClassName() const;
	template const Name& FactoryProduct<Rotate, JointInstance, sRotate>::getClassName() const;
	template const Name& FactoryProduct<RotateP, JointInstance, sRotateP>::getClassName() const;
	template const Name& FactoryProduct<RotateV, JointInstance, sRotateV>::getClassName() const;
	template const Name& FactoryProduct<Snap, JointInstance, sSnap>::getClassName() const;
	template const Name& FactoryProduct<Weld, JointInstance, sWeld>::getClassName() const;

}


// ---- merged from Motor.cpp ----
#include "v8world/MotorJoint.h"
extern "C" void _ReadWriteBarrier();
extern "C" double __cdecl fabs(double);
const float toleranceBase = 1.0f;
extern const float toleranceScale;

namespace RBX
{
	static __forceinline float& motor2008CurrentAngle(Joint* j) { return *reinterpret_cast<float*>(reinterpret_cast<char*>(j) + 0x8c); }
	static __forceinline float& motor2008MaxVelocity(Joint* j)  { return *reinterpret_cast<float*>(reinterpret_cast<char*>(j) + 0x90); }
	static __forceinline float& motor2008DesiredAngle(Joint* j) { return *reinterpret_cast<float*>(reinterpret_cast<char*>(j) + 0x94); }

	float Motor::getCurrentAngle() const { return motor2008CurrentAngle(joint); }
	float Motor::getDesiredAngle() const { return motor2008DesiredAngle(joint); }

	static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle("CurrentAngle", "Data", &Motor::getCurrentAngle,
	    &Motor::setCurrentAngle, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle("DesiredAngle", "Data", &Motor::getDesiredAngle,
	    &Motor::setDesiredAngle, Reflection::PropertyDescriptor::STANDARD);

	void Motor::setCurrentAngle(float value)
	{
		MotorJoint* mj = static_cast<MotorJoint*>(joint);
		if (value != motor2008CurrentAngle(joint))
		{
			mj->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}

	void Motor::setDesiredAngle(float value)
	{
		Joint* mj = joint;
		float previous = motor2008DesiredAngle(mj);
		_ReadWriteBarrier();
		if (value != previous && !(fabs(value - previous) <= (fabs(value) + toleranceBase) * toleranceScale))
		{
			motor2008DesiredAngle(mj) = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}
}

static RBX::Reflection::PropDescriptor<RBX::Motor, float> prop_MaxVelocity("MaxVelocity", "Data",
    &RBX::Motor::getMaxVelocity, &RBX::Motor::setMaxVelocity, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	Motor::Motor(Joint* joint) : DescribedCreatable<Motor, JointInstance, sMotor>(joint) {}
	float Motor::getMaxVelocity() const { return motor2008MaxVelocity(joint); }
	void Motor::setMaxVelocity(float value)
	{
		if (value != getMaxVelocity())
		{
			motor2008MaxVelocity(joint) = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}
}
