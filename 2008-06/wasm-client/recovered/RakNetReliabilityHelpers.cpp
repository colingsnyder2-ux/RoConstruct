// native-flags: /O2 /GS- /EHsc /MD /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// RakNet 3.0 ReliabilityLayer.cpp file-scope helpers no native-classes unit defines, verbatim from the vendor source
// the 2008 client was built from (tools/openrbx/Client/Network/raknet30/Source/ReliabilityLayer.cpp, which annotates
// "FUNCTION: ROBLOX 0x004e2aa0" / "0x004e1ba0"; census ?SplitPacketChannelComp@@YAHABGABQAUSplitPacketChannel@@@Z,
// ?SplitPacketIndexComp@@YAHABIABQAUInternalPacket@@@Z). UpdateWindowFromAck is empty in that source (no 2008 symbol:
// the calls were inlined away).
#include "ReliabilityLayer.h"

int SplitPacketChannelComp( SplitPacketIdType const &key, SplitPacketChannel* const &data )
{
	if (key < data->splitPacketList[0]->splitPacketId)
		return -1;
	if (key == data->splitPacketList[0]->splitPacketId)
		return 0;
	return 1;
}

int SplitPacketIndexComp( SplitPacketIndexType const &key, InternalPacket* const &data )
{
	if (key < data->splitPacketIndex)
		return -1;
	if (key == data->splitPacketIndex)
		return 0;
	return 1;
}

void ReliabilityLayer::UpdateWindowFromAck( RakNetTimeNS time )
{
}
