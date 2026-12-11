// 2008-06 native RBX::Body (inactive): rows of the original Body unit (00613e80..00614bc7) against the Body / Cofm /
// SimBody layouts of native-headers/v8kernel/Body2008.h (SimBody 0xb4: constructor 00658ae0, step 00658fb0, Kernel
// insertBody 005fb0e0). Verified by tests/record_native_body_primitive2008.py.
#undef _RELEASEASSERT
#include <boost/thread/once.hpp>
#include <limits.h>
#include "v8kernel/Body2008.h"

namespace RBX
{
	Body* Body::worldBody;                       // 0097bec4

	static boost::once_flag worldBodyFlag = BOOST_ONCE_INIT;   // 0097bed8 (call_once flag of getWorldBody)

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
		  moment(G3D::Matrix3::identity()),   // 00614a1b calls 00513e20 Matrix3::identity (fld1 diagonal), not zero 00513dc0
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

	// 00613f20
	int Body::getNextStateIndex()
	{
		// INFERRED: initializer 1 from the client image, whose .data word at 0095a898 is 01 00 00 00 (the donor has no
		// initializer; a zero-initialized static would be .bss and fail the referenced-data check).
		static int p = 1;                        // 0095a898
		if (++p == INT_MAX)
			p = 1;
		return p;
	}

	// 00613f40
	void Body::advanceStateIndex()
	{
		stateIndex = getNextStateIndex();
	}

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

	// 006140b0
	void Body::setMass(float _mass)
	{
		if (mass != _mass)
		{
			makeCofmDirty();
			mass = _mass;
		}
	}

	// 00614110
	void Body::setMoment(const G3D::Matrix3& _momentInBody)
	{
		if (moment != _momentInBody)
		{
			makeCofmDirty();
			moment = _momentInBody;
		}
	}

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

	// 00614670
	float Body::kineticEnergy() const
	{
		// named result (the direct return schedules the matrix-row products differently; see the recorder)
		float calc = (pv.velocity.rotational.dot(getIWorld() * pv.velocity.rotational)
			+ pv.velocity.linear.dot(pv.velocity.linear) * mass) / 2;
		return calc;
	}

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

	// 006147f0
	void Body::onChildAdded(Body* child)
	{
		makeCofmDirty();
		children.fastAppend(child);
		if (!cofm)
			cofm = new Cofm(this);
	}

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
}

// 2008-06 native RBX::Body::updatePV (inactive) against the Body layout of native-headers/v8kernel/Body2008.h.
// Flags copied from BodyPrimitive2008Body.cpp (the sibling Body rows).
// The other Body rows of this assignment already have bodies and are not repeated here:
//   accumulateTorque 006060b0 and getBranchMass 00613f00 are the out-of-line COMDATs of the in-class inline bodies in
//   native-headers/v8kernel/Body2008.h (Body::accumulateTorque / Body::getBranchMass).
#include "../../../../native-classes/PVFrameOps.h"

