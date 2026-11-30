// =============================================================================
// PhysicsSenderReadPosition.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/unclassified/PhysicsSenderReadPosition.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
