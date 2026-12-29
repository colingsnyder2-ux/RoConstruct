// Body.h
// A body of the physics kernel, with its position, velocity and mass.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Vector3.h>
#include <G3D/Matrix3.h>
#include <G3D/CoordinateFrame.h>
#include "util/IndexArray.h"
#include "util/Quaternion.h"
#include "v8kernel/Link.h"      // donor; no Body include, 2008 layout (Link() 00613d20: body +0x4; setMeInParent 00614380
                                // / setParent 006148e1 write link->body at +0x4 through setBody)
#include "util/PV.h"
#include "v8kernel/KernelIndex.h"
#include "util/Math.h"

namespace RBX
{
	class Body;
	class Link;

	class SimBody
	{

	private:
		void update();                                    // 00658d20
		void updateIfDirty()
		{
			if (dirty)
				update();
		}

	public:
		Body* body;                                       // +0x0
		float dt;                                         // +0x4  (Kernel insertBody 005fb0e0 / removeBody 005fb110)
		bool dirty;                                       // +0x8
		PV pv;                                            // +0xc
		Quaternion qOrientation;                          // +0x54
		G3D::Vector3 angMomentum;                         // +0x64
		G3D::Vector3 momentRecip;                         // +0x70
		float massRecip;                                  // +0x7c
		float constantForceY;                             // +0x80
		G3D::Vector3 force;                               // +0x84
		G3D::Vector3 torque;                              // +0x90
		G3D::Vector3 impulse;                             // +0x9c (analog name)
		G3D::Vector3 rotImpulse;                          // +0xa8 (analog name)

		SimBody(Body* body);                              // 00658ae0
		~SimBody();                                       // folded empty body 0047d410 (Body::~Body 00614af9)

