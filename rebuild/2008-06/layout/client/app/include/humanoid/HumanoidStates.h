// HumanoidStates.h
// Declares concrete humanoid state classes (Balancing, Running, Freefall, Seated, Dead, MovingNoPhysicsBase, etc.).
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "humanoid/HumanoidState.h"
#include "util/Name.h"
#include "v8world/SimJob.h"
#include <G3D/Vector3.h>
#include <boost/signals/connection.hpp>

namespace RBX {
class PhysicsService;
namespace HUMAN {
// Balancing (RTTI .?AVBalancing@HUMAN@RBX@@: HumanoidState at +0, HitTestFilter at +4).
// - primary vtable 0084d0dc, HitTestFilter vtable 0084d0d4 (filterResult 006432e0 inherited).
// - constructor 0066e660 (thiscall, ret 0xc): calls HumanoidState(Humanoid*) 00643e00,
//   stores the two float arguments at +0xa0 and +0xa4.
// - slot 6 is the base's scalar deleting destructor 00643d10 (implicit destructor).
// - slot 8 0066e6a0 overrides onComputeForce and reads +0xa0 (negated, torque gain) and
//   +0xa4 (scales the angular-velocity term).
// Shared intermediate base for Freefall, Flying, Jumping and GettingUp (other groups).
class Balancing : public HumanoidState {
public:
    const float kP;                                      // +0xa0
    const float kD;                                      // +0xa4

    Balancing(Humanoid* humanoid, float kP, float kD);   // 0066e660
    virtual void onComputeForce(float dt);               // slot 8, 0066e6a0
};

// RunningBase (RTTI .?AVRunningBase@HUMAN@RBX@@ : Balancing).
// - primary vtable 0084cc38, HitTestFilter vtable 0084cc30.
// - constructor 00666980 calls Balancing(humanoid, 300.0f [0084cc5c], 50.0f [00819ba4]),
//   zeroes the nine floats +0xa8..+0xc8 and fires Humanoid::event_Running (0097a504) with 0.
// - destructor 006663f0 (vptr stores, then ~HumanoidState); deleting destructor 00666520.
// - onStep 00666410 stores +0xc8 (00643360 result), Vector3 +0xa8 and float +0xb4 (linear and
//   rotational.y of the Velocity returned by 00643a70), Vector3 +0xb8 (computeWalkVelocity) and +0xc4 = 0.
// - slots 3/4 return false (0060a2f0); slot 7 00643400 returns +0xc4. Allocation size of the leaves is 0xcc (factory 00643660).
class RunningBase : public Balancing {
public:
    G3D::Vector3 floorVelocity;                          // +0xa8
    float floorRotationalVelocity;                       // +0xb4
    G3D::Vector3 desiredVelocity;                        // +0xb8
    float desiredYRotation;                              // +0xc4
    float desiredAltitude;                               // +0xc8

