#undef _RELEASEASSERT
// 2008-06 RBX::JointInstance IRenderable rows of the v8datamodel/JointInstance.cpp unit (inactive), built against the
// committed native v8datamodel/JointInstance.h (read-only; the getset factories of the same unit are in
// AppUnit5E0JointReflection.cpp): shouldRender3dAdorn 005e27a0.
//
// The 2008 JointInstance carries the AutoJoint parts (boost::weak_ptr<PartInstance> at +0x140 / +0x148, joint at
// +0x150; see native v8datamodel/JointInstance.h): part getters 005e2a10 / 005e2a70, askSetParent 005e3790 and
// render3dAdorn 005e2af0 (IRenderable +0x130 this; Primitive embedded in PartInstance at +0x228).
// Lifecycle rows: setPart 005e2cd0, JointInstance(Joint*) 005e3870, ~JointInstance 005e2e10 (both byte-identical with
// relocations masked; the identity registry names the +0 vtable 0083e354 ??_7JointInstance@RBX@@6B@, while this
// compile gives that unqualified name to the IRenderable vtable at +0x130, 0083e2bc, as VelocityMotor's 00842cbc), and
// onAncestorChanged 005e3a80 (the 2008 KERNEL_STAGE value through the opt-in kernel-stages IStage).
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"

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
		return instance->getDescriptor() == Instance::classDescriptor()
			|| instance->getDescriptor() == PartInstance::classDescriptor();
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

			G3D::Vector3 vec0 = prim0
				? prim0->getCoordinateFrame().translation
				: G3D::Vector3::zero();

			G3D::Vector3 vec1 = prim1
				? prim1->getCoordinateFrame().translation
				: G3D::Vector3::zero();

			if (joint->getActive())
				color3 = G3D::Color3::green();
			else
				color3 = G3D::Color3::red();

			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());

			G3D::Color4 color4(color3);
			adorn->lineSegment(
				G3D::LineSegment::fromTwoPoints(vec0, vec1),
				color4,
				20.0);
		}
	}

	// 005e3870: DescribedNonCreatable() (005e37d0, ICF-shared), IRenderable, the part[] weak_ptr pair (eh vector
	// constructor 005e27d0 / 005576e0), joint +0x150, Joint::setJointOwner 006454a0 (IJointOwner base at +0x140), then
	// both parts from the joint primitives (+0xc / +0x10, PartInstance::fromPrimitive 00599f80, shared_from 00618a40).
	// Donor: tools/rbxgs v8datamodel/JointInstance.cpp JointInstance(Joint*) plus the AutoJoint(Joint*) part setup.
	JointInstance::JointInstance(Joint* joint)
		: joint(joint)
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

	// 005e3a80: Instance::onAncestorChanged 0055acc0; old world through IPipelined::getWorld (inline: currentStage +0x4,
	// IStage slot 1 == KERNEL_STAGE 7 -> upstream +0x4, IWorldStage world +0xc); a parent that is a plain Instance
	// (0040ad80, descriptor compare 0056fe10) uses ServiceProvider::find<Workspace> 00491e50 and its world (+0x2e4),
	// anything else Workspace::getWorldIfInWorkspace 005a3390; then World::removeJoint 005ea3a0 / insertJoint 005ea320.
	// Built with the 2008 StageType values of the opt-in kernel-stages IStage (native-flags): the donor
	// v8kernel/IStage.h numbers KERNEL_STAGE 8, while the inline donor getWorld must compare with 7 (005e3aa9
	// `cmp eax, 7`; ji03 found every other byte and relocation of the default build matching).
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
		static void* operator new(size_t)
		{
			return ::operator new(0x120);
		}
		static void operator delete(void*)
		{
		}
	};

	// 005e49a0: vendor JointInstance.cpp default constructor.
	// INFERRED: base ctor (005e4010) is DescribedCreatable<Glue, JointInstance, sGlue>(Joint*).
	Glue::Glue()
		: DescribedCreatable<Glue, JointInstance, sGlue>(reinterpret_cast<Joint*>(new GlueJoint()))
	{
	}
}

