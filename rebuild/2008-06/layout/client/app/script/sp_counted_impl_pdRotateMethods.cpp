// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
#include "v8world/Joint.h"
#include "v8world/RigidJoint.h"
#undef RigidJoint
#undef Edge
#undef EdgeState
#undef UNDEFINED
#undef STEPPING
#undef SLEEPING
#undef TOUCHING
#undef TOUCHING_SLEEPING
#undef Joint
#define NATIVE_IPIPELINED2008_DONOR
#include "v8world/Joints2008.h"
#include "v8datamodel/JointInstance.h"
#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
#undef RigidJoint
#undef Edge
#undef EdgeState
#undef UNDEFINED
#undef STEPPING
#undef SLEEPING
#undef TOUCHING
#undef TOUCHING_SLEEPING
#undef Joint
#define NATIVE_IPIPELINED2008_DONOR
#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
#undef RigidJoint
#undef Edge
#undef EdgeState
#undef UNDEFINED
#undef STEPPING
#undef SLEEPING
#undef TOUCHING
#undef TOUCHING_SLEEPING
#undef Joint
#define NATIVE_IPIPELINED2008_DONOR
#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
#undef RigidJoint
#undef Edge
#undef EdgeState
#undef UNDEFINED
#undef STEPPING
#undef SLEEPING
#undef TOUCHING
#undef TOUCHING_SLEEPING
#undef Joint
#define NATIVE_IPIPELINED2008_DONOR
#define Edge EdgeAlt
#define EdgeState EdgeStateAlt
#define UNDEFINED UNDEFINED_ALT
#define STEPPING STEPPING_ALT
#define SLEEPING SLEEPING_ALT
#define TOUCHING TOUCHING_ALT
#define TOUCHING_SLEEPING TOUCHING_SLEEPING_ALT
#define Joint JointAlt
#define RigidJoint RigidJointAlt
#undef RigidJoint
#undef Edge
#undef EdgeState
#undef UNDEFINED
#undef STEPPING
#undef SLEEPING
#undef TOUCHING
#undef TOUCHING_SLEEPING
#undef Joint
#define NATIVE_IPIPELINED2008_DONOR
// 004b2b80 ?create@Creator@?$FactoryProduct@VRotate@RBX@@VJointInstance@2@$1?sRotate@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@: explicit template instantiation
#include "util/Object.h"
#include "v8tree/Instance.h"
#include "util/RunStateOwner.h"
#include "reflection/reflection.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

extern "C" char g_00846144[];   // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_00849d14[];   // INFERRED: unnamed global at 0x00849d14 in the original
extern "C" char g_00849d30[];   // INFERRED: unnamed global at 0x00849d30 in the original
extern "C" char g_00849d38[];   // INFERRED: unnamed global at 0x00849d38 in the original
extern "C" char g_00849d44[];   // INFERRED: unnamed global at 0x00849d44 in the original
extern "C" char g_00849d5c[];   // INFERRED: unnamed global at 0x00849d5c in the original
extern "C" char g_00849d68[];   // INFERRED: unnamed global at 0x00849d68 in the original
extern "C" char g_00849d78[];   // INFERRED: unnamed global at 0x00849d78 in the original
extern "C" char g_00849d84[];   // INFERRED: unnamed global at 0x00849d84 in the original
extern "C" char g_00849d94[];   // INFERRED: unnamed global at 0x00849d94 in the original
extern "C" char g_00849da4[];   // INFERRED: unnamed global at 0x00849da4 in the original
extern "C" char g_00849db4[];   // INFERRED: unnamed global at 0x00849db4 in the original
extern "C" char g_00849dc4[];   // INFERRED: unnamed global at 0x00849dc4 in the original
extern "C" char g_00849dd4[];   // INFERRED: unnamed global at 0x00849dd4 in the original
extern "C" char g_00849de4[];   // INFERRED: unnamed global at 0x00849de4 in the original
extern "C" char g_00849dec[];   // INFERRED: unnamed global at 0x00849dec in the original
extern "C" char g_00849df4[];   // INFERRED: unnamed global at 0x00849df4 in the original
extern "C" char g_00849e04[];   // INFERRED: unnamed global at 0x00849e04 in the original
extern "C" char g_00849e6c[];   // INFERRED: unnamed global at 0x00849e6c in the original
// INFERRED: class layout unknown; modeled as raw dword array with the analog's structure.
extern "C" int __stdcall fn_0063c650(int a1);
extern "C" unsigned int __cdecl fn_005c3a40();

struct Local_0063d1b0
{
    unsigned int data[257];
    ~Local_0063d1b0();
};

struct Local_0063d1b0_Cleanup
{
    Local_0063d1b0* object;
    Local_0063d1b0_Cleanup(Local_0063d1b0* p, int initialize);
    ~Local_0063d1b0_Cleanup();
};

inline Local_0063d1b0_Cleanup::Local_0063d1b0_Cleanup(Local_0063d1b0* p, int initialize) : object(p)
{
    volatile int state = 0;
    if (initialize)
    {
        p->data[0x134 / 4] = ((int)&g_00849e6c);
        p->data[0x400 / 4] = ((int)&g_00846144);
    }
    fn_0063c650(0);
}