		void step();                                      // 00658fb0
		PV getOwnerPV();                                  // 00658ca0
		void makeDirty()
		{
			dirty = true;
		}
		void accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos);   // 00612fb0 (out of line)
		// 00629bb0 (out of line, 167 bytes, `ret 8`; its copy lies in the ClickDetector range): the accumulateForce
		// 00612fb0 shape on the impulse accumulators, impulse +0x9c += _impulse and rotImpulse +0xa8 += (worldPos -
		// pv.position.translation).cross(_impulse) after updateIfDirty 00658d20. Caller: MovingNoPhysicsBase 0066eb90
		// (0066ec85) through the inline Body::accumulateImpulse. No donor or registry name (placeholder func_00629bb0).
		void accumulateImpulse(const G3D::Vector3& _impulse, const G3D::Vector3& worldPos);   // 00629bb0 (INFERRED: analog name)
		void accumulateRotImpulse(const G3D::Vector3& v)
		{
			updateIfDirty();
			rotImpulse += v;
		}
		void accumulateTorque(const G3D::Vector3& _torque)   // inline in Body::accumulateTorque 006060b0
		{
			updateIfDirty();
			torque += _torque;
		}
		void accumulateForceCofm(const G3D::Vector3& _force)   // inline in Body::accumulateForceAtBranchCofm 0062e140
		{                                                   // (force +0x84 after updateIfDirty 00658d20)
			updateIfDirty();
			force += _force;
		}
		void resetAccumulators()                          // out-of-line COMDAT 00613e80 (Body::step 0061421e)
		{
			updateIfDirty();
			force = G3D::Vector3(0.0f, constantForceY, 0.0f);
			torque = G3D::Vector3(0.0f, 0.0f, 0.0f);
			impulse = G3D::Vector3(0.0f, 0.0f, 0.0f);
			rotImpulse = G3D::Vector3(0.0f, 0.0f, 0.0f);
		}
	};

	class Cofm
	{

	private:
		Body* body;                                       // +0x0
		mutable bool dirty;                               // +0x4
		mutable G3D::Vector3 cofmInBody;                  // +0x8
		mutable float mass;                               // +0x14
		mutable G3D::Matrix3 moment;                      // +0x18

		void updateIfDirty() const;                       // 0065ff20

	public:
		Cofm(Body* body);                                 // 0065fef0
		bool getIsDirty() const                           // makeCofmDirty 00613f7a reads +0x4
		{
			return dirty;
		}
		void makeDirty()                                  // makeCofmDirty 00613fa0 stores +0x4 = 1
		{
			dirty = true;
		}
		const G3D::Vector3& getCofmInBody() const;        // 00660160
		const float getMass() const;                      // 0065ff10
		const G3D::Matrix3& getMoment() const;            // 00660170
	};

	class Body : public KernelIndex
	{
		// INFERRED: the 2007 openrbx v8kernel/Body.h declares both friends; the KernelData leaf-body helpers and Kernel::insert/removeBody
		// (005faed0..005fb110, measured IDENTICAL in batch 46) read the private leafBodyIndex +0x4 / numConnectors +0x8 / simBody +0x2c.
		friend class Kernel;
		friend class KernelData;

	private:
		int& getIndex()                                   // IndexArray accessor of index +0x18
		{
			return index;
		}
		int& getLeafBodyIndex()                           // INFERRED: IndexArray accessor of leafBodyIndex +0x4 (KernelData leafBodies)
		{
			return leafBodyIndex;
		}

		int leafBodyIndex;                                // +0x4  (analog name; KernelData body array at +0xc)
		int numConnectors;                                // +0x8  (analog name; Kernel insert/removeConnector)
		bool unreadFlag;                                  // +0xc  (constructor store only)
		Body* root;                                       // +0x10
		Body* parent;                                     // +0x14
		int index;                                        // +0x18
		IndexArray<Body, &Body::getIndex> children;       // +0x1c
		Cofm* cofm;                                       // +0x28
		SimBody* simBody;                                 // +0x2c
		bool canThrottle;                                 // +0x30
		Link* link;                                       // +0x34
		G3D::CoordinateFrame meInParent;                  // +0x38
		G3D::Matrix3 moment;                              // +0x68
		float mass;                                       // +0x8c
		mutable int stateIndex;                           // +0x90
		mutable PV pv;                                    // +0x94

		static Body* worldBody;                           // 0097bec4 (initWorldBody 00614b40, getWorldBody 00614bb0)

		void updatePV() const;                            // 00599360
		void makeCofmDirty();                             // 00613f70
		void onChildAdded(Body* child);                   // 006147f0
		void onChildRemoved(Body* child);                 // 00614760
		__declspec(noinline) Body* calcRoot();            // 00613ef0 (called, not inlined, by setParent 00614958)
		void resetRoot(Body* newRoot);                    // 00614530
		static void initWorldBody();                      // 00614b40 (boost::call_once target)

	public:
		Body();                                           // 006149c0
		~Body();                                          // 00614ac0

		static Body* getWorldBody();                      // 00614bb0
		static int getNextStateIndex();                   // 00613f20 (out of line: Link() 00613d20 calls it)
		void advanceStateIndex();                         // 00613f40

		// KernelData bodies IndexArray accessor (donor v8kernel/Body.h, public inline): kernelIndex +0x0 is read and
		// written inline by Kernel::removeBody 005fb110 (`mov eax, [edi]` ... `mov [edx], eax`, then -1 into [edi]); no
		// out-of-line copy is called.
		int& getKernelIndex()
		{
			return kernelIndex;
		}
		Body* getParent() const
		{
			return parent;
		}
		Link* getLink() const                             // donor v8kernel/Body.h inline; TreeStage 00669560 tests +0x34
		{
			return link;
		}
		Body* getRoot()
		{
			return root;
		}
		float getMass() const
		{
			return mass;
		}
		float getBranchMass() const                       // inline: Cofm::updateIfDirty 0065ff20 and getBranchIWorldAtPoint
		{                                                 // 006145e0 inline it; the out-of-line COMDAT is 00613f00
			return cofm ? cofm->getMass() : mass;
		}
		int numChildren() const
		{
			return children.size();
		}
		Body* getChild(int i)
		{
			return children[i];
		}
		const bool getCanThrottle() const
		{
			return canThrottle;
		}
		void setCanThrottle(bool value)                   // inline: HumanoidState::setLimbFlag 006431b0 stores +0x30
		{                                                 // directly (donor v8kernel/Body.h public inline)
			canThrottle = value;
		}
		const G3D::Vector3& getCofmOffset() const         // inline in SimBody::getOwnerPV 00658ca0 (00658ca7..00658ce3:
		{                                                 // Cofm::getCofmInBody 00660160 or the Vector3::zero() static)
			return cofm ? cofm->getCofmInBody() : G3D::Vector3::zero();
		}
		int getStateIndex() const                         // donor v8kernel/Body.h inline (openrbx Body.h shape): inlined by
		{                                                 // Link::getChildInParent 00613d60 (call updatePV 00599360 on
			updatePV();                                   // the parent, then `mov edi, [edi + 0x90]`)
			return stateIndex;
		}
		const PV& getPVUnsafe() const                     // no updatePV: Point::step 0064dc93 reads pv +0x94 directly
		{                                                 // (analog name)
			return pv;
		}
		const PV& getPV() const
		{
			updatePV();
			return pv;
		}
		const G3D::CoordinateFrame& getCoordinateFrame() const
		{
			updatePV();
			return pv.position;
		}
		const Velocity& getVelocity() const
		{
			updatePV();
			return pv.velocity;
		}
		const G3D::Vector3& getPos() const
		{
			updatePV();
			return pv.position.translation;
		}
		G3D::Matrix3 getIBody() const
		{
			updatePV();
			return moment;
		}
		G3D::Matrix3 getIWorld() const
		{
			return Math::momentToWorldSpace(getIBody(), pv.position.rotation);
		}
		G3D::Matrix3 getBranchIBody() const
		{
			return cofm ? cofm->getMoment() : moment;
		}
		G3D::Vector3 getBranchIBodyV3() const             // out-of-line COMDAT 0062e100: Cofm::getMoment 00660170 or moment
		{                                                 // +0x68, Matrix3 copy 00513220, Math::toDiagonal 005ddbb0
			return Math::toDiagonal(getBranchIBody());
		}
		G3D::Matrix3 getBranchIWorld() const
		{
			updatePV();
			return Math::momentToWorldSpace(getBranchIBody(), pv.position.rotation);
		}

		void setParent(Body* newParent);                  // 006148b0
		void setPv(const PV& _pv);                        // 00613fb0
		void setVelocity(const Velocity& worldVelocity);  // 00614040
		void setMass(float _mass);                        // 006140b0
		void setMoment(const G3D::Matrix3& _momentInBody);   // 00614110
		void setMeInParent(const G3D::CoordinateFrame& _meInParent);   // 006142d0
		void setMeInParent(Link* _link);                  // 00614380
		void step(bool throttling);                       // 00614200 (`ret 4`: the step time is SimBody::dt)
		SimBody* getRootSimBody() const { return root->simBody; }   // INFERRED: 2007 v8kernel/Body.h name; RunningBase::onComputeForce 00666550 loads it before the force
		void accumulateForce(const G3D::Vector3& force, const G3D::Vector3& worldPos)   // inline in Point::forceToBody
		{                                                 // 0064dc70 (SimBody::accumulateForce 00612fb0)
			SimBody* simBody = root->simBody;
			if (simBody)
				simBody->accumulateForce(force, worldPos);
		}
		// inline in MovingNoPhysicsBase 0066eb90 (0066ec55..0066ec85: body +0xa0 reloaded, root +0x10 -> simBody +0x2c,
		// null test, then SimBody::accumulateImpulse 00629bb0), the accumulateForce wrapper shape above.
		void accumulateImpulse(const G3D::Vector3& impulse, const G3D::Vector3& worldPos)   // INFERRED: analog name
		{
			SimBody* simBody = root->simBody;
			if (simBody)
				simBody->accumulateImpulse(impulse, worldPos);
		}
		void accumulateRotImpulse(const G3D::Vector3& v)
		{
			SimBody* simBody = root->simBody;
			if (simBody)
				simBody->accumulateRotImpulse(v);
		}
		// Inline in SleepStage::changeAssemblyState 0064ae90 (0064af0a..0064af20) / onAssemblyAdded 0064aff0 / wakeEvent
		// 0064b5e0 / recursiveWakeEvent 0064b6d0: root +0x10 -> simBody +0x2c, null test, then SimBody::resetAccumulators
		// 00613e80 (the accumulateForce wrapper shape above). INFERRED: analog name (donor Body::resetAccumulators).
		void resetAccumulators()
		{
			SimBody* simBody = root->simBody;
			if (simBody)
				simBody->resetAccumulators();
		}
		void accumulateTorque(const G3D::Vector3& torque) // out-of-line COMDAT 006060b0 (Connector unit): root +0x10
		{                                                 // and simBody +0x2c loaded once (006060b4 `mov esi, [eax+0x2c]`)
			SimBody* simBody = root->simBody;
			if (simBody)
				simBody->accumulateTorque(torque);
		}
		void accumulateForceAtBranchCofm(const G3D::Vector3& force)   // out-of-line COMDAT 0062e140 (BodyMover range)
		{
			SimBody* simBody = root->simBody;
			if (simBody)
				simBody->accumulateForceCofm(force);
		}
		const G3D::Vector3& getBranchForce() const        // out-of-line COMDAT 0062e2a0: root +0x10 -> simBody +0x2c ->
		{                                                 // force +0x84, else the Vector3::zero() static 0096f044
			if (root->simBody)
				return root->simBody->force;
			else
				return G3D::Vector3::zero();
		}
		const G3D::Vector3& getBranchTorque() const       // out-of-line COMDAT 0062e2e0: torque +0x90, else Vector3::zero()
		{
			if (root->simBody)
				return root->simBody->torque;
			else
				return G3D::Vector3::zero();
		}
		const Velocity& getBranchVelocity() const         // inline in RunningBase::onComputeForce 006667d2..00666818: root
		{                                                 // +0x10 -> simBody +0x2c -> pv.velocity +0x3c, else the
			if (root->simBody)                            // Velocity::zero() static 0097d568 (guard 0097d580, Velocity()
				return root->simBody->pv.velocity;        // 00614170) (analog name)
			else
				return Velocity::zero();
		}
		void setCoordinateFrame(const G3D::CoordinateFrame& worldCord);   // 00614400

		G3D::Vector3 getBranchCofmPos() const;            // 00614480
		G3D::CoordinateFrame getBranchCofmCoordinateFrame() const;        // 006144e0
		G3D::Matrix3 getIWorldAtPoint(const G3D::Vector3& point) const;   // 00614560
		G3D::Matrix3 getBranchIWorldAtPoint(const G3D::Vector3& point) const;   // 006145e0
		float kineticEnergy() const;                      // 00614670
	public:
		int getDepth() const;   // INFERRED: 005e7370, placeholder name (identity tier), body byte-proved (Inferred_005e7370.cpp)
	};
}
