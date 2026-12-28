// Inactive typed candidate: four notifier bases proved by RTTI; trailing owned array still missing.
// Constructor and destructor do not yet match. No runtime/class-swap acceptance.
#pragma once
#include <set>
#include <boost/scoped_ptr.hpp>
#include <G3D/Array.h>
#include "v8world/IWorldStage.h"
#include "v8world/Primitive.h"
#include "util/IndexArray.h"
#include "util/Events.h"
#include "util/Profiling.h"

namespace RBX
{
	class Assembly;
	class Joint;
	class Contact;
	class MotorJoint;
	class Kernel;
	class ContactManager;
	class SleepStage;
	class JointStage;
	class CleanStage;
	class SimJobStage;
	class ClumpStage;
	class CollisionStage;

	// is this the right file for AutoJoin and AutoDestroy?
	struct AutoJoin
	{
		Joint* joint;
		AutoJoin(Joint* j) : joint(j) {}
	};

	struct AutoDestroy
	{
		Joint* joint;
		AutoDestroy(Joint* j) : joint(j) {}
	};

	struct AssemblyPhysicsOn { Primitive* primitive; };
	struct AssemblyPhysicsOff { Primitive* primitive; };

	class World : public Notifier<World, AutoJoin>, public Notifier<World, AutoDestroy>,
        public Notifier<World, AssemblyPhysicsOn>, public Notifier<World, AssemblyPhysicsOff>
	{
	private:
		float throttlePercentage; // Name provisional; original constructor initializes this real float to 100.
		ContactManager* contactManager;
#ifdef NATIVE_KERNEL_STAGE_NUMBERING
		// First 2008 stage (+0x88): World() 005ea920 news 0x10 and calls CleanStage(NULL, this) 0064a310;
		// onJointPrimitiveNulling 005e9240 / onJointPrimitiveSet 005e9250 tail-call CleanStage 0064a420 / 0064a460.
		// Only units that opt in to native-headers/variants/kernel-stages (2008 StageType numbering) see this type.
		CleanStage* jointStage;
#else
		JointStage* jointStage;
#endif
		G3D::Array<Primitive*> touch;
		G3D::Array<Primitive*> touchOther;
		bool inStepCode;
		bool inJointNotification;
		int worldStepId;
		IndexArray<Primitive, &Primitive::worldIndexFunc> primitives;
		G3D::Array<Primitive*> movingPrimitives; // INFERRED: World() 005ea920 zeroes an Array at +0xb8 (element type and name)
		std::set<Joint*> breakableJoints; // +0xc4
		int numJoints;
		int numContacts;
		int numLinkCalls;
		G3D::Array<Primitive*> tempPrimitives;
        boost::scoped_ptr<Profiling::CodeProfiler> profilingWorldStep;
        boost::scoped_ptr<Profiling::CodeProfiler> profilingPreStep;
        boost::scoped_ptr<Profiling::CodeProfiler> profilingAssemblyStep;
        boost::scoped_ptr<Profiling::CodeProfiler> profilingUiStep;
        boost::scoped_ptr<Profiling::CodeProfiler> profilingPreStepInner;
        boost::scoped_ptr<Profiling::CodeProfiler> profilingBroadphase;
	public:
		static bool disableEnvironmentalThrottle;
  
	public:
		void createJoints(Primitive* p);
	private:
		void createJoints(Primitive* p, std::set<Primitive*>* ignoreGroup);
	public:
		void destroyJoints(Primitive* p);
	private:
		void destroyJoints(Primitive* p, std::set<Primitive*>* ignoreGroup);
		void destroyJoint(Joint*);
		void removeFromBreakable(Joint* j);
		void doBreakJoints();
		void sub_005e9550(int unused); // INFERRED: placeholder names, as in v8world/World2008.h
		void sub_005e9bb0();

	public:
		enum EThrottle
		{
			DefaultAuto,
			Disabled,
			Random,
			Always
		};
		static EThrottle environmentalThrottle; // 0097ac54

	private:
	public:
		World();
		virtual ~World();
	public:
		void assertNotInStep()
		{
			RBXASSERT(!inStepCode);
		}
		void assertInStep()
		{
			RBXASSERT(inStepCode);
		}
		void addedBodyForce();
		void setCanThrottle(bool value);
		ContactManager& getContactManager()
		{
			return *contactManager;
		}
		ClumpStage* getClumpStage();
		const CollisionStage* getCollisionStage() const;
		CollisionStage* getCollisionStage();
		const SleepStage* getSleepStage() const;
		SleepStage* getSleepStage();
		SimJobStage& getSimJobStage();
		const Kernel& getKernel() const;
		Kernel& getKernel();
		const G3D::Array<Primitive*>& getTouch() const
		{
			return touch;
		}
		const G3D::Array<Primitive*>& getTouchOther() const
		{
			return touchOther;
		}
		void computeFallen(G3D::Array<Primitive*>& fallen) const;
		const G3D::Array<Primitive*>& getPrimitives() const 
		{
			return this->primitives.underlyingArray();
		}
		float step(float desiredInterval); // the browser build defines this form
		float step(float desiredInterval, unsigned int unused, bool moveBodiesTest); // 005e9fd0 (`ret 0xc`); INFERRED: names of the last two
		void update();
		void reset()
		{
			assertNotInStep();
			worldStepId = 0;
		}
		int getWorldStepId();
		void insertPrimitive(Primitive* p);
		void removePrimitive(Primitive* p);
		void ticklePrimitive(Primitive* p);
		void ticklePrimitive(Primitive* p, bool value); // 005e9410 (`ret 8`; v8world/World2008.h declares the same)
		void joinAll();
		void createJointsToWorld(const G3D::Array<Primitive*>&);
		void destroyJointsToWorld(const G3D::Array<Primitive*>&);
		void insertJoint(Joint*);
		void removeJoint(Joint*);
		int getMetric(IWorldStage::MetricType) const;
		int getNumBodies() const;
		int getNumPoints() const;
		int getNumConstraints() const;
		int getNumHashNodes() const;
		int getMaxBucketSize() const;
		int getNumLinkCalls() const
		{
			return numLinkCalls;
		}
		int getNumContacts() const
		{
			return numContacts;
		}
		int getNumJoints() const
		{
			return numJoints;
		}
		int getNumPrimitives() const
		{
			return primitives.size();
		}
		const Profiling::CodeProfiler& getProfileWorldStep() const;
		Profiling::CodeProfiler& getProfileWorldStep()
		{
			return *profilingWorldStep;
		}
		const Profiling::CodeProfiler& getProfileBroadphase() const;
		const Profiling::CodeProfiler& getProfileUiStep() const;
		void onPrimitiveAddedAnchor(Primitive* p);
		void onPrimitiveRemovingAnchor(Primitive* p);
		void onPrimitiveExtentsChanged(Primitive* p);
		void onAssemblyExtentsChanged(Assembly* a);
		void onPrimitiveContactParametersChanged(Primitive* p);
		void onPrimitiveCanCollideChanged(Primitive* p);
		void onPrimitiveCanSleepChanged(Primitive* p);
		void onPrimitiveGeometryTypeChanged(Primitive* p);
		void onPrimitiveTouched(Primitive* touchP, Primitive* touchOtherP);
		void onMotorAngleChanged(MotorJoint* m);
		void onJointPrimitiveNulling(Joint* j, Primitive* p);
		void onJointPrimitiveSet(Joint* j, Primitive* p);
		void insertContact(Contact* c);
		void destroyContact(Contact* c);
		int get_78();
		int get_7c();
		void stepPhysics(class Assembly* assembly);
		void processGeometry(class Geometry* geometry, class Filter* filter);
	};
}