namespace RBX
{
	// 00599360 (?updatePV@Body@RBX@@ABEXXZ). Evidence from the target body: parent +0x14 tested first; the root
	// (+0x10) is brought up to date (recursive call) before its stateIndex +0x90 is compared with ours; the parent is
	// updated, the frame in parent is Link::getChildInParent 00613d60 when link +0x34 is set, else meInParent +0x38;
	// the parent pv +0x94 is re-read through getPV (second parent updatePV call) and transformed into pv +0x94 by the
	// cdecl helper 005991c0 (PVFrameOps.h, descriptive name); finally stateIndex = root stateIndex (root updated again).
	void Body::updatePV() const
	{
		if (parent)
		{
			const Body* rootNow = root;              // root read once per state-index read (edi in the target)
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
}

// 2008-06 native Reflection::EnumDesc<Controller::InputType>::EnumDesc() 00615070 and
// EnumDesc<Controller::ControllerType>::EnumDesc() 00615280 (registry placeholders func_00615070 / func_00615280), inactive.
// Identity: both follow Controller::controllerTypeToColor 00614f80 in the Controller unit (v8world/Controller.cpp of the
// 2007 analog, which defines both specializations there) and call the EnumDescriptor(name, type_info) ctor 0056c590 with
// "InputType" 00843960 / "ControllerType" 008439b4, then addPair 0064d530 with the values and names read from the
// pushes: InputType 0 "NoInput" .. 4 "Throtle", 6 "UpDown" .. 13 "Sin" (no STRAFE_INPUT entry, as in the 2007 analog);
// ControllerType 7 "Player", 1 "KeyboardRight" .. 6 "Flee", 0 "None" (00815f14). Flags line copied from the sibling
// EnumDesc unit PartTypeEnums.cpp. The Controller unit itself has no native home yet.
#include "util/Controller.h"
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// 00615070
template <>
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

// 00615280
template <>
EnumDesc<Controller::ControllerType>::EnumDesc() : EnumDescriptor("ControllerType", typeid(Controller::ControllerType))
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

// INFERRED: RBX::Body::sub_005e7370 (placeholder name for 005e7370 from the identity tier; body byte-proved against the native headers by the placeholder lane)

int RBX::Body::sub_005e7370() const
{
    if (const Body* p = getParent())
        return p->sub_005e7370() + 1;
    return 1;
}

#include <typeinfo>

// INFERRED: object is RBX::Reflection::EnumDesc<RBX::PartType>; laid out raw here.
// Base EnumDescriptor occupies [0x00,0x30), two std::map at 0x30/0x50,
// five vector-like containers (proxy + first/last/end) at 0x70..0xd0 (0x18 each).
struct EnumDescPartType;

namespace RBX { enum PartType { BALL = 0, BLOCK = 1, CYLINDER = 2 }; }

// INFERRED: EnumDescriptor ctor (protected member, called via thiscall)
extern "C" void* __fastcall fn_0056c590(EnumDescPartType* self, int unusedEdx,
                                        const char* name, const std::type_info* type);
// INFERRED: std::_Tree ctor (identical-code-folded instantiation)
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx,
                                        const void* comp, const void* alloc);
// operator new style allocator
extern "C" int fn_006a0920(int a1);
// INFERRED: EnumDesc::addPair (folded instantiation)
extern "C" void __fastcall fn_0064d530(EnumDescPartType* self, int unusedEdx,
                                       int value, const char* name);

extern "C" char g_00832dc4;   // INFERRED: vftable of EnumDesc<PartType>

struct VecLike
{
    void** proxy;
    int    pad[2];
    void*  first;
    void*  last;
    void*  end;
};

struct EnumDescPartType
{
    void*   vfptr;
    char    base[0x2c];
    char    mapA[0x20];
    char    mapB[0x20];
    VecLike v0;
    VecLike v1;
    VecLike v2;
    VecLike v3;
    VecLike v4;
};

static inline void initVec(VecLike* v)
{
    void** p = (void**)fn_006a0920(4);
    if (p != 0)
        *p = v;
    else
        p = 0;
    v->proxy = p;
    v->first = 0;
    v->last = 0;
    v->end = 0;
}

extern "C" EnumDescPartType* __fastcall fn_00614e00(EnumDescPartType* self, int unusedEdx)
{
    char comp;
    char alloc;

    fn_0056c590(self, 0, "PartType", &typeid(RBX::PartType));
    self->vfptr = &g_00832dc4;
    fn_00446110(self->mapA, 0, &comp, &alloc);
    fn_00446110(self->mapB, 0, &comp, &alloc);
    initVec(&self->v0);
    initVec(&self->v1);
    initVec(&self->v2);
    initVec(&self->v3);
    initVec(&self->v4);

    fn_0064d530(self, 0, RBX::BALL, "Ball");
    fn_0064d530(self, 0, RBX::BLOCK, "Block");
    fn_0064d530(self, 0, RBX::CYLINDER, "Cylinder");
    return self;
}
