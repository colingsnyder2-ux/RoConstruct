// INFERRED: RBX::HUMAN::HumanoidState::sub_00643eb0 (placeholder name for 00643eb0 from the identity tier): whether the humanoid's character has a PartInstance child; body byte-proved
#include "humanoid/HumanoidState.h"
#include "v8datamodel/PartInstance.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/ModelInstance.h"

bool RBX::HUMAN::HumanoidState::sub_00643eb0() const
{
	return RBX::Humanoid::getCharacterFromHumanoid(humanoid)->findFirstChildOfType<RBX::PartInstance>() != NULL;
}

// 2008-06 RBX::Humanoid::getLocalHeadFromContext (inactive). The native Humanoid2008.h (Humanoid2008*.cpp, other
// owners) does not declare it, so this unit takes the declaration from native-headers/humanoid/Humanoid.h (same
// static cdecl signature, ?getLocalHeadFromContext@Humanoid@RBX@@SAPAVPartInstance@2@PBVInstance@2@@Z) as the
// MouseCommand / LaserTool / ShootTool callers do. Flags line from Humanoid2008Parts.cpp.
#include "Network/Players.h"

namespace RBX
{
	// 005d7990: Network::Players::findLocalCharacter 0049aca0 (cdecl, context), then a tail jump to
	// getHeadFromCharacter 005d75a0 with the result. Callers: MouseCommand::distanceFromCharacter 00615830 /
	// characterCanReach 00615880, ShootTool::shoot 0063e890, LaserTool::onMouseDown 0063f970.
	PartInstance* Humanoid::getLocalHeadFromContext(const Instance* context)
	{
		return getHeadFromCharacter(Network::Players::findLocalCharacter(context));
	}
}

// INFERRED: source/target RTTI types are unknown; polymorphic stand-ins are used
// so the compiler emits a ___RTDynamicCast(obj, 0, src, dst, 0) call.
struct FnBase005d9db0 {
    virtual ~FnBase005d9db0();
};

struct FnDerived005d9db0 : public FnBase005d9db0 {
};

// INFERRED: owner object with a polymorphic pointer at +0x104
struct FnSelf005d9db0 {
    char pad[0x104];
    FnBase005d9db0* obj;
};

// INFERRED: 8-byte bound callback passed by value (matches boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives))).
struct Local_005d9db0_Bind {
    void (*fn)();
    int arg;
};

extern "C" int __fastcall fn_005d8540(void* self, Local_005d9db0_Bind cb);
extern "C" void fn_005d9d10();

extern "C" void __fastcall fn_005d9db0(FnSelf005d9db0* self, int unusedEdx, int arg)
{
    if (self) {
        FnDerived005d9db0* d = dynamic_cast<FnDerived005d9db0*>(self->obj);
        if (d) {
            Local_005d9db0_Bind cb = { &fn_005d9d10, arg };
            fn_005d8540(d, cb);
        }
    }
}

// INFERRED: sub_00643280 (placeholder name for 00643280 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "humanoid/HumanoidStates1.h"
#include "AppUnit664/HumanoidForceLimits.h"
#include "util/Name.h"

namespace RBX {

HUMAN::Landed* sub_00643280(Humanoid* humanoid)
{
    return new HUMAN::Landed(humanoid);
}

}
