// Humanoid.h
// Declares Humanoid, WalkMode.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Instance.h"
#include "v8kernel/Connector.h"
#include "util/IControllable.h"
#include "util/IRenderable.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/ICharacterSubject.h"
#include "v8datamodel/Clothing.h"           // IModelModifier (defined there; see the Clothing.h comment)
#include "humanoid/HumanoidState.h"
#include "reflection/signal.h"
#include <boost/shared_ptr.hpp>
#include <memory>
#include <vector>

struct NativeHumanoid2008Layout;

namespace G3D
{
	class GCamera;
}

namespace RBX
{
	class World;
	class Body;
	class PartInstance;
	class ModelInstance;
	class ContactManager;
	class JointInstance;
	class Primitive;

	extern char sHumanoid[];

	class Humanoid : public DescribedCreatable<Humanoid, Instance, sHumanoid>,
					 public Connector,
					 public IControllable,
					 public IRenderable,
					 public ICharacterSubject,
					 public IModelModifier,
					 public Listener<RunService, Stepped>
	{
		friend struct ::NativeHumanoid2008Layout; // tests/NativeHumanoid2008Layout.cpp offset asserts
		friend class HUMAN::HumanoidState; // INFERRED: 00644670 reads the private flag byte +0x1e8 (imDead bit 1)

	private:
		enum WalkMode
		{
			HAS_PART,
			HAS_POINT,
			CLICK_TO_MOVE,
			DIRECTION_MOVE
		};

	private:
		float health;                                        // +0x1a8
		float maxHealth;                                     // +0x1ac
		float walkRotationalVelocity;                        // +0x1b0
		int walkTimer;                                       // +0x1b4
		WalkMode walkMode;                                   // +0x1b8
		boost::shared_ptr<PartInstance> walkToPart;          // +0x1bc
		G3D::Vector3 walkToPoint;                            // +0x1c4
		G3D::Vector3 walkDirection;                          // +0x1d0
		G3D::Vector3 targetPoint;                            // +0x1dc
		bool jump : 1;                                       // +0x1e8 bit 0
		bool imDead : 1;                                     //        bit 1
		bool hadHeadJoint : 1;                               //        bit 2
		bool sit : 1;                                        //        bit 3
		bool strafe : 1;                                     //        bit 4 (analog name)
		mutable boost::shared_ptr<PartInstance> head;        // +0x1ec
		mutable boost::shared_ptr<PartInstance> torso;       // +0x1f4
		mutable boost::shared_ptr<PartInstance> leftLeg;     // +0x1fc
		mutable boost::shared_ptr<PartInstance> rightLeg;    // +0x204
		mutable boost::shared_ptr<PartInstance> rightArm;    // +0x20c
		mutable boost::shared_ptr<PartInstance> leftArm;     // +0x214
		World* world;                                        // +0x21c
		std::auto_ptr<HUMAN::HumanoidState> currentState;    // +0x220

	public:
		Humanoid();                                          // 005db280
		virtual ~Humanoid();                                 // 005d7d20 (scalar deleting 005d8400)

	public:
		float getHealth() const { return health; }           // 005d74b0
		float getMaxHealth() const { return maxHealth; }     // 005d74c0
		// INFERRED: donor humanoid/Humanoid.h declares this inline helper; renderMultiplayer 005db878..005db884
		// divides +0x1a8 by +0x1ac directly, which is exactly this inline's codegen.
		float relativeHealth() const { return health / maxHealth; }
		G3D::Vector3 getWalkDirection() const { return walkDirection; }        // 005d74d0
		float getWalkRotationalVelocity() const { return walkRotationalVelocity; } // 005d7500
		const G3D::Vector3& getWalkToPoint() const { return walkToPoint; }     // 005d7510
		bool getJump() const { return jump; }                // 005d7520
		bool getSit() const { return sit; }                  // 005d7530
		// INFERRED: inline accessor of the imDead bit (no out-of-line copy); Seat::onEvent_seatTouched 0063cfb0 tests
		// the +0x1e8 flag byte with 0xa (imDead bit 1 | sit bit 3) next to getSit, i.e. !getDead() && !getSit().
		bool getDead() const { return imDead; }
		bool getStrafe() const { return strafe; }            // 005d7540 (analog name)
		const G3D::Vector3& getTargetPoint() const { return targetPoint; }     // 005d7550

		void setHealth(float value);                         // 005dbe70
		void setMaxHealth(float value);                      // 005dbf10
		void takeDamage(float amount);                       // 005dbf40 ("TakeDamage")
		void setWalkDirection(const G3D::Vector3& value);    // 005dbf80
		void setWalkRotationalVelocity(const float& value);  // 005dc090 (inline body below the class)
		void setWalkToPoint(const G3D::Vector3& value);      // 005dc0c0
		void setWalkToPart(PartInstance* value);             // 005dc150
		void setJump(bool value);                            // 005dc270
		void setStrafe(bool value);                          // 005dc230 (analog name)
		void setSit(bool value);                             // 005dc2b0
		void setTargetPoint(const G3D::Vector3& value);      // 005dc2f0
		void setTorso(PartInstance* value);                  // 005dc600
		void moveTo(const G3D::Vector3& worldPosition, PartInstance* part);   // 005dc3d0
		void moveTo2(G3D::Vector3 worldPosition, boost::shared_ptr<Instance> part); // 005dca00 ("MoveTo")
		G3D::Vector3 updateWalkDirection();                  // 005d9c10
		void setLeftLeg(PartInstance* value);                // 005dc480
		void setRightLeg(PartInstance* value);               // 005dc540
		PartInstance* getWalkToPart() const { return walkToPart.get(); }

		PartInstance* getHead() const;                       // 005d8a10
		PartInstance* getTorso() const;                      // 005d8b10
		PartInstance* getLeftLeg() const;                    // 005d8c10
		PartInstance* getRightLeg() const;                   // 005d8d10
		PartInstance* getLeftArm() const;                    // 005d8e10
		PartInstance* getRightArm() const;                   // 005d8f10
		// 005d76d0 (127 bytes, thiscall; callers only MovingNoPhysicsBase 0066edc0 / 0066f070): uncached
		// dynamic_cast<PartInstance*>(getParent()->findFirstChildByName("Torso")), no parent test. Analog name (the donor
		// has no such member).
		PartInstance* getTorsoSlow() const;                  // 005d76d0 (analog name)

		// Embedded Primitive of each limb (part + 0x228, else NULL): 18-byte bodies `call getX; test; add eax, 0x228`.
		Primitive* getTorsoPrimitive() const;                // 005d90a0 (inlined in onEvent 005dc740)
		Primitive* getLeftLegPrimitive() const;              // 005d90c0
		Primitive* getRightLegPrimitive() const;             // 005d90e0
		Primitive* getHeadPrimitive() const;                 // 005d9100 (inlined in checkForJointDeath 005dc6c0)
		Primitive* getLeftArmPrimitive() const;              // 005d9120 (getLeftArm 005d8e10; HumanoidState::setArmsFlag 00643c20)
		Primitive* getRightArmPrimitive() const;             // 005d9140 (getRightArm 005d8f10; HumanoidState::setArmsFlag 00643c20)
		// Torso body (part + 0x2c8, the embedded Primitive's body +0xa0) and its root (Body +0x10).
		Body* getTorsoBody();                                // 005d9160 (19 bytes)
		Body* getRootBody();                                 // 005d9180 (30 bytes; called by RunningBase::onComputeForce 00666550)
		// Donor name and body (tools/rbxgs humanoid/Humanoid.cpp): Math::getHeading 005de650 of the torso lookVector, else 0.
		float getTorsoHeading() const;                       // 005d91a0 (105 bytes; MovingNoPhysicsBase::onStep 0066f2c0)

		World* getWorld() const { return world; }
		G3D::CoordinateFrame getTopOfHead() const;                            // 005d76a0
		G3D::CoordinateFrame getRightArmGrip() const;                         // 005d7a30
		// 005d7a90 (registry placeholder func_005d7a90; caller Tool::computeDesiredState 005fd460): openrbx / donor
		// humanoid/Humanoid.h findRightArm (getParent()->findFirstChildByName("Right Arm") 00557950, no cast code).
		PartInstance* findRightArm() const;                                   // 005d7a90
		JointInstance* findRightShoulder() const;                             // 005d9010
		void checkForJointDeath();                                            // 005dc6c0 (called by onEvent 005dc740)
		void buildJoints();                                                   // 005d9340 (donor humanoid/Humanoid.h; caller
		                                                                      //   Player::loadCharacter, PlayerCharacter.cpp)

	private:
		// 005db4c0 (151 bytes, thiscall, no arguments; only caller onAncestorChanged 005db560 after the kernel insert):
		// ServiceProvider::find<Workspace> 00491e50, then for the local character only (findLocalCharacter 0049aca0 +
		// findModifierOfType<Humanoid> 005d8690) a CUSTOM_CAMERA (Camera +0x1d4 == 5) subject check through
		// ICameraOwner::getCamera (Workspace +0x288, slot 1), Camera::getCameraSubject 005cc420 / setCameraSubject 005cde10.
		// Donor name (tools/rbxgs humanoid/Humanoid.cpp, which also sets the limbs' render importance; the 2008 body does not).
		void onLocalHumanoidEnteringWorkspace();
		// 005db680 (734 bytes, thiscall, `ret 8`; only caller render2d 005db960 with Workspace::getGCamera through
		// ICameraOwner slot 2). Donor name (declared in tools/rbxgs humanoid/Humanoid.h; the donor has no body).
		void renderMultiplayer(Adorn* adorn, const G3D::GCamera& camera);
		// 005d9db0 (thiscall, one vector reference, `ret 4`): fills the vector with the character's primitives; only
		// caller HumanoidState::onFloorStep 006444f0 (native-classes/HumanoidState.cpp, HumanoidState is a friend).
		// Donor name, signature and access (tools/rbxgs humanoid/Humanoid.h: private). Declaration only.
		void getPrimitives(std::vector<Primitive*>& primitives);

	public:
		// Dynamic initializers 007f6840 and 007f6870..007f6950 (in this order); names after the donor.
		static Reflection::SignalDesc<Humanoid, void(void)> event_Died;       // 0097a37c
		static Reflection::SignalDesc<Humanoid, void(float)> event_Running;   // 0097a504
		static Reflection::SignalDesc<Humanoid, void(float)> event_Climbing;  // 0097a58c
		static Reflection::SignalDesc<Humanoid, void(bool)> event_Jumping;    // 0097a5fc
		static Reflection::SignalDesc<Humanoid, void(bool)> event_FreeFalling; // 0097a47c
		static Reflection::SignalDesc<Humanoid, void(bool)> event_GettingUp;  // 0097a630
		static Reflection::SignalDesc<Humanoid, void(bool)> event_Strafing;   // 0097a348
		static Reflection::SignalDesc<Humanoid, void(bool)> event_FallingDown; // 0097a2f4
		static Reflection::SignalDesc<Humanoid, void(bool)> event_Seated;     // 0097a558

	public:
		static ModelInstance* getCharacterFromHumanoid(Humanoid* humanoid);   // 005d7670
		static PartInstance* getHeadFromCharacter(const ModelInstance* character); // 005d75a0
		static Humanoid* modelIsCharacter(const Instance* testModel);         // 005d9a20
		static Humanoid* getLocalHumanoidFromContext(const Instance* context); // 005d9bb0
		// 005d7990: cdecl static (arg at [esp+4], plain ret via tail jmp to getHeadFromCharacter 005d75a0 after
		// Network::Players::findLocalCharacter 0049aca0); body in HumanoidLocalHead.cpp.
		static PartInstance* getLocalHeadFromContext(const Instance* context);
		static void renderWaypoint(Adorn* adorn, const G3D::Vector3& waypoint); // 005d7750

	private:
		// Instance
		virtual bool askSetParent(const Instance* instance) const;            // slot 3, 005d7640
		virtual void onAncestorChanged(const AncestorChanged& event);         // slot 4, 005db560
		virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider); // 12
		// Connector
		virtual void computeForce(const float dt, bool throttling);           // 005d80e0
		virtual bool canThrottle() const { return false; }                    // 0060a2f0
		virtual Body* getBody(int i);                                         // 005d9310
		// IControllable
		virtual bool isControllable() const { return true; }                  // 00565950
		// IRenderable
		virtual bool shouldRender2d() const { return true; }                  // 00565950
		virtual bool shouldRender3dAdorn() const { return true; }             // 00565950
		virtual void render2d(Adorn* adorn);                                  // 005db960
		virtual void render3dAdorn(Adorn* adorn);                             // 005d9c30
		// ICharacterSubject / ICameraSubject / ILocation
		virtual void getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
		{
			getIgnorePrims(primitives);                                       // 005d7fe0
		}
		virtual const G3D::CoordinateFrame getLocation() const;               // 005d9210 (vtordisp thunk 005d9300)
		virtual ContactManager* getContactManager();                          // 005d77b0
		virtual void tellCameraNear(float distance);                          // 005d9df0
		G3D::Vector3 getIntendedMovementVector(bool setWalkMode);             // 005d9a50
		bool hasWalkToPoint(G3D::Vector3& worldPosition) const;               // 005d79b0
		virtual G3D::Vector3 getIntendedMovementVector();                     // 005d9bf0
		virtual float getIntendedRotationAboutYAxis();                        // 005d80c0
		virtual void cameraSetWalkOrientation(float rad, bool noAdjust);      // 005dc7f0
		// Listener<RunService, Stepped>
		virtual void onEvent(const RunService* source, Stepped event);        // 005dc740
	public:
		virtual void getIgnorePrims(std::vector<const Primitive*>& ignore);   // 005db9e0
	};

	extern Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity; // 0097a2d8 (defined in Humanoid2008.cpp)

	// 005dc090 (43 bytes): compare with +0x1b0, store, raisePropertyChanged 0040db00 with 0097a2d8. Inline in the header:
	// cameraSetWalkOrientation 005dc7f0 inlines it twice (`add ecx, -0x14c; fcom [ecx + 0x1b0]` on the noAdjust path), and
	// the out-of-line copy at 005dc090 is the one the WalkRotationalVelocity descriptor binds (Humanoid2008.cpp).
	inline void Humanoid::setWalkRotationalVelocity(const float& value)
	{
		if (walkRotationalVelocity != value)
		{
			walkRotationalVelocity = value;
			raisePropertyChanged(propWalkRotationalVelocity);
		}
	}
}

#include <G3D/Vector3.h>

namespace RBX
{
	namespace HUMAN
	{
		G3D::Vector3 maxMoveForce();   // 00666350 (analog name): (1000, 10000, 1000)
		G3D::Vector3 minMoveForce();   // 006663a0 (analog name): (-1000, 0, -1000)
	}
}