    RunningBase(Humanoid* humanoid);                     // 00666980
    virtual ~RunningBase();                              // 006663f0, deleting 00666520
    virtual void onStep(float dt, Controller* controller); // slot 1, 00666410
    virtual bool query3() const { return false; }        // slot 3, 0060a2f0 (folded)
    virtual bool query4() const { return false; }        // slot 4, 0060a2f0 (folded)
    virtual float getIntendedRotationAboutYAxis() const; // slot 7, 00643400
    virtual void onComputeForce(float dt);               // slot 8, 00666550
};

// Named<RunningBase, sX> template arguments (RTTI $1?sRunning@23@3QBDB etc.).
extern const char sRunning[];                            // 0084cc68 "Running"
extern const char sLanded[];                             // 0084cc70 "Landed"
extern const char sClimbing[];                           // 0084cc78 "Climbing"

// Running : Named<RunningBase, sRunning>. vtable 0084cc94/0084cc8c, ctor 00666ac0
// (value0c = 0.25f [0084cc84]), getName 00666b00, onStep 00666b20, getStateType 6 (005cb9d0).
class Running : public Named<RunningBase, sRunning> {
public:
    Running(Humanoid* humanoid);                         // 00666ac0
    virtual void onStep(float dt, Controller* controller); // slot 1, 00666b20
    virtual int getStateType() const { return 6; }       // slot 2, 005cb9d0 (folded)
};

// Landed : Named<RunningBase, sLanded>. vtable 0084ac9c/0084ac94, ctor 00643550
// (value0c = 0.45f [0084acc0]), getName 00643ed0, onStep inherited (00666410),
// getStateType 5 (007359e0).
class Landed : public Named<RunningBase, sLanded> {
public:
    Landed(Humanoid* humanoid);                          // 00643550
    virtual int getStateType() const { return 5; }       // slot 2, 007359e0 (folded)
};

// Climbing : Named<RunningBase, sClimbing>. vtable 0084acd0/0084acc8, ctor 006435a0,
// getName 00643ef0, onStep 00666bc0 (fires event_Climbing 0097a58c), getStateType 9 (0064cac0).
class Climbing : public Named<RunningBase, sClimbing> {
public:
    Climbing(Humanoid* humanoid);                        // 006435a0
    virtual void onStep(float dt, Controller* controller); // slot 1, 00666bc0
    virtual int getStateType() const { return 9; }       // slot 2, 0064cac0 (folded)
};

extern const char sFreefall[];                           // 0084ce88 "Freefall"
extern const char sFlying[];                             // 0084ce40 "Flying"
extern const char sJumping[];                            // 0084ced8 "Jumping"
extern const char sGettingUp[];                          // 0084cf18 "GettingUp"

// Freefall : Named<Balancing, sFreefall> (RTTI .?AVFreefall@HUMAN@RBX@@, 6 bases).
// - primary vtable 0084cea0, HitTestFilter vtable 0084ce98 (filterResult 006432e0 inherited).
// - constructor 00667810: Balancing(humanoid, 300.0f [0084cc5c], 50.0f [00819ba4]); zero
//   floats +0xac, +0xb0, +0xb4..+0xbc (+0xa8 is not initialized); fires
//   Humanoid::event_FreeFalling(true); saves head friction (PartInstance::getFriction
//   00598d50) to +0xb0 and torso friction to +0xac, then sets both parts' friction to 0
//   (PartInstance::setFriction 0059e090).
// - destructor 00667930 fires event_FreeFalling(false) and restores +0xb0 (head) and +0xac
//   (torso); deleting destructor 00667a20. Allocation size 0xc0 (factory 00643660).
// - onStep 00667510 stores controller->getValue(RIGHT_LEFT_INPUT) * 6.0f [0084ce80] at +0xa8
//   and the computeWalkVelocity() result at +0xb4..+0xbc.
// - onComputeForce 006675d0 calls Balancing::onComputeForce 0066e6a0 and reads +0xa8 and
//   +0xb4..+0xbc (Body/Cofm/SimBody layouts pending).
// - slots 3/4 0060a2f0 (return false), slot 5 inherited (true), getStateType 3 (005e2790).
class Freefall : public Named<Balancing, sFreefall> {
public:
    float desiredYRotationalVelocity;                    // +0xa8
    float torsoFriction;                                 // +0xac
    float headFriction;                                  // +0xb0
    G3D::Vector3 desiredVelocity;                        // +0xb4

