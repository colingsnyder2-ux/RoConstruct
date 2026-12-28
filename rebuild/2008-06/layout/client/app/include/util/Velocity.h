// Velocity.h
// Declares Velocity.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <G3D/Vector3.h>
#include <G3D/Matrix3.h>

namespace RBX {
	class Velocity
	{
		public:
			G3D::Vector3 linear;
			G3D::Vector3 rotational;
			bool operator==(const Velocity&) const;
			bool operator!=(const Velocity&) const;
			Velocity(const G3D::Vector3& _linear, const G3D::Vector3& _rotational) : linear(_linear), rotational(_rotational) {}
			explicit Velocity(const G3D::Vector3& _linear) : linear(_linear), rotational(G3D::Vector3::zero()) {} // 0066eb30
			Velocity():linear(G3D::Vector3::zero()),rotational(G3D::Vector3::zero()) {}
			Velocity operator+(const Velocity&) const;
			Velocity operator-() const;
			G3D::Vector3 linearVelocityAtOffset(const G3D::Vector3& vec3) const
			{
				return this->linear + this->rotational.cross(vec3);
			}
			Velocity velocityAtOffset(const G3D::Vector3&) const;
			Velocity rotateBy(const G3D::Matrix3&) const;

			static const Velocity& zero()
			{
				static Velocity v;
				return v;
			}
	public:
		Velocity& sub_0066eb30(const G3D::Vector3& _linear);   // INFERRED: 0066eb30, placeholder name (identity tier), body byte-proved (Inferred_0066eb30.cpp)
	};
}
