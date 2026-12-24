// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 2008-06 native RBX::Network::PhysicsSender::writePhysicsSnapshot, declared (INFERRED name) in
#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/PhysicsSenders2008.h"
#include "Network/Replicator2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/Joints2008.h"
#include "util/Quaternion.h"
#include "util/Math.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>
#include <boost/bind.hpp>
#include <algorithm>
#include <set>
#include <stdexcept>
#include <string>
#include "Network/PhysicsReplication.h"
#include "BitStream.h"

namespace RBX
{
	namespace Network
	{
		// 004ca980 (thiscall, ret 8; INFERRED name in PhysicsSenders2008.h). Evidence:
		bool PhysicsSender::writePhysicsSnapshot(RakNet::BitStream& bitStream, const PartItem& item)
		{
			PartInstance* part = item.part.get();
			if (replicator->isSerializePending(part))
				return false;

			if (!replicator->trySerializeId(bitStream, part))
				return false;

			const G3D::CoordinateFrame& cf = part->getCoordinateFrame();
			IPhysicsSender::writePosition(bitStream, cf.translation, item.error < 20.0f);

			// INFERRED: the target expands the normalization inline (fsqrt, fld1/fdivrp, products stored back into q),
			Quaternion q(cf.rotation);
			float inverse = 1.0f / (float)sqrt(q.z * q.z + q.y * q.y + q.x * q.x + q.w * q.w);
			q.x *= inverse;
			q.y *= inverse;
			q.z *= inverse;
			q.w *= inverse;
			bitStream.WriteNormQuat(q.w, q.x, q.y, q.z);

			Assembly* assembly = part->getPrimitive()->getAssembly();
			int motors = assembly ? assembly->numMotors() : 0;
			bitStream << (unsigned char)motors;
			for (int i = 0; i < motors; i++)
			{
				float angle = 0.0f;
				if (MotorJoint* motor = assembly->getMotor(i))
					angle = motor->getCurrentAngle();
				unsigned char value = Math::rotationToByte(angle);
				bitStream << value;
			}
			return true;
		}
	}
}

namespace
{
	typedef boost::_bi::bind_t<boost::shared_ptr<RBX::PartInstance>,
	    boost::shared_ptr<RBX::PartInstance> (*)(RBX::PartInstance*), boost::_bi::list1<boost::arg<1> > >
	    SenderSharedFromPart;
	typedef boost::_bi::bind_t<void,
	    boost::_mfi::mf1<void, RBX::Network::PhysicsSender, boost::shared_ptr<RBX::Instance> >,
	    boost::_bi::list2<boost::_bi::value<RBX::Network::PhysicsSender*>, SenderSharedFromPart> >
	    SenderAddPart;
}

template SenderAddPart std::for_each(
    std::set<RBX::PartInstance*>::iterator, std::set<RBX::PartInstance*>::iterator, SenderAddPart);

namespace RBX
{
	namespace Network
	{
		void IPhysicsSender::readPosition(RakNet::BitStream& bitStream, G3D::Vector3& position)
		{
			bool compressed;
			bitStream >> compressed;
			if (compressed)
			{
				unsigned short x;
				unsigned short y;
				unsigned short z = 0;
				if (!bitStream.ReadBits((unsigned char*)&x, 15))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading x");
				if (!bitStream.ReadBits((unsigned char*)&y, 14))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading y");
				if (!bitStream.ReadBits((unsigned char*)&z, 15))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading z");
				position.x = x / 16.0f - 1024.0f;
				position.y = y / 16.0f - 512.0f;
				position.z = z / 16.0f - 1024.0f;
			}
			else
			{
				if (!bitStream.ReadVector(position.x, position.y, position.z))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading vector");
			}
		}
	}
}
