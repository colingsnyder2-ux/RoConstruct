// PV.h
// Declares PV.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Vector3.h>
#include <G3D/CoordinateFrame.h>
#include "util/Velocity.h"

namespace RBX {
	class PV;
	void recoveredPVLocalFrame(const PV&, const G3D::CoordinateFrame&, PV&);

	class PV
	{
	public:
		G3D::CoordinateFrame position;
		RBX::Velocity velocity;
	public:
		PV(const G3D::CoordinateFrame& _position, const Velocity& _velocity)
			: position(_position),
			  velocity(_velocity)
		{}

		PV(const PV& other)
			: position(other.position),
			  velocity(other.velocity)
		{}

		PV() : position(), velocity() {};
		~PV() {};
	public:
		bool operator==(const PV&) const;
		bool operator!=(const PV&) const;
		PV inverse() const;
		PV toObjectSpace(const PV&) const;
		G3D::Vector3 linearVelocityAtPoint(const G3D::Vector3& pointVec3) const
		{
			return this->velocity.linearVelocityAtOffset(pointVec3 - this->position.translation);
		}
		Velocity velocityAtPoint(const G3D::Vector3& worldPos) const
		{
			G3D::Vector3 v1 = worldPos - this->position.translation;
			G3D::Vector3 v2 = this->velocity.rotational.cross(v1);
			return Velocity(this->velocity.linear + v2, this->velocity.rotational);
		}
		Velocity velocityAtLocalOffset(const G3D::Vector3&) const;
		PV pvAtLocalOffset(const G3D::Vector3& localOffset) const
		{
			G3D::CoordinateFrame cf(G3D::Matrix3::identity(), localOffset);
			return this->pvAtLocalCoord(cf);
		}
		PV pvAtLocalCoord(const G3D::CoordinateFrame& localCoord) const
		{
			PV result;
			recoveredPVLocalFrame(*this, localCoord, result); // 005991c0
			return result;
		}
	};
}

namespace RBX
{
	void recoveredFrameMultiply(const G3D::CoordinateFrame&, const G3D::CoordinateFrame&, G3D::CoordinateFrame&);
	void recoveredPVLocalFrame(const PV&, const G3D::CoordinateFrame&, PV&);
}
