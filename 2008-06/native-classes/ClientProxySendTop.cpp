// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Server::ClientProxy::sendTop 004a2ac0 (348 B), inactive recovery. Shape: donor
// Server::ClientProxy::sendTop, with the 2008 wire format: 0x4b, the local Guid scope name, serializeId per container,
// then writeProperties of the first container (004b7f20), Send(MEDIUM_PRIORITY, RELIABLE_ORDERED, channel 0).
#include "Network/ClientProxy2008.h"
#include "Network/Player.h"
#include "util/Guid.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"
#include "RakPeerInterface.h"

namespace RBX
{
	namespace Network
	{
		void Server::ClientProxy::sendTop()
		{
			RakNet::BitStream bitStream;

			bitStream << (unsigned char)0x4b;
			bitStream << Guid::getLocalScope().toString();

			std::vector<Instance*>::iterator end = replicationContainers.end();
			for (std::vector<Instance*>::iterator iter = replicationContainers.begin(); iter != end; iter++)
				serializeId(bitStream, *iter);

			writeProperties(replicationContainers[0], bitStream);

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}
	}
}
