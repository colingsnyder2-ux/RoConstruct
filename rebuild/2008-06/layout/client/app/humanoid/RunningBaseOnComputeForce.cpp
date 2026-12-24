// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include <G3D/Vector3.h>
#include <G3D/Matrix3.h>
#include <G3D/CoordinateFrame.h>

namespace RBX
{
	class Velocity
	{
	public:
		G3D::Vector3 linear, rotational;

		__declspec(noinline) Velocity() : linear(G3D::Vector3::zero()), rotational(G3D::Vector3::zero()) {}

		static const Velocity& zero()
		{
			static Velocity v;
			return v;
		}
	};

	struct PV
	{
		G3D::CoordinateFrame position;
		Velocity velocity;
	};

	struct SimBody
	{
		char opaque[12];
		PV pv;
		void accumulateForce(const G3D::Vector3&, const G3D::Vector3&);
	};

	struct Cofm
	{
		float getMass() const;
	};

	struct Body
	{
		char opaque[0x10];
		Body* root;
		char opaque14[0x28 - 0x14];
		Cofm* cofm;
		SimBody* simBody;
		char opaque30[0x8c - 0x30];
		float mass;
		char opaque90[4];
		G3D::CoordinateFrame frame;
		Velocity velocity;
		void updatePV() const;

		const G3D::CoordinateFrame& getCoordinateFrame() const
		{
			updatePV();
			return frame;
		}

		const Velocity& getVelocity() const
		{
			updatePV();
			return velocity;
		}

		G3D::Vector3 getBranchIBodyV3() const;
		const G3D::Vector3& getBranchTorque() const;
		const G3D::Vector3& getBranchForce() const;

		float getBranchMass() const { return cofm ? cofm->getMass() : mass; }

		void accumulateTorque(const G3D::Vector3&);
		void accumulateForceAtBranchCofm(const G3D::Vector3&);

		void accumulateForce(const G3D::Vector3& f, const G3D::Vector3& p)
		{
			SimBody* s = root->simBody;
			if (s)
				s->accumulateForce(f, p);
		}

		Body* getRoot() const { return root; }
	};

	struct Primitive
	{
		char opaque[0xa0];
		Body* body;
		char opaquea4[12];
		float friction;

		Body* getBody() const { return body; }

		float getFriction() const { return friction; }
	};

	struct Humanoid
	{
		char opaque[0x1b0];
		float walkRotationalVelocity;

		float getWalkRotationalVelocity() const { return walkRotationalVelocity; }

		Body* getTorsoBody();
		Body* getRootBody();
	};

	namespace HUMAN
	{
		G3D::Vector3 maxMoveAcceleration();
		G3D::Vector3 minMoveAcceleration();

		struct HumanoidState
		{
			char opaque[0x2c];
			G3D::Vector3 floorTouchInWorld;
			char opaque38[0xa0 - 0x38];
			Humanoid* getHumanoid() const;
			Primitive* getFloorPrimitive() const;
		};

		struct Balancing : HumanoidState
		{
			float kP, kD;
			void onComputeForce(float);
		};

		struct RunningBase : Balancing
		{
			G3D::Vector3 floorVelocity;
			float floorRotationalVelocity;
			G3D::Vector3 desiredVelocity;
			float desiredYRotationalVelocity, desiredAltitude;
			void onComputeForce(float);
		};

		__forceinline G3D::Vector3 clampMove(
		    const G3D::Vector3& low, const G3D::Vector3& high, const G3D::Vector3& value)
		{
			return value.clamp(low, high);
		}

		__forceinline void accumulateAtSimulation(
		    SimBody* body, const G3D::Vector3& force, const G3D::Vector3& position)
		{
			if (body)
				body->accumulateForce(force, position);
		}

		float kRunBaseTurnTorqueScale = 7500.0f;

		void RunningBase::onComputeForce(float dt)
		{
			Balancing::onComputeForce(dt);
			Body* torso = getHumanoid()->getTorsoBody();
			if (!torso)
				return;
			Body* root = getHumanoid()->getRootBody();
			if (!root)
				return;
			const Velocity& vel = root->getVelocity();
			float walkRotation = getHumanoid()->getWalkRotationalVelocity();
			float turnTorque =
			    ((walkRotation * 4.0f + desiredYRotationalVelocity) + floorRotationalVelocity - vel.rotational.y) *
			    root->getBranchIBodyV3().y * kRunBaseTurnTorqueScale;
			turnTorque -= root->getBranchTorque().y;
			float maxTorque = root->getBranchIBodyV3().y * 160000.0f;
			turnTorque = G3D::clamp(turnTorque, -maxTorque, maxTorque);
			root->accumulateTorque(G3D::Vector3(0, turnTorque, 0));
			Primitive* floor = getFloorPrimitive();
			float moveMass;
			if (!floor)
				moveMass = root->getBranchMass();
			else
			{
				float floorMass = floor->getBody()->getRoot()->getBranchMass();
				moveMass = std::min(root->getBranchMass(), floorMass);
				if (desiredAltitude != 0.0f)
				{
					const G3D::CoordinateFrame& torsoFrame = torso->getCoordinateFrame();
					const Velocity& rootVelocity = root->getVelocity();
					float altitudeAcceleration =
					    (desiredAltitude - torsoFrame.translation.y) * 10000.0f - rootVelocity.linear.y * 1250.0f;
					if (altitudeAcceleration > 0.0f)
					{
						const float currentAcceleration = root->getBranchForce().y / root->getBranchMass();
						if (currentAcceleration < altitudeAcceleration)
						{
							float upwardForce =
							    std::min(altitudeAcceleration - currentAcceleration, maxMoveAcceleration().y) *
							    moveMass;
							root->accumulateForceAtBranchCofm(G3D::Vector3(0, upwardForce, 0));
							Body* floorBody = floor->getBody();
							SimBody* simulation = floorBody->root->simBody;
							accumulateAtSimulation(simulation, G3D::Vector3(0, -upwardForce, 0), floorTouchInWorld);
						}
					}
				}
			}
			float desiredX = desiredVelocity.x + floorVelocity.x;
			float desiredZ = desiredVelocity.z + floorVelocity.z;
			const Velocity& branchVelocity = root->root->simBody ? root->root->simBody->pv.velocity : Velocity::zero();
			G3D::Vector3 currentAcceleration = root->getBranchForce() / root->getBranchMass();
			float accelX = (desiredX - branchVelocity.linear.x) * 1250.0f;
			float accelY = desiredVelocity.y > 0.0f ? (desiredVelocity.y - branchVelocity.linear.y) * 1250.0f
			                                        : currentAcceleration.y;
			float accelZ = (desiredZ - branchVelocity.linear.z) * 1250.0f;
			G3D::Vector3 limitedAcceleration = clampMove(minMoveAcceleration(), maxMoveAcceleration(),
			    G3D::Vector3(accelX, accelY, accelZ) - currentAcceleration);
			{
				G3D::Vector3 force = limitedAcceleration * moveMass;
				if (floor)
				{
					float friction = floor->getFriction();
					if (friction < 0.3f)
					{
						float scale = friction * friction;
						force.x *= scale;
						force.z *= scale;
					}
				}
				root->accumulateForceAtBranchCofm(force);
				if (floor)
				{
					Body* floorBody = floor->getBody();
					SimBody* simulation = floorBody->root->simBody;
					accumulateAtSimulation(simulation, -force, floorTouchInWorld);
				}
			}
		}

	}
}