inline Local_0063d1b0_Cleanup::~Local_0063d1b0_Cleanup()
{
    if (object)
        object->~Local_0063d1b0();
}

extern "C" Local_0063d1b0* __fastcall fn_0063d1b0(Local_0063d1b0* self, int unusedEdx, int initialize)
{
    Local_0063d1b0_Cleanup cleanup(self, initialize);
    self->data[0x1c / 4] = fn_005c3a40();
    self->data[0] = ((int)&g_00849e04);
    self->data[0x10 / 4] = ((int)&g_00849df4);
    self->data[0x14 / 4] = ((int)&g_00849dec);
    self->data[0x20 / 4] = ((int)&g_00849de4);
    self->data[0x24 / 4] = ((int)&g_00849dd4);
    self->data[0x44 / 4] = ((int)&g_00849dc4);
    self->data[0x64 / 4] = ((int)&g_00849db4);
    self->data[0x84 / 4] = ((int)&g_00849da4);
    self->data[0xa4 / 4] = ((int)&g_00849d94);
    self->data[0xc4 / 4] = ((int)&g_00849d84);
    self->data[0x130 / 4] = ((int)&g_00849d78);
    self->data[0x1a0 / 4] = ((int)&g_00849d68);
    self->data[0x1c0 / 4] = ((int)&g_00849d5c);
    self->data[0x1cc / 4] = ((int)&g_00849d44);

    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[1]) = ((int)&g_00849d38);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[2]) = ((int)&g_00849d30);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[3]) = ((int)&g_00849d14);

    int offset = ((int*)self->data[0x134 / 4])[1];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;
    offset = ((int*)self->data[0x134 / 4])[2];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;
    offset = ((int*)self->data[0x134 / 4])[3];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

    cleanup.object = 0;
    return self;
}

extern "C" char g_00846144[];   // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_0083be90[];   // INFERRED: unnamed global at 0x0083be90 in the original
extern "C" char g_0083beac[];   // INFERRED: unnamed global at 0x0083beac in the original
extern "C" char g_0083beb4[];   // INFERRED: unnamed global at 0x0083beb4 in the original
extern "C" char g_0083bec0[];   // INFERRED: unnamed global at 0x0083bec0 in the original
extern "C" char g_0083bed8[];   // INFERRED: unnamed global at 0x0083bed8 in the original
extern "C" char g_0083bee4[];   // INFERRED: unnamed global at 0x0083bee4 in the original
extern "C" char g_0083bef4[];   // INFERRED: unnamed global at 0x0083bef4 in the original
extern "C" char g_0083bf00[];   // INFERRED: unnamed global at 0x0083bf00 in the original
extern "C" char g_0083bf10[];   // INFERRED: unnamed global at 0x0083bf10 in the original
extern "C" char g_0083bf20[];   // INFERRED: unnamed global at 0x0083bf20 in the original
extern "C" char g_0083bf30[];   // INFERRED: unnamed global at 0x0083bf30 in the original
extern "C" char g_0083bf40[];   // INFERRED: unnamed global at 0x0083bf40 in the original
extern "C" char g_0083bf50[];   // INFERRED: unnamed global at 0x0083bf50 in the original
extern "C" char g_0083bf60[];   // INFERRED: unnamed global at 0x0083bf60 in the original
extern "C" char g_0083bf68[];   // INFERRED: unnamed global at 0x0083bf68 in the original
extern "C" char g_0083bf70[];   // INFERRED: unnamed global at 0x0083bf70 in the original
extern "C" char g_0083bf7c[];   // INFERRED: unnamed global at 0x0083bf7c in the original
extern "C" char g_00849e6c[];   // INFERRED: unnamed global at 0x00849e6c in the original
// INFERRED: class layout unknown; modeled as raw dword array with the analog's structure.
extern "C" int __stdcall fn_005d1fa0(int a1);
extern "C" unsigned int __cdecl fn_005d2760();

struct Local_005d31b0
{
    unsigned int data[257];
    ~Local_005d31b0();
};

struct Local_005d31b0_Cleanup
{
    Local_005d31b0* object;
    Local_005d31b0_Cleanup(Local_005d31b0* p, int initialize);
    ~Local_005d31b0_Cleanup();
};

inline Local_005d31b0_Cleanup::Local_005d31b0_Cleanup(Local_005d31b0* p, int initialize) : object(p)
{
    volatile int state = 0;
    if (initialize)
    {
        p->data[0x134 / 4] = ((int)&g_00849e6c);
        p->data[0x400 / 4] = ((int)&g_00846144);
    }
    fn_005d1fa0(0);
}

inline Local_005d31b0_Cleanup::~Local_005d31b0_Cleanup()
{
    if (object)
        object->~Local_005d31b0();
}

