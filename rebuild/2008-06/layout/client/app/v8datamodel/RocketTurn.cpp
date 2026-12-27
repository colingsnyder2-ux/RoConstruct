// RocketTurn.cpp
// Rocket turning torque, with local vector and matrix math helpers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <math.h>
#include <intrin.h>

namespace G3D
{
	class Vector3
	{
	public:
		float x, y, z;

		Vector3() : x(0), y(0), z(0) {}

		Vector3(float a, float b, float c) : x(a), y(b), z(c) {}

		Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

		// Copies the vector components.
		Vector3& operator=(const Vector3& v)
		{
			x = v.x;
			y = v.y;
			z = v.z;
			return *this;
		}

		float& operator[](int i) { return ((float*)this)[i]; }

		const float& operator[](int i) const { return ((const float*)this)[i]; }

		Vector3 operator-(const Vector3& v) const { return Vector3(x - v.x, y - v.y, z - v.z); }

		// Adds another vector in place.
		Vector3& operator+=(const Vector3& v)
		{
			float oldX = x;
			_ReadWriteBarrier();
			x = oldX + v.x;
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

	class Matrix3
	{
	public:
		float elt[3][3];

		Matrix3() {}

		Matrix3(const Matrix3&);
		Matrix3 transpose() const;

		// Multiplies the matrix by a vector in double precision.
		Vector3 operator*(const Vector3& v) const
		{
			Vector3 kProd;
			for (int r = 0; r < 3; ++r)
			{
				double p0 = elt[r][0] * v[0];
				double p1 = elt[r][1] * v[1];
				double p2 = elt[r][2] * v[2];
				kProd[r] = static_cast<float>((p2 + p1) + p0);
			}
			return kProd;
		}
	};

	class CoordinateFrame
	{
	public:
		Matrix3 rotation;
		Vector3 translation;

		Vector3 vectorToObjectSpace(const Vector3& v) const { return rotation.transpose() * v; }

		Vector3 vectorToWorldSpace(const Vector3& v) const { return rotation * v; }
	};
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

	class Math
	{
	public:
		static G3D::Vector3 toDiagonal(const G3D::Matrix3&);
	};

	class Cofm
	{
	public:
		const G3D::Matrix3& getMoment() const;
	};
	class Body;

	class SimBody
	{
	public:
		Body* body;
		float dt;
		bool dirty;
		char unused[0x90 - 9];
		G3D::Vector3 torque;
	private:
		void update();
	public:

		// Adds torque to the body, updating it first if stale.
		void accumulateTorque(const G3D::Vector3& v)
		{
			if (dirty)
				update();
			torque += v;
		}
	};

	class Body
	{
	public:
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
	private:
		void updatePV() const;
	public:

		Body* getRoot() { return root; }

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

	class Rocket
	{
	public:
		char unused[0x178];
		float kTurnP, kTurnD;
		G3D::Vector3 maxTorque;

	private:
		G3D::Vector3 turn(Body*, const G3D::Vector3&);
	};

	// Applies limited proportional torque to turn the rocket toward a direction.
	G3D::Vector3 Rocket::turn(Body* body, const G3D::Vector3& targetDir)
	{
		G3D::Vector3 targetObjectSpace = body->getCoordinateFrame().vectorToObjectSpace(targetDir);
		Body* root = body->getRoot();
		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();
		float desiredTorqueX = targetObjectSpace.y * root->getBranchIBodyV3().x * kTurnP;
		float desiredTorqueY = -(targetObjectSpace.x * root->getBranchIBodyV3().y * kTurnP);
		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);
		if (fabs(desiredTorqueX - torqueBody.x) < root->getBranchIBodyV3().x * maxTorque.x)
			torqueBody.x = desiredTorqueX;
		else
			torqueBody.x += desiredTorqueX;
		if (fabs(desiredTorqueY - torqueBody.y) < root->getBranchIBodyV3().y * maxTorque.y)
			torqueBody.y = desiredTorqueY;
		else
			torqueBody.y += desiredTorqueY;
		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		torqueBody.x -= (root->getBranchIBodyV3().x * angVelBody.x) * kTurnD;
		torqueBody.y -= (root->getBranchIBodyV3().y * angVelBody.y) * kTurnD;
		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;
		root->accumulateTorque(addedTorque);
		return targetObjectSpace;
	}
}