    Freefall(Humanoid* humanoid);                        // 00667810
    virtual ~Freefall();                                 // 00667930, deleting 00667a20
    virtual void onStep(float dt, Controller* controller); // slot 1, 00667510
    virtual int getStateType() const { return 3; }       // slot 2, 005e2790 (folded)
    virtual bool query3() const { return false; }        // slot 3, 0060a2f0 (folded)
    virtual bool query4() const { return false; }        // slot 4, 0060a2f0 (folded)
    virtual void onComputeForce(float dt);               // slot 8, 006675d0
};

// Flying : Named<Balancing, sFlying> (RTTI .?AVFlying@HUMAN@RBX@@).
// - primary vtable 0084ce54, HitTestFilter vtable 0084ce4c.
// - constructor 006674b0: Balancing(humanoid, 300.0f, 50.0f) and the two vptr stores only.
//   Allocation size 0xa8 (factory 00643660). Slot 6 is the base's deleting destructor
//   00643d10 (implicit destructor, identical code).
// - slot 8 is 0070bdf0 (ret 4): Flying replaces Balancing::onComputeForce with an empty body;
//   Jumping's onComputeForce 00667a40 calls it directly. getStateType 4 (006fa3f0).
class Flying : public Named<Balancing, sFlying> {
public:
    Flying(Humanoid* humanoid);                          // 006674b0
    virtual int getStateType() const { return 4; }       // slot 2, 006fa3f0 (folded)
    virtual void onComputeForce(float dt);               // slot 8, 0070bdf0 (folded empty)
};

// Jumping : Named<Flying, sJumping> (RTTI .?AVJumping@HUMAN@RBX@@, 8 bases).
// - primary vtable 0084ceec, HitTestFilter vtable 0084cee4.
// - constructor 00667c40: Flying(humanoid) 006674b0, value0c = 0.5f [00819bac], fires
//   Humanoid::event_Jumping(true). Allocation size 0xa8 (no members of its own).
// - destructor 00667cd0 fires event_Jumping(false); deleting destructor 00667d60.
// - onComputeForce 00667a40 calls Flying::onComputeForce, tests flag11 and uses Body/Cofm/
//   SimBody. Slots 3/4 return false, getStateType 2 (0077d810).
class Jumping : public Named<Flying, sJumping> {
public:
    Jumping(Humanoid* humanoid);                         // 00667c40
    virtual ~Jumping();                                  // 00667cd0, deleting 00667d60
    virtual int getStateType() const { return 2; }       // slot 2, 0077d810 (folded)
    virtual bool query3() const { return false; }        // slot 3, 0060a2f0 (folded)
    virtual bool query4() const { return false; }        // slot 4, 0060a2f0 (folded)
    virtual void onComputeForce(float dt);               // slot 8, 00667a40
};

// GettingUp : Named<Balancing, sGettingUp> (RTTI .?AVGettingUp@HUMAN@RBX@@).
// - primary vtable 0084cf30, HitTestFilter vtable 0084cf28.
// - constructor 00667e20: Balancing(humanoid, 5000.0f [00826de0], 300.0f [0084cc5c]), fires
//   Humanoid::event_GettingUp(true) through the stored humanoid. Allocation size 0xa8.
// - destructor 00667ec0 fires event_GettingUp(false); deleting destructor 00667f50.
// - slot 8 inherited from Balancing (0066e6a0); slots 3/4 return false; getStateType 1 (007286a0).
class GettingUp : public Named<Balancing, sGettingUp> {
public:
    GettingUp(Humanoid* humanoid);                       // 00667e20
    virtual ~GettingUp();                                // 00667ec0, deleting 00667f50
    virtual int getStateType() const { return 1; }       // slot 2, 007286a0 (folded)
    virtual bool query3() const { return false; }        // slot 3, 0060a2f0 (folded)
    virtual bool query4() const { return false; }        // slot 4, 0060a2f0 (folded)
};

extern const char sSeated[];                             // 0084cd40 "Seated"
extern const char sDead[];                               // 0084cccc "Dead"
extern const char sFallingDown[];                        // 0084ccc0 "FallingDown"

// Seated : Named<HumanoidState, sSeated> (RTTI .?AVSeated@HUMAN@RBX@@, 5 bases).
// - primary vtable 0084cd54, HitTestFilter vtable 0084cd4c (filterResult 006432e0 inherited).
// - constructor 00667010: HumanoidState(humanoid), fires Humanoid::event_Seated(true)
//   (descriptor 0097a558, name "Seated") through the argument, then setLimbFlag(true).
// - destructor 006670b0 fires event_Seated(false) through the out-of-line humanoid getter
//   00793d50; deleting destructor 00667140. Allocation size 0xa0 (factory 00643660).
// - onStep inherited (00458e90); slots 3/4 return false (0060a2f0), slot 5 true;
//   getStateType 10 (006670a0).
class Seated : public Named<HumanoidState, sSeated> {
public:
    Seated(Humanoid* humanoid);                          // 00667010
    virtual ~Seated();                                   // 006670b0, deleting 00667140
    virtual int getStateType() const { return 10; }      // slot 2, 006670a0
    virtual bool query3() const { return false; }        // slot 3, 0060a2f0 (folded)
    virtual bool query4() const { return false; }        // slot 4, 0060a2f0 (folded)
};

// Dead : Named<HumanoidState, sDead> (RTTI .?AVDead@HUMAN@RBX@@).
// - primary vtable 0084cce0, HitTestFilter vtable 0084ccd8.
// - constructor 00666d30: HumanoidState(humanoid), then
//   Humanoid::getCharacterFromHumanoid(humanoid) 005d7670 and, when non-null,
//   ModelInstance::breakJoints 00584c00.
// - empty inline destructor: the deleting destructor 00666da0 stores the two vptrs and
//   calls ~HumanoidState 006435c0 (an implicit destructor skips the vptr stores). Allocation size 0xa0. Slots 3..5 keep true;
//   getStateType 11 (00666c40).
class Dead : public Named<HumanoidState, sDead> {
public:
    Dead(Humanoid* humanoid);                            // 00666d30
    virtual ~Dead() {}                                   // inlined into deleting 00666da0
    virtual int getStateType() const { return 11; }      // slot 2, 00666c40
};

// FallingDown : Named<HumanoidState, sFallingDown> (RTTI .?AVFallingDown@HUMAN@RBX@@).
// - primary vtable 0084cd10, HitTestFilter vtable 0084cd08.
// - constructor 00666e30: HumanoidState(humanoid), fires event_FallingDown(true)
//   (descriptor 0097a2f4, name "FallingDown") through the humanoid getter 00793d50,
//   then value0c = 3.0f [0081e380].
// - destructor 00666ec0 fires event_FallingDown(false); deleting destructor 00666f50.
//   Allocation size 0xa0 (no members of its own). Slots 3..5 keep true;
//   getStateType 0 (00416690, xor eax,eax).
class FallingDown : public Named<HumanoidState, sFallingDown> {
public:
    FallingDown(Humanoid* humanoid);                     // 00666e30
    virtual ~FallingDown();                              // 00666ec0, deleting 00666f50
    virtual int getStateType() const { return 0; }       // slot 2, 00416690 (folded)
};

extern const char sMovingNoPhysicsBase[];                // 0084d108 "MovingNoPhysicsBase"
extern const char sRunningNoPhysics[];                   // 0084cde0 "RunningNoPhysics"
extern const char sStrafingNoPhysics[];                  // 0084cd80 "StrafingNoPhysics"

// MovingNoPhysicsBase : Named<HumanoidState, sMovingNoPhysicsBase>, SimJob
// (RTTI .?AVMovingNoPhysicsBase@HUMAN@RBX@@, 7 bases: SimJob at +0xa0, its
// boost::noncopyable base at +0xa4).
// - primary vtable 0084d168 (9 slots), HitTestFilter vtable 0084d160, SimJob vtable 0084d150
//   (slot 0 compiler adjustor thunk 00667400 'sub ecx,0xa0; jmp 00667410'; slots 1 and 2 are
//   00667160 'add ecx,-0xa0; jmp 0066eaa0': SimJob overrides that tail-call a nonvirtual helper).
// - constructor 0066f070: HumanoidState(humanoid), SimJob() 005e50f0, zeroes
//   +0xc4/+0xc8 (shared_ptr), +0xcc, and the scoped_connection +0xd0 (+0xd4/+0xd8 px/pn,
//   +0xdc controlling flag, +0xe0 released flag); CoordinateFrame() 004782d0 at +0xe4;
//   stores shared_from(torso part) in +0xc4, copies its CoordinateFrame to +0xe4, stores
//   the PhysicsService found by ServiceProvider::find<PhysicsService>(humanoid) (0066f020; onAdded 005e8f70) in +0xcc and the
//   connection result of 004a3340 into +0xd0.
// - destructor 0066ee10: if (+0xc4) 0066ed50; ~scoped_connection 005954b0 (+0xd0);
//   shared_ptr release (+0xc4/+0xc8); inline ~SimJob (vptr 0083f72c, vector +0xb0/+0xa4);
//   ~HumanoidState 006435c0. Deleting destructor 00667410. Allocation size of the leaves 0x114.
// - onStep 0066f2c0 adds to the +0xe4 frame translation
//   (+0x108..+0x110). Slots 3..5 return false; getStateType 7 (0077d800, also inherited
//   by RunningNoPhysics).
// - 0066eaa0 (nonvirtual, this = MovingNoPhysicsBase): getHumanoid()->getTorsoPrimitive()
//   ? ->getAssembly() : 0; both SimJob overrides (00667160, identical code) return it.
class MovingNoPhysicsBase : public Named<HumanoidState, sMovingNoPhysicsBase>, public SimJob {
public:
    boost::shared_ptr<PartInstance> torso;               // +0xc4
    PhysicsService* physicsService;                      // +0xcc
    boost::signals::scoped_connection connection;        // +0xd0
    G3D::CoordinateFrame frame;                          // +0xe4