extern "C" Local_005d31b0* __fastcall fn_005d31b0(Local_005d31b0* self, int unusedEdx, int initialize)
{
    Local_005d31b0_Cleanup cleanup(self, initialize);
    self->data[0x1c / 4] = fn_005d2760();
    self->data[0] = ((int)&g_0083bf7c);
    self->data[0x10 / 4] = ((int)&g_0083bf70);
    self->data[0x14 / 4] = ((int)&g_0083bf68);
    self->data[0x20 / 4] = ((int)&g_0083bf60);
    self->data[0x24 / 4] = ((int)&g_0083bf50);
    self->data[0x44 / 4] = ((int)&g_0083bf40);
    self->data[0x64 / 4] = ((int)&g_0083bf30);
    self->data[0x84 / 4] = ((int)&g_0083bf20);
    self->data[0xa4 / 4] = ((int)&g_0083bf10);
    self->data[0xc4 / 4] = ((int)&g_0083bf00);
    self->data[0x130 / 4] = ((int)&g_0083bef4);
    self->data[0x1a0 / 4] = ((int)&g_0083bee4);
    self->data[0x1c0 / 4] = ((int)&g_0083bed8);
    self->data[0x1cc / 4] = ((int)&g_0083bec0);

    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[1]) = ((int)&g_0083beb4);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[2]) = ((int)&g_0083beac);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[3]) = ((int)&g_0083be90);

    int offset = ((int*)self->data[0x134 / 4])[1];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;
    offset = ((int*)self->data[0x134 / 4])[2];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;
    offset = ((int*)self->data[0x134 / 4])[3];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

    cleanup.object = 0;
    return self;
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Rotate, RBX::JointInstance, RBX::sRotate>::Creator::create() const;

namespace RBX
{
	Glue::Glue(Joint* joint) : DescribedCreatable<Glue, JointInstance, sGlue>(joint) { }

	Glue::Glue() : DescribedCreatable<Glue, JointInstance, sGlue>(new GlueJoint()) { }

}

namespace RBX
{
	Rotate::Rotate(Joint* joint) : DescribedCreatable<Rotate, JointInstance, sRotate>(joint) { }

	Rotate::Rotate() : DescribedCreatable<Rotate, JointInstance, sRotate>(new RotateJoint()) { }

}

namespace RBX
{
	Motor::Motor() : DescribedCreatable<Motor, JointInstance, sMotor>(new MotorJoint())
	{
		setName(sMotor);
	}
}

namespace RBX
{
	RotateV::RotateV(Joint* joint) : DescribedCreatable<RotateV, JointInstance, sRotateV>(joint)
	{
	}

	RotateV::RotateV() : DescribedCreatable<RotateV, JointInstance, sRotateV>(static_cast<Joint*>(new RotateVJoint()))
	{
	}

}

namespace RBX
{
	RotateP::RotateP(Joint* joint)
		: DescribedCreatable<RotateP, JointInstance, sRotateP>(joint)
	{
	}

	RotateP::RotateP() : DescribedCreatable<RotateP, JointInstance, sRotateP>(static_cast<Joint*>(new RotatePJoint()))
	{
	}

}

static RBX::Reflection::PropDescriptor<RBX::AutoJoint, G3D::CoordinateFrame> prop_C1(
	"C1",
	"Data",
	&RBX::AutoJoint::getC1,
	&RBX::AutoJoint::setC1,
	RBX::Reflection::PropertyDescriptor::STANDARD);
static RBX::Reflection::PropDescriptor<RBX::AutoJoint, G3D::CoordinateFrame> prop_C0(
	"C0",
	"Data",
	&RBX::AutoJoint::getC0,
	&RBX::AutoJoint::setC0,
	RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	void AutoJoint::setC0(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(0, value);
		raisePropertyChanged(prop_C0);
	}

	void AutoJoint::setC1(const G3D::CoordinateFrame& value)
	{
		joint->setJointCoord(1, value);
		raisePropertyChanged(prop_C1);
	}

	const G3D::CoordinateFrame& AutoJoint::getC0() const
	{
		return joint->getJointCoord(0);
	}

	const G3D::CoordinateFrame& AutoJoint::getC1() const
	{
		return joint->getJointCoord(1);
	}
}

extern "C" char g_0097a88c[];
extern "C" char g_0097a980[];
// INFERRED: no native class header available; file-local layout mirrors the verified analog.
struct Local_005e2420_Instance {
    char padding[0x288];
    float value;
};

extern "C" int fn_004651c0(int a1);
extern "C" void* __fastcall fn_0056b620(void* self, int unusedEdx, void* source);
extern "C" void __fastcall fn_005e1f00(void* self, int unusedEdx, const float* value, int flags);

extern "C" void __fastcall fn_005e2420(Local_005e2420_Instance* self, int unusedEdx, float v)
{
    if (v != self->value) {
        self->value = v;
        ((RBX::Instance*)self)->raisePropertyChanged(*(const RBX::Reflection::PropertyDescriptor*)((void*)(unsigned)g_0097a980));
        void* entry = fn_0056b620((void*)(unsigned)g_0097a88c, 0, self->padding + 0x14);
        if (entry)
            fn_005e1f00((char*)entry + 0x10, 0, &v, 0);
        int provider = fn_004651c0((int)self);
        if (provider)
            ((RBX::RunService*)provider)->invalidateRunViews();
    }
}

namespace RBX { template RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>::DescribedCreatable(Joint*); }

template class RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>;
