// =============================================================================
// HumanoidState.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/HumanoidState.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidState.h"
#include "humanoid/Humanoid2008.h"
// The state factories 00643660 / 00643280 construct every leaf state (constructors out of line in their own units).
#include "humanoid/HumanoidStates1.h"
#include "humanoid/HumanoidStates2.h"
#define NATIVE_SIMJOB_PENDING  // RunningNoPhysics / StrafingNoPhysics (humanoid/HumanoidStates3.h, v8world/SimJob.h)
#include "humanoid/HumanoidStates3.h"
#include "v8world/ContactManager2008.h"   // onFloorStep 006444f0: intersectingOthers 0060d630 (engine-world header)
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/GameSettings.h"
#include "Replicator.h"
#include "util/Name.h"

namespace RBX {
namespace HUMAN {

// 00643e00: setJump 005dc270(false), setStrafe 005dc230(false) (bit 4 of +0x1e8), setLimbFlag(false).
HumanoidState::HumanoidState(Humanoid* humanoid)
    : humanoid(humanoid), value0c(0.0f), flag10(false), flag11(false),
      speed38(0.0f), speed3c(0.0f)
{
    humanoid->setJump(false);
    humanoid->setStrafe(false);
    setLimbFlag(false);
}

// 006435c0
HumanoidState::~HumanoidState()
{
    setLimbFlag(false);
}

// 00793d50 (identical-code-folded getter)
Humanoid* HumanoidState::getHumanoid() const
{
    return humanoid;
}

// 00643d30 (16 bytes): floorPart +0x24, then its embedded Primitive (part + 0x228) or NULL.
Primitive* HumanoidState::getFloorPrimitive() const
{
    PartInstance* part = floorPart.get();
    return part ? part->getPrimitive() : NULL;
}

// 00643330
bool HumanoidState::speedSettled() const
{
    return (speed38 < speed3c * 0.5f) || (speed38 > speed3c * 2.0f);
}

// 00643b60. The callee 005d9c10 is Humanoid::updateWalkDirection: its body calls getIntendedMovementVector(true)
// 005d9a50 (Humanoid2008.h/.cpp). The registry currently names 005d9c10 G3D::CoordinateFrame::upVector, which that body
// contradicts; updateWalkDirection is listed there only as a folded/conflicting candidate (registry proposal);
// the earlier overlay called it getIntendedMovementVector, which Humanoid.h declares private (005d9bf0 is the
// virtual of that name).
G3D::Vector3 HumanoidState::computeWalkVelocity()
{
    G3D::Vector3 velocity = humanoid->updateWalkDirection() * 16.0f;
    speed3c = speed38;
    speed38 = velocity.length();
    return velocity;
}

// 00643bc0 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
void HumanoidState::setLegsFlag(bool value)
{
    if (humanoid->getLeftLegPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getLeftLegPrimitive()->setCanSleep(disabled);
    }
    if (humanoid->getRightLegPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getRightLegPrimitive()->setCanSleep(disabled);
    }
}

// 00643c20 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
void HumanoidState::setArmsFlag(bool value)
{
    if (humanoid->getLeftArmPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getLeftArmPrimitive()->setCanSleep(disabled);
    }
    if (humanoid->getRightArmPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getRightArmPrimitive()->setCanSleep(disabled);
    }
}

// 00643c80 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
void HumanoidState::setTorsoHeadFlag(bool value)
{
    if (humanoid->getTorsoPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getTorsoPrimitive()->setCanSleep(disabled);
    }
    if (humanoid->getHeadPrimitive()) {
        Humanoid* owner = humanoid;
        bool disabled = !value;
        owner->getHeadPrimitive()->setCanSleep(disabled);
    }
}

// 00643f10 (237 bytes, thiscall `ret 0xc`: hidden shared_ptr return, const Ray&, float; registry placeholder
// func_00643f10, analog name; callers findFloor 00644000 only, same HumanoidState unit). Placed here, not beside
// only diff there); humanoid/Humanoid2008.h has the binary's +0x21c. ContactManager (humanoid
// world +0x21c, contactManager +0x84) getHitLegacy 0060da00 with this HitTestFilter (+4), hit point into
// floorTouchInWorld +0x2c, then PartInstance::fromPrimitive 00599f80 and shared_from 00618a40. The distance local
// shares the dead ray argument slot.
boost::shared_ptr<PartInstance> HumanoidState::floorPartFromRay(const G3D::Ray& ray, float maxDistance)
{
	float distance;
	Primitive* hit = humanoid->getWorld()->getContactManager().getHitLegacy(ray, NULL, this, floorTouchInWorld, distance, maxDistance);
	boost::shared_ptr<PartInstance> result;
	if (hit)
		result = shared_from(PartInstance::fromPrimitive(hit));
	return result;
}

// 006444f0 (374 bytes, plain `ret`): moved here from HumanoidStateFloor.cpp, because this unit reaches
// humanoid/Humanoid2008.h (world +0x21c, HumanoidState a friend) where humanoid/Humanoid.h has world at +0x218.
// world (Humanoid +0x21c) tested first (shared epilogue); Humanoid::getPrimitives 005d9db0 into a local vector,
// std::set range constructor 00644420, getTorsoPrimitive 005d90a0 / getHeadPrimitive 005d9100 (each called twice),
// World contactManager +0x84, ContactManager::intersectingOthers(Primitive*, const set&, float) 0060d630 with 0.0f;
// set destructor 0064b230 and vector destructor 0067fb10.
bool HumanoidState::onFloorStep()
{
    if (World* world = humanoid->getWorld())
    {
        std::vector<Primitive*> primitives;
        humanoid->getPrimitives(primitives);
        std::set<Primitive*> ignore(primitives.begin(), primitives.end());
        if (humanoid->getTorsoPrimitive()
            && world->getContactManager().intersectingOthers(humanoid->getTorsoPrimitive(), ignore, 0.0f))
            return true;
        if (humanoid->getHeadPrimitive()
            && world->getContactManager().intersectingOthers(humanoid->getHeadPrimitive(), ignore, 0.0f))
            return true;
    }
    return false;
}

// 006451c0 (472 bytes, thiscall `ret 4`; analog name preStep, declared in humanoid/HumanoidState.h; called by
// old floorPart pointer kept in esi, floorFound +0x20 = false, floorPart.reset() 00456e80, floorTouchInWorld =
// Vector3::inf() 00510960, value0c -= dt; setArmsFlag(query3()) 00643c20 (slot 3 +0xc), setLegsFlag(query4())
// 00643bc0 (slot 4 +0x10), setTorsoHeadFlag(query5()) 00643c80 (slot 5 +0x14); transitionTable 0084a92c columns
// 10 / 11 (0084a954 / 0084a958) compared with 13 -> findFloor 00644000, World::ticklePrimitive(prim, 0) 005e9410
// through world +0x21c, then previous (+0x40) / current (+0x70) from Primitive::getCoordinateFrame 005e82c0 of the
// embedded floor Primitive (+0x228, inline getFloorPrimitive); columns 8 / 9 (0084a94c / 0084a950) ->
// floorFound = 00644c80(NULL).
// humanoid/HumanoidState.h declares findFloor / findClimbable and engine-world v8world/World.h declares
// ticklePrimitive(Primitive*, int).
// PARKED (472/472 bytes, first divergence insn 66 00645281): the only diff is the scheduling of the
// ticklePrimitive arguments (target `mov ecx, [edx+0x21c]; add eax, 0x228; push 0; push eax`, candidate pushes 0 before
// the add). Rejected: getFloorPrimitive() as the argument, a bool second parameter (false), a named Primitive* local.
// Rejected (measured with a scratch engine-world v8world/World.h): an inline one-argument
// `ticklePrimitive(Primitive* p) { ticklePrimitive(p, 0); }` called as ticklePrimitive(floorPart->getPrimitive())
// (472 B, the same insn-66 diff).
// Rejected: `if (PartInstance* floor = floorPart.get())` with floor->getPrimitive() as the argument: identical
// (472 B, the same insn-66 `push 0` / `add eax, 0x228` order).
void HumanoidState::preStep(float dt)
{
    PartInstance* oldFloor = floorPart.get();
    floorFound = false;
    floorPart.reset();
    floorTouchInWorld = G3D::Vector3::inf();
    value0c -= dt;

    setArmsFlag(query3());
    setLegsFlag(query4());
    setTorsoHeadFlag(query5());

    if (transitionTable[getStateType()][10] != 13 || transitionTable[getStateType()][11] != 13)
    {
        findFloor();
        if (floorPart)
        {
            humanoid->getWorld()->ticklePrimitive(floorPart->getPrimitive(), 0);
            if (oldFloor == floorPart.get())
            {
                previous = current;
                current = getFloorPrimitive()->getCoordinateFrame();
            }
            else
            {
                previous = getFloorPrimitive()->getCoordinateFrame();
                current = getFloorPrimitive()->getCoordinateFrame();
            }
        }
    }

    if (transitionTable[getStateType()][8] != 13 || transitionTable[getStateType()][9] != 13)
        floorFound = findClimbable(NULL);
}

// 00643660 (836 bytes, cdecl; analog name): the state factory. Jump table 00643974 for cases 0..11 in getStateType order
// (tests/record_native_humanoid_factory.py: allocation sizes 0xa0..0x114 and constructor RTTI per case); every case
// news its state with EH state = case index, and the default (EH state 0xc) news Running, whose tail case 6 shares.
HumanoidState* HumanoidState::create(int stateType, Humanoid* humanoid)
{
    switch (stateType)
    {
    case 0:  return new FallingDown(humanoid);          // 0xa0, 00666e30
    case 1:  return new GettingUp(humanoid);            // 0xa8, 00667e20
    case 2:  return new Jumping(humanoid);              // 0xa8, 00667c40
    case 3:  return new Freefall(humanoid);             // 0xc0, 00667810
    case 4:  return new Flying(humanoid);               // 0xa8, 006674b0
    case 5:  return new Landed(humanoid);               // 0xcc, 00643550
    case 6:  return new Running(humanoid);              // 0xcc, 00666ac0
    case 7:  return new RunningNoPhysics(humanoid);     // 0x114, 00667370
    case 8:  return new StrafingNoPhysics(humanoid);    // 0x114, 00667210
    case 9:  return new Climbing(humanoid);             // 0xcc, 006435a0
    case 10: return new Seated(humanoid);               // 0xa0, 00667010
    case 11: return new Dead(humanoid);                 // 0xa0, 00666d30
    default: return new Running(humanoid);              // 0xcc, 00666ac0
    }
}

// 00643280 (94 bytes, cdecl; analog name): new Running(humanoid) (0xcc, constructor 00666ac0). Caller
// Humanoid::onAncestorChanged 005db560 stores the result in currentState (+0x220) when the humanoid enters a world.
HumanoidState* HumanoidState::createDefault(Humanoid* humanoid)
{
    return new Running(humanoid);
}

}
}
struct __declspec(novtable) Thunk_0066ea90 : RBX::HUMAN::HumanoidState { ~Thunk_0066ea90(); };
Thunk_0066ea90::~Thunk_0066ea90() {}

