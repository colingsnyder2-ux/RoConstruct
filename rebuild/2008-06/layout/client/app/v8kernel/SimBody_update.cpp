// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast (bare cl, no forced includes)
// SimBody::update (2008-06 00658d20): exact against the shipped binary.
// KernelIndex, SimBody and Body are declared locally, as the body was proved against them: KernelIndex has
// four fields (kernelIndex, indexAt4, pointerAt8, flagAtC) and SimBody a float scalarAt4 at +4, which the shared v8kernel headers lack.
#include <G3D/Vector3.h>
#include <G3D/Matrix3.h>
#include <G3D/CoordinateFrame.h>
#include "util/indexarray.h"
#include "util/Quaternion.h"
#include "v8kernel/Link.h"
#include "util/PV.h"
#include "v8kernel/Cofm.h"
#include "util/math.h"
#include "util/debug.h"
namespace RBX {
	class Body;
	class SimBody
	{
		private:
		  void clearAccumulators();
		  void update();
		  void updateIfDirty()
		  {
			if (dirty)
				update();
		  }
		public:
			Body *body;
            float scalarAt4; 
			bool dirty;
			PV pv;
			Quaternion qOrientation;
			G3D::Vector3 angMomentum;
			G3D::Vector3 momentRecip;
			float massRecip;
			float constantForceY;
			G3D::Vector3 force;
			G3D::Vector3 torque;
			__forceinline void SimBody::unkSimInline(float fNum);
			SimBody(RBX::Body* body);
			~SimBody();
			void step(float dt);
			void makeDirty() {dirty = true;};
			bool getDirty() const {return dirty;};
			PV getOwnerPV();
			const PV& getPV() {return pv;}
			void accumulateForceCofm(const G3D::Vector3& _force)
			{
				updateIfDirty();
				force += _force;	
			};
			inline static G3D::Vector3 accumulateInline(const G3D::Vector3& _force, const G3D::Vector3& pvWorld, const G3D::Vector3& worldPos)
			{
				G3D::Vector3 temp = worldPos - pvWorld;
				return temp.cross(_force);
			}
			void accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
			{
				updateIfDirty();
				force += _force;
				torque += accumulateInline(_force, pv.position.translation, worldPos);
			}
			void accumulateTorque(const G3D::Vector3& _torque)
			{
				updateIfDirty();
				torque += _torque;	
			}
			void SimBody::resetAccumulators()
			{
				updateIfDirty();
				force = G3D::Vector3(0.0f, constantForceY, 0.0f);
				torque = G3D::Vector3(0.0f, 0.0f, 0.0f);
			}
			const G3D::Vector3& getForce() const {return force;}
			const G3D::Vector3& getTorque() const {return torque;}
			void matchDummy();
	};
}
namespace RBX{
	class KernelIndex
	{
		public:
			int kernelIndex;
            int indexAt4;
            void* pointerAt8;
            bool flagAtC; 
			KernelIndex::KernelIndex():kernelIndex(-1), indexAt4(-1), pointerAt8(0), flagAtC(false) {}
			KernelIndex::~KernelIndex() {do { if ( RBX::Debugable::assertAction == RBX::Debugable::CrashOnAssert ) if ( !(kernelIndex == -1) ) RBX::Debugable::doCrash();; } while (0);}
	};
}
namespace RBX {
	class Body : KernelIndex
	{
		private:
			int& getIndex() {return index;};
			Body *root;
			Body *parent;
			int index;
			IndexArray<RBX::Body, &getIndex> children;
			Cofm *cofm;
			SimBody *simBody;
			bool canThrottle;
			RBX::Link *link;
			G3D::CoordinateFrame meInParent;
			G3D::Matrix3 moment;
			float mass;
			mutable int stateIndex;
			mutable PV pv;
			const RBX::SimBody* getRootSimBody() {return getRoot()->simBody;};
			void resetRoot(RBX::Body* newRoot);
			bool validateParentCofmDirty();
			const G3D::CoordinateFrame& getMeInParent() const
			{
				do { if ( RBX::Debugable::assertAction == RBX::Debugable::CrashOnAssert ) if ( !(getParent()) ) RBX::Debugable::doCrash();; } while (0);
				return getLink() ? getLink()->getChildInParent() : meInParent;
			}
			void updatePV() const;
			void onChildAdded(RBX::Body* child);
			void onChildRemoved(RBX::Body* child);
			const RBX::Body* calcRootConst() const;
			__declspec(noinline) Body* Body::calcRoot()
			{
				return (getParent() ? getParent()->calcRoot() : this);
			}
			void matchDummy();
		public:
			int& getKernelIndex() {return kernelIndex;}
			Body();
			~Body();
			void step(float, bool);
			bool cofmIsClean();
			void makeCofmDirty();
			void advanceStateIndex();
			void makeStateDirty();
			int getStateIndex() const
			{
				updatePV();
				return stateIndex;
			}
			int numChildren() const {return children.size();}
			RBX::Body* getChild(int index) {return children[index];} 
			inline RBX::Body* getParent() const
			{
				return parent;
			}
			RBX::Link* getLink() const {return link;}
			const RBX::Body* getRootConst() const {return root;}
			RBX::Body* getRoot() {return root;}
			const G3D::Vector3& getCofmOffset() const
			{
				if (cofm)
				{
					return cofm->getCofmInBody();
				}
				else
				{
					return G3D::Vector3::zero();
				}
			}
			G3D::CoordinateFrame getMeInDescendant(const RBX::Body* descendant) const;
			G3D::CoordinateFrame getMeInRoot() const;
			float getMass() const {return mass;}
			G3D::Matrix3 getIBody() const
			{
				updatePV();
				return moment;
			}
			G3D::Vector3 getIBodyV3() const;
			G3D::Matrix3 getIWorld() const
			{
				return Math::momentToWorldSpace(getIBody(), pv.position.rotation);
			}
			G3D::Matrix3 getIWorldAtPoint(const G3D::Vector3& point) const;
			float getBranchMass() const
			{
				return (cofm ? cofm->getMass() : mass);
			}
			G3D::Matrix3 getBranchIBody() const
			{
				return cofm ? cofm->getMoment() : moment;
			}
			G3D::Vector3 getBranchIBodyV3() const
			{
				return Math::toDiagonal(getBranchIBody());
			}
			G3D::Matrix3 getBranchIWorld() const
			{
				updatePV();
				return Math::momentToWorldSpace(getBranchIBody(), pv.position.rotation);
			}
			G3D::Matrix3 getBranchIWorldAtPoint(const G3D::Vector3& point) const;
			G3D::Vector3 getBranchCofmPos() const;
			G3D::CoordinateFrame getBranchCofmCoordinateFrame() const;
			const G3D::Vector3& getPos() const
			{
				updatePV();
				return cofm->getCofmInBody();
			}
			const G3D::CoordinateFrame& getCoordinateFrame() const
			{
				updatePV();
				return pv.position;
			}
			const RBX::Velocity& getVelocity() const
			{
				updatePV();
				return pv.velocity;
			}
			const RBX::PV& getPV() const
			{
				updatePV();
				return pv;
			}
			const bool getCanThrottle() const {return this->canThrottle;}
			void accumulateForceAtCofm(const G3D::Vector3&);
			void accumulateForceAtBranchCofm(const G3D::Vector3& force)
			{
				do { if ( RBX::Debugable::assertAction == RBX::Debugable::CrashOnAssert ) if ( !(root == this) ) RBX::Debugable::doCrash();; } while (0);
				if (root->simBody)
					root->simBody->accumulateForceCofm(force);
			}
			void accumulateForce(const G3D::Vector3& force, const G3D::Vector3& worldPos)
			{
				SimBody* simBody = root->simBody;
				if (simBody)
					simBody->accumulateForce(force, worldPos);
			}
			void accumulateTorque(const G3D::Vector3& torque)
			{
				if (root->simBody)
					root->simBody->accumulateTorque(torque);
			}
			void resetAccumulators()
			{
				if (root->simBody)
					root->simBody->resetAccumulators();
			}
			const G3D::Vector3& getBranchForce() const
			{
				if (root->simBody)
					return root->simBody->force;
				else
					return G3D::Vector3::zero();
			}
			const G3D::Vector3& getBranchTorque() const
			{
				if (root->simBody)
					return root->simBody->torque;
				else
					return G3D::Vector3::zero();
			}
			void setParent(Body* newParent);
			void setMeInParent(RBX::Link*);
			void setMeInParent(const G3D::CoordinateFrame& _meInParent);
			void setMass(float _mass);
			__declspec(noinline) void setMoment(const G3D::Matrix3& _momentInBody) 
			{
				if (moment != _momentInBody)
				{
					makeCofmDirty();
					moment = _momentInBody;
				}
			}
			void setPv(const PV& _pv);
			void setCoordinateFrame(const G3D::CoordinateFrame& worldCord);
			void setVelocity(const RBX::Velocity& worldVelocity);
			void setCanThrottle(bool value)
			{
				canThrottle = value;
			}
			float kineticEnergy() const;
			float potentialEnergy() const;
			static int getNextStateIndex();
			static Body* getWorldBody();
	};
}
#include "v8kernel/Constants.h"
#include "util/Units.h"
namespace RBX
{


G3D::Vector3 vecUnkPercent(G3D::Vector3& input)
{
	return G3D::Vector3(1.0f / input.x, 1.0f / input.y, 1.0f / input.z);
}
float precentInline(float fNum)
{
	return 1.0f / fNum;
}
inline void Quaternion::normalize()
{
	*this *= 1.0f / magnitude();
}
__forceinline void SimBody::unkSimInline(float fNum)
{
	massRecip = 1.0f / fNum;
	momentRecip = vecUnkPercent(Math::toDiagonal(body->getBranchIBody()));
}
void SimBody::update()
{ float roc_dd0 = 0; float roc_dd1 = 0; float roc_dd2 = 0;
	{
		const G3D::Vector3 cofmOffset = body->getCofmOffset();
		pv = body->getPV().pvAtLocalOffset(cofmOffset);
	}
	qOrientation = Quaternion::Quaternion(pv.position.rotation);
	qOrientation.normalize();
	angMomentum = pv.velocity.rotational * body->getBranchIWorld();
	float _mass = body->getBranchMass();
	unkSimInline(_mass);
	constantForceY = body->getBranchMass() * Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y;
	dirty = false;
}
}
