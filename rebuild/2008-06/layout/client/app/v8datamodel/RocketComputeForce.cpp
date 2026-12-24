// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <math.h>
#include <intrin.h>
#include "v8kernel/KernelIndex.h"
#include "v8tree/Instance.h"
#include "util/RunStateOwner.h"

namespace G3D
{
	class Vector3
	{
	public:
		float x, y, z;

		Vector3() : x(0), y(0), z(0) {}

		Vector3(float a, float b, float c) : x(a), y(b), z(c) {}

		Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

		Vector3& operator=(const Vector3& v)
		{
			x = v.x;
			y = v.y;
			z = v.z;
			return *this;
		}

		float& operator[](int i) { return ((float*)this)[i]; }

		const float& operator[](int i) const { return ((const float*)this)[i]; }

		float squaredMagnitude() const { return x * x + y * y + z * z; }

		float dot(const Vector3& v) const
		{
			double p0 = x * v.x;
			double p1 = y * v.y;
			double p2 = z * v.z;
			return static_cast<float>((p2 + p1) + p0);
		}

		Vector3 direction() const
		{
			float n = squaredMagnitude();
			float inv = 1.0f / sqrtf(n);
			return (*this) * inv;
		}

		Vector3 fastDirection() const
		{
			float n = x * x + y * y + z * z;
			float inv = 1.0f / sqrtf(n);
			return Vector3(x * inv, y * inv, z * inv);
		}

		Vector3 operator*(float f) const { return Vector3(x * f, y * f, z * f); }

		Vector3 operator/(float) const;

		Vector3 operator+(const Vector3& v) const { return Vector3(x + v.x, y + v.y, z + v.z); }

		Vector3& operator-=(const Vector3& v)
		{
			x -= v.x;
			y -= v.y;
			z -= v.z;
			return *this;
		}

		Vector3 clamp(const Vector3&, const Vector3&) const;

		Vector3 operator-(const Vector3& v) const { return Vector3(x - v.x, y - v.y, z - v.z); }

		Vector3& operator+=(const Vector3& v)
		{
			x += v.x;
			y += v.y;
			z += v.z;
			return *this;
		}

		static const Vector3& zero()
		{
			static Vector3 v(0, 0, 0);
			return v;
		}
	};

	struct Matrix3
	{
		float elt[3][3];

		Matrix3() {}

		Matrix3(const Matrix3&);
		Matrix3 transpose() const;

		Vector3 operator*(const Vector3& v) const
		{
			Vector3 kProd;
			for (int r = 0; r < 3; ++r)
				kProd[r] = elt[r][0] * v[0] + elt[r][1] * v[1] + elt[r][2] * v[2];
			return kProd;
		}
	};

	class CoordinateFrame
	{
	public:
		Matrix3 rotation;
		Vector3 translation;
		Vector3 pointToWorldSpace(const Vector3&) const;

		Vector3 vectorToObjectSpace(const Vector3& v) const { return rotation.transpose() * v; }

		Vector3 vectorToWorldSpace(const Vector3& v) const { return rotation * v; }
	};
}

inline G3D::Vector3 operator*(float f, const G3D::Vector3& v)
{
	return v * f;
}

namespace RBX
{
	struct Velocity
	{
		G3D::Vector3 linear, rotational;
	};

	struct PV
	{
		G3D::CoordinateFrame position;
		Velocity velocity;
	};

	struct Math
	{
		static G3D::Vector3 toDiagonal(const G3D::Matrix3&);
		static bool fixDenorm(G3D::Vector3&);
	};

	struct Cofm
	{
		const G3D::Matrix3& getMoment() const;
		float getMass() const;
	};
	struct Body;

	struct SimBody
	{
		Body* body;
		float dt;
		bool dirty;
		char unused[0x84 - 9];
		G3D::Vector3 force, torque;
		void update();

		void accumulateTorque(const G3D::Vector3& v)
		{
			if (dirty)
				update();
			torque += v;
		}
	};

	struct Body
	{
		char prefix[0x10];
		Body* root;
		char unused[0x28 - 0x14];
		Cofm* cofm;
		SimBody* simBody;
		char unused2[0x68 - 0x30];
		G3D::Matrix3 moment;
		float mass;
		int stateIndex;
		PV pv;
		void updatePV() const;

		Body* getRoot() { return root; }

		float getBranchMass() const { return cofm ? cofm->getMass() : mass; }

		const G3D::Vector3& getBranchForce() const
		{
			return root->simBody ? root->simBody->force : G3D::Vector3::zero();
		}