namespace RBX
{
namespace HUMAN
{

bool HumanoidState::tipped() const
{
    if (getRatio() < 0.85f)
        return true;
    return false;
}

bool HumanoidState::upright() const
{
    if (getRatio() > 0.9f)
        return true;
    return false;
}

}
}

bool RBX::HUMAN::HumanoidState::hasCharacterPart() const
{
	return RBX::Humanoid::getCharacterFromHumanoid(humanoid)->findFirstChildOfType<RBX::PartInstance>() != NULL;
}

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

#define NATIVE_SIMJOB_PENDING  // RunningNoPhysics / StrafingNoPhysics (humanoid/HumanoidStates3.h, v8world/SimJob.h)

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

namespace RBX
{
	namespace HUMAN
	{

		void HumanoidState::transition(std::auto_ptr<HumanoidState>& state, float dt)
		{
			int current = state->getStateType();
			for (int i = 0; i < 17; ++i)
			{
				int next;
				if (GameSettings::singleton().funnyPhysics)
					next = 7;
				else
				{
					next = transitionTable[current][i];
					if (next == 13)
						continue;
				}
				if (next != current && state->canTransition(i))
				{
					Humanoid* owner = state->humanoid;
					state.reset();
					HumanoidState* created = create(next, owner);
					state.reset(created);
					created->preStep(dt);
					return;
				}
			}
		}

		void HumanoidState::stepState(std::auto_ptr<HumanoidState>& state, float dt, Controller* controller)
		{
			state->preStep(dt);
			transition(state, dt);
			state->onStep(dt, controller);
		}

	}
}