    MovingNoPhysicsBase(Humanoid* humanoid);             // 0066f070
    virtual ~MovingNoPhysicsBase();                      // 0066ee10, deleting 00667410
    virtual void onStep(float dt, Controller* controller); // slot 1, 0066f2c0
    virtual int getStateType() const { return 7; }       // slot 2, 0077d800
    virtual bool query3() const { return false; }        // slot 3, 0060a2f0 (folded)
    virtual bool query4() const { return false; }        // slot 4, 0060a2f0 (folded)
    virtual bool query5() const { return false; }        // slot 5, 0060a2f0 (folded)
    virtual Assembly* getAssemblyConst();                // SimJob slot 1, 00667160
    virtual Assembly* getAssembly();                     // SimJob slot 2, 00667160 (identical code)
    Assembly* getTorsoAssembly();                        // 0066eaa0
    void release();                                      // 0066ed50
    // 0066edc0 (33 bytes, thiscall, no arguments; analog name): bound by the constructor 0066f070 through
    // boost::bind(&MovingNoPhysicsBase::onTorsoAncestryChanged, this) (member pointer {0066edc0, 0}).
    void onTorsoAncestryChanged();                       // 0066edc0
    // 0066eb90 (259 bytes, thiscall, `ret 4`, analog name): only caller onStep 0066f2c0 (its last call). It lies in this
    // class's address run (0066eaa0 getTorsoAssembly .. 0066f2c0 onStep), not in the HumanoidState unit (00643xxx).
    // getRootBody 005d9180, getFloorPrimitive 00643d30, std::min of the two branch masses (Cofm::getMass 0065ff10 or
    // Body::mass +0x8c), Units::kmsAccelerationToRbx 00660180 of a function-local static (0, -9.81f, 0) (0097bec8, guard
    // 0097bed4), times dt and 0.5f, sent to the floor body's root SimBody 00629bb0 at floorTouchInWorld (+0x2c).
    void applyFloorImpulse(float dt);                    // 0066eb90
};

// RunningNoPhysics : Named<MovingNoPhysicsBase, sRunningNoPhysics> (9 bases).
// - vtables 0084ce10 / 0084ce08 / 0084cdf8; constructor 00667370: MovingNoPhysicsBase(humanoid),
//   then Humanoid::event_Running(0.0f) (0097a504) through the argument.
// - onStep 006672b0 forwards to MovingNoPhysicsBase::onStep 0066f2c0 (also StrafingNoPhysics'
//   slot 1: identical code). getStateType inherited (7). Implicit destructor: slot 6 is
//   00667410 (identical code to MovingNoPhysicsBase's deleting destructor).
class RunningNoPhysics : public Named<MovingNoPhysicsBase, sRunningNoPhysics> {
public:
    RunningNoPhysics(Humanoid* humanoid);                // 00667370
    virtual void onStep(float dt, Controller* controller); // slot 1, 006672b0
};

// StrafingNoPhysics : Named<MovingNoPhysicsBase, sStrafingNoPhysics> (9 bases).
// - vtables 0084cdb0 / 0084cda8 / 0084cd98; constructor 00667210: MovingNoPhysicsBase(humanoid),
//   then Humanoid::event_Strafing(false) (0097a348, name "Strafing") through the argument.
// - onStep 006672b0 (identical code), getStateType 8 (0063e420).
class StrafingNoPhysics : public Named<MovingNoPhysicsBase, sStrafingNoPhysics> {
public:
    StrafingNoPhysics(Humanoid* humanoid);               // 00667210
    virtual void onStep(float dt, Controller* controller); // slot 1, 006672b0 (folded)
    virtual int getStateType() const { return 8; }       // slot 2, 0063e420
};
}
}
