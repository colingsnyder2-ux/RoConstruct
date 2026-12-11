// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_ru /I{headers}/mark-outofline /I{headers} /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /U_RELEASEASSERT
// NOT BYTE-EXACT 625 (same size): diffs = fld1/fdiv mem order in 1.0f/sendRate + lastSendTime, and max - (MEDIUM+HIGH) int sum order (target: mov ecx,[edi+8]; add ecx,[edi+4]; sub ebp,ecx).
// 2008-06 native RBX::Network::Replicator::Update 004b1240 (PluginInterface slot 4, vtables 008233c4/00825450). Draft; shape = donor
// Replicator::Update + 2008 additions (physicsSender->step 004ab..., CountProfiler samples of RakNetStatistics, physicsReceiver->step).
// Callees: sendPhysicsPacket 004ab9c0, sendItems 004b0f70 (neither recovered natively here).
#include "util/Profiling.h"
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "RakPeerInterface.h"
#include "RakNetStatistics.h"
#include "GetTime.h"
#include "util/standardout.h"
#include "G3D/System.h"

namespace RBX
{
	namespace Network
	{
		void Replicator::Update(RakPeerInterface* peer)
		{
			PluginInterface::Update(peer);

			if (getParent())
			{
				Profiling::Mark mark(*profileReplication, false);
				G3D::RealTime t = G3D::System::getLocalTime();

				if (1.0f / NetworkSettings::singleton().sendRate + lastSendTime < t)
				{
					bool sendPhysics = sendPhysicsEnabled;
					if (sendPhysics)
					{
						Profiling::Mark mark2(*profilePhysicsOut, false);
						Profiling::Mark mark3(*profileStep, false);
						physicsSender->step();
					}

					RakNetStatistics* statistics = peer->GetStatistics(remotePlayerId);
					if (statistics)
					{
						profileBitsReceived->sample(statistics->bitsReceived);
						profileBitsSent->sample(statistics->totalBitsSent);
						profileUnsplitMessagesSent->sample(statistics->numberOfUnsplitMessages);
						profileSplitMessagesSent->sample(statistics->numberOfSplitMessages);

						int budget = NetworkSettings::singleton().maxSendBuffer - (statistics->messageSendBuffer[MEDIUM_PRIORITY] + statistics->messageSendBuffer[HIGH_PRIORITY]);
						if (budget >= 1 && !statistics->bandwidthExceeded)
						{
							if (sendPhysics)
								budget -= sendPhysicsPacket(1);
							if (sendItems())
								--budget;
							if (sendPhysics)
								sendPhysicsPacket(budget);
							lastSendTime = t;
						}

						if (NetworkSettings::singleton().printPacketBuffer)
						{
							size_t sendBuffer = statistics->messageSendBuffer[MEDIUM_PRIORITY] + statistics->messageSendBuffer[HIGH_PRIORITY] * 2;
							if (sendBuffer > NetworkSettings::singleton().maxSendBuffer)
								StandardOut::singleton()->print(MESSAGE_WARNING, "SendBuffer = %d", sendBuffer);
							else if (sendBuffer > 0)
								StandardOut::singleton()->print(MESSAGE_INFO, "SendBuffer = %d", sendBuffer);
						}
					}

					if (!sendPhysics)
					{
						Profiling::Mark mark4(*profilePhysicsIn, false);
						physicsReceiver->step(RakNet::GetTime());
					}
				}
			}
		}
	}
}