		void accumulateForceAtBranchCofm(const G3D::Vector3&);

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

		const G3D::Vector3& getBranchTorque() const
		{
			return root->simBody ? root->simBody->torque : G3D::Vector3::zero();
		}

		G3D::Matrix3 getBranchIBody() const { return cofm ? cofm->getMoment() : moment; }

		G3D::Vector3 getBranchIBodyV3() const { return Math::toDiagonal(getBranchIBody()); }

		void accumulateTorque(const G3D::Vector3& v)
		{
			if (root->simBody)
				root->simBody->accumulateTorque(v);
		}
	};

	// The target directly loads the Body link from the locked PartInstance at2c8.
	struct PartInstance
	{
		char unobserved[0x2c8];
		Body* body;
		const G3D::CoordinateFrame& getCoordinateFrame() const;
	};

	struct Connector : KernelIndex
	{
		virtual ~Connector();
		virtual void computeForce(float, bool) = 0;
		virtual bool canThrottle() const;
		virtual bool getBroken();
		virtual float potentialEnergy();
	};
	struct RunService;

	struct World;

	struct BodyMover : Instance, Connector, Listener<RunService, Stepped>
	{
		World* world;
		boost::weak_ptr<PartInstance> part;
	};

	struct Rocket : BodyMover
	{
		bool active;
		boost::shared_ptr<PartInstance> target;
		G3D::Vector3 targetOffset;
		float targetRadius;
		bool firedEvent;
		float maxThrust, kThrustP, kThrustD, maxSpeed, kTurnP, kTurnD;
		G3D::Vector3 maxTorque;
		float cartoonFactor;
		virtual void computeForce(float, bool);
		G3D::Vector3 turn(Body*, const G3D::Vector3&);
	};

	void Rocket::computeForce(const float dt, bool throttling)
	{
		float roc_f0 = 0;
		float roc_f1 = 0;
		float roc_f2 = 0;
		float roc_f3 = 0;
		if (!active)
			return;

		Body* body = part.lock()->body;

		G3D::Vector3 targetPos =
		    target.get() ? target->getCoordinateFrame().pointToWorldSpace(targetOffset) : targetOffset;
		G3D::Vector3 targetDelta = targetPos - body->getCoordinateFrame().translation; // fabricated name, may change
		G3D::Vector3 pAccel, targetDir;
		targetDir = targetDelta.direction();
		pAccel = targetDelta * kThrustP;
		Body* root = body->getRoot();

		G3D::Vector3 force = pAccel * root->getBranchMass();

		if (root->getVelocity().linear.squaredMagnitude() > maxSpeed * maxSpeed)
		{
			G3D::Vector3 dir = root->getVelocity().linear.direction();
			float dotProduct = dir.dot(force);
			if (dotProduct > 0.0f)
			{
				force -= dir * dotProduct;
				force -= root->getBranchMass() * (root->getVelocity().linear - maxSpeed * dir) / dt;
			}
		}

		G3D::Vector3 adjustedVelocity =
		    (root->getBranchMass() * kThrustD) * root->getVelocity().linear; // fabricated name, may change
		force -= adjustedVelocity;

		force -= body->getBranchForce();

		Math::fixDenorm(force);

		force = force.clamp(
		    G3D::Vector3(-maxThrust, -maxThrust, -maxThrust), G3D::Vector3(maxThrust, maxThrust, maxThrust));

		root->accumulateForceAtBranchCofm(force);

		G3D::Vector3 unitForce = force.squaredMagnitude() > 0.000001f
		                             ? force.fastDirection()
		                             : G3D::Vector3::zero();                    // fabricated name, may change
		G3D::Vector3 forceCartoon = unitForce * (1.0f - cartoonFactor);         // fabricated name, may change
		G3D::Vector3 newDirection = forceCartoon + (targetDir * cartoonFactor); // fabricated name, may change
		turn(body, newDirection.direction());
	}

}

typedef char body_pv_offset[offsetof(RBX::Body, pv) == 0x94 ? 1 : -1];
typedef char bodymover_size[sizeof(RBX::BodyMover) == 0x148 ? 1 : -1];
typedef char rocket_active_offset[offsetof(RBX::Rocket, active) == 0x148 ? 1 : -1];
typedef char rocket_target_offset[offsetof(RBX::Rocket, target) == 0x14c ? 1 : -1];
typedef char rocket_gain_offset[offsetof(RBX::Rocket, kTurnP) == 0x178 ? 1 : -1];
typedef char rocket_cartoon_offset[offsetof(RBX::Rocket, cartoonFactor) == 0x18c ? 1 : -1];
