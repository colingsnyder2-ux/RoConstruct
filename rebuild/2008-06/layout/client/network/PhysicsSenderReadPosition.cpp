// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <stdexcept>
#include <string>
#include "Network/PhysicsReplication.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"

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
