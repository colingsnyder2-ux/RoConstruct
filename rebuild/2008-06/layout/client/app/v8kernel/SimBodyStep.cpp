// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <math.h>
#include <G3D/Vector3.h>
#include <G3D/Matrix3.h>
#include "util/PV.h"

namespace G3D
{
	struct Matrix3;

}

namespace RBX
{

	struct Quaternion
	{
		float x, y, z, w;
		Quaternion(const G3D::Matrix3&);

		Quaternion(const G3D::Vector3& v, float f) : x(v.x), y(v.y), z(v.z), w(f) {}

		Quaternion(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}

		Quaternion operator*(const Quaternion& other) const
		{
			return Quaternion(w * other.x + x * other.w + y * other.z - z * other.y,
			    w * other.y + y * other.w + z * other.x - x * other.z,
			    w * other.z + z * other.w + x * other.y - y * other.x,
			    w * other.w - x * other.x - y * other.y - z * other.z);
		}

		Quaternion operator*(float f) const { return Quaternion(x * f, y * f, z * f, w * f); }

		Quaternion& operator+=(const Quaternion& q)
		{
			x += q.x;
			y += q.y;
			z += q.z;
			w += q.w;
			return *this;
		}

		void toRotationMatrix(G3D::Matrix3&) const;
		Quaternion& operator=(const Quaternion&);

		float magnitude() const { return sqrtf(x * x + y * y + z * z + w * w); }

		Quaternion& operator*=(float f)
		{
			x = f * x;
			y = f * y;
			z = f * z;
			w = f * w;
			return *this;
		}

		void normalize() { *this *= 1.0f / magnitude(); }
	};

	struct Body;

	struct SimBody
	{
		Body* body;
		float dt;
		bool dirty;
		char padding[3];
		PV pv;
		Quaternion qOrientation;
		G3D::Vector3 angMomentum, momentRecip;
		float massRecip, constantForceY;
		G3D::Vector3 force, torque, impulse, angularImpulse;
		void update();

		void updateIfDirty()
		{
			if (dirty)
				update();
		}

		const PV& getPV() const { return pv; }

		void step();
	};

	G3D::Vector3 __cdecl computeRotVel(const G3D::Matrix3&, const G3D::Vector3&, const G3D::Vector3&);

	void SimBody::step()
	{
		float dd1 = 0;
		float dd2 = 0;
		static G3D::Vector3 denormFix(9.9999997e-21f, 9.9999997e-21f, 9.9999997e-21f);
		updateIfDirty();
		angMomentum *= 0.99980003f;
		angMomentum += angularImpulse + torque * dt;
		pv.velocity.rotational = computeRotVel(getPV().position.rotation, momentRecip, angMomentum) + denormFix;
		Quaternion qDot(Quaternion(pv.velocity.rotational, 0) * qOrientation * 0.5f);
		qOrientation += qDot * dt;
		qOrientation.normalize();
		qOrientation.toRotationMatrix(pv.position.rotation);
		const float& dt = this->dt;
		pv.velocity.linear += massRecip * (impulse + force * dt);
		pv.position.translation += pv.velocity.linear * dt;
		force = G3D::Vector3(0, constantForceY, 0);
		torque = G3D::Vector3(0, 0, 0);
		impulse = G3D::Vector3(0, 0, 0);
		angularImpulse = G3D::Vector3(0, 0, 0);
		angMomentum += denormFix;
		G3D::Vector3& lin = pv.velocity.linear;
		lin += denormFix;
	}
}
