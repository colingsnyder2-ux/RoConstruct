// Browser copy of native-classes/ReliabilityLayerLifetime.cpp ReliabilityLayer::Update, one change: no UDP send pacing.
// The 2008 Update sends one datagram per timeBetweenPackets (starts at 100 ms; -2% per ack whose ping is within 1.2x the
// average, +4% otherwise). In the browser every datagram rides a WebSocket (TCP: reliable, ordered, congestion-controlled
// by the OS), and acks are written by the page's main thread, which is busy rendering for 10-50 ms at a time. RakNet reads
// that ack delay as congestion and holds timeBetweenPackets near its 100 ms cap: the Crossroads join stream (256 KB) ran at
// 10-20 datagrams/s and took ~9 s (relay trace, mp_server.cjs MP_STAT=2, 2026-12-08). Here every datagram GenerateDatagram
// produces is sent in the same Update, so throughput is set by the Replicator's own SendRate pacing, as on a 2008 LAN where
// pings stayed under the 1 ms tolerance and the pacing never bound. Remove when the transport is UDP again.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /FImalloc.h /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#include "ReliabilityLayer.h"
#include "GetTime.h"
#include "SocketLayer.h"
#include "PluginInterface.h"
#include "Rand.h"

void ReliabilityLayer::Update( SOCKET s, SystemAddress systemAddress, int MTUSize, RakNetTimeNS time, unsigned bitsPerSecondLimit, DataStructures::List<PluginInterface*> &messageHandlerList )
{
	// This line is necessary because the timer isn't accurate
	if (time <= lastUpdateTime)
	{
		// Always set the last time in case of overflow
		lastUpdateTime=time;
		return;
	}

	RakNetTimeNS elapsed = time - lastUpdateTime;
	lastUpdateTime=time;

	bool reliableDataSent;
	UpdateThreadedMemory();

	if ( resendList.IsEmpty()==false && AckTimeout(time) )
	{
		// We've waited a very long time for a reliable packet to get an ack and it never has
		deadConnection = true;
		return;
	}

	if (time >= histogramStart + (RakNetTimeNS)10000000)
	{
		histogramStart = time;
		histogramBitsSent = 0;

		RakNetTimeNS avePing;
		if (ackPingCount!=0)
			avePing = ackPingSum / ackPingCount;
		else
			avePing = ackPing;
		ackPingSum = avePing * 100;
		ackPingCount = 100;
	}

	if (bitsPerSecondLimit && throughputCapCountdown > 0)
	{
		throughputCapCountdown -= elapsed;
		if (throughputCapCountdown < 0)
		{
			throughputCapCountdown = 0;
		}
		else
		{
			continuousSend = false;
			goto DO_LAGGED_SENDS;
		}
	}

	// Browser: every datagram that is ready goes now (acks included; GenerateDatagram writes them first).
	for (;;)
	{
		updateBitStream.Reset();
		if ( GenerateDatagram( &updateBitStream, MTUSize, &reliableDataSent, time, systemAddress, messageHandlerList )==false )
			break;

		if (minExtraPing > 0 || extraPingVariance > 0)
		{
			// Delay the send to simulate lag
			DataAndTime *dt;
			dt = new DataAndTime;
			memcpy( dt->data, updateBitStream.GetData(), updateBitStream.GetNumberOfBytesUsed() );
			dt->length = updateBitStream.GetNumberOfBytesUsed();
			dt->sendTime = time + (RakNetTimeNS)minExtraPing*1000;
			if (extraPingVariance > 0)
				dt->sendTime += ( randomMT() % (int)extraPingVariance );
			delayList.Insert( dt );
		}
		else
			SendBitStream( s, systemAddress, &updateBitStream );

		if (bitsPerSecondLimit > 0)
		{
			throughputCapCountdown += (RakNetTimeNS)((double)updateBitStream.GetNumberOfBitsUsed() * 1000000.0 / (double)bitsPerSecondLimit);
			if (throughputCapCountdown > 30000)
				break;
		}
	}
	nextSendTime = time;
	continuousSend = false;

DO_LAGGED_SENDS:
	;

	// Do any lagged sends
	unsigned i = 0;
	while ( i < delayList.Size() )
	{
		if ( delayList[ i ]->sendTime < time )
		{
			updateBitStream.Reset();
			updateBitStream.Write( delayList[ i ]->data, delayList[ i ]->length );
			SendBitStream( s, systemAddress, &updateBitStream );

			delete delayList[ i ];
			if (i != delayList.Size() - 1)
				delayList[ i ] = delayList[ delayList.Size() - 1 ];
			delayList.RemoveFromEnd();
		}
		else
			i++;
	}
}