static RBX::Reflection::RefPropDescriptor<RBX::AutoJoint, RBX::PartInstance> prop_Part0("Part0", "Data", &RBX::AutoJoint::getPart0, &RBX::AutoJoint::setPart0, RBX::Reflection::PropertyDescriptor::STANDARD);
static RBX::Reflection::RefPropDescriptor<RBX::AutoJoint, RBX::PartInstance> prop_Part1("Part1", "Data", &RBX::AutoJoint::getPart1, &RBX::AutoJoint::setPart1, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX {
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

// 004b15e0: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <new>

struct AggregateChunkTail {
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

// 005e3dd0: explicit instantiation of the class the body at 005e3dd0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "util/Object.h"

template class RBX::FactoryProduct<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>;
namespace RBX { template RBX::FactoryProduct<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>::FactoryProduct(Joint*); }

// INFERRED: sub_004b26a0 (placeholder name for 004b26a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004b26a0()
{
	return Creatable<Instance>::create<Weld>();
}

}

// INFERRED: sub_004b32d0 (placeholder name for 004b32d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8tree/Instance.h"
#include "V8DataModel/JointInstance.h"

namespace RBX {

boost::shared_ptr<RBX::Object> __stdcall sub_004b32d0()
{
    return RBX::Creatable<RBX::Instance>::create<RBX::Motor>();
}

}

// 005e3b30: explicit instantiation of the class the body at 005e3b30 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>;
namespace RBX { template RBX::FactoryProduct<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>::FactoryProduct(Joint*); }

// 005e3ba0: explicit instantiation of the class the body at 005e3ba0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>;
namespace RBX { template RBX::FactoryProduct<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>::FactoryProduct(Joint*); }

// 005e3c10: explicit instantiation of the class the body at 005e3c10 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>;
namespace RBX { template RBX::FactoryProduct<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>::FactoryProduct(Joint*); }

// 005e3c80: explicit instantiation of the class the body at 005e3c80 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>;
namespace RBX { template RBX::FactoryProduct<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>::FactoryProduct(Joint*); }

// 005e3cf0: explicit instantiation of the class the body at 005e3cf0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>;
namespace RBX { template RBX::FactoryProduct<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>::FactoryProduct(Joint*); }

// INFERRED: sub_004b2430 (placeholder name for 004b2430 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004b2430()
{
	return Creatable<Instance>::create<Snap>();
}

}

// 005e3d60: explicit instantiation of the class the body at 005e3d60 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>;
namespace RBX { template RBX::FactoryProduct<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>::FactoryProduct(Joint*); }

// 2008-06 native RBX::Log (inactive), declared in native-headers/leaves2008/Log2008.h. Original unit 005a6bb0..005a6fa2
// (setLogProvider, formatMem, formatTime, the file-local timeStamp, Log(), ~Log(), writeEntry) and the scalar
// deleting destructor 005a6fb0. Verified by tests/record_native_leaves2008.py.
#define _CRT_SECURE_NO_DEPRECATE
#include "leaves2008/Log2008.h"
#include <windows.h>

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

	sprintf(buffer, "%02u:%02u:%02u.%03u ", systemTime.wHour, systemTime.wMinute, systemTime.wSecond, systemTime.wMilliseconds);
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
		else if (bytes < 1000*1000)
			sprintf(buffer, "%dKB", bytes / 1000);
		else if (bytes < 1000*1000*1000)
			sprintf(buffer, "%dMB", bytes / (1000*1000));
		else
			sprintf(buffer, "%dGB", bytes / (1000*1000*1000));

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
	static const char* warning     = " Warning: ";
	static const char* error       = " Error:   ";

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

// INFERRED: sub_004a38d0 (placeholder name for 004a38d0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Clothing.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004a38d0()
{
    return Creatable<Instance>::create<Shirt>();
}

}

// 005df140: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "G3D/Matrix3.h"
#include "AppUnit49C_2008/Streaming2008.h"

struct Matrix3;

void __cdecl rotate(::Matrix3& matrix, float angle)
{
	G3D::Matrix3& m = reinterpret_cast<G3D::Matrix3&>(matrix);
	G3D::Matrix3 r = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), angle);
	m = r * m;
}

// 0076baf0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "LocalBackpack2008/LocalBackpack2008.h"

template void RBX::Name::callDoDeclare<RBX::sLocalBackpackItem>();

// 0040d210 ??$create@VClasses@Metadata@Reflection@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VClasses@Metadata@Reflec: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"

template boost::shared_ptr<RBX::Reflection::Metadata::Classes> RBX::Creatable<RBX::Instance>::create<RBX::Reflection::Metadata::Classes>();

// Snap/Weld constructors 005e4600, 005e4710 (Snap) and 005e4810, 005e44f0 (Weld): byte-exact. The DescribedCreatable base
// has no body of its own in 2008; the class name is set from the ctor (setName(sX)) after the vtable chain.
#include "v8world/SnapJoint.h"
#include "v8world/WeldJoint.h"

namespace RBX {
// Template base follows the JointInstance.h declaration (binary RTTI binds DescribedCreatable<Snap, JointInstance, sSnap>).
Snap::Snap(Joint* joint) : DescribedCreatable<Snap, JointInstance, sSnap>(joint) { setName(sSnap); }  // 005e44f0
Snap::Snap() : DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint()) { setName(sSnap); }    // 005e4600
Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint) { setName(sWeld); }  // 005e4710
Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint()) { setName(sWeld); }    // 005e4810
}
