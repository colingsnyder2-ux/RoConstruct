// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <stdio.h>
#include <Replicator.h>

void FilePacketLogger::OnAttach(RakPeerInterface* peer)
{
	PacketLogger::OnAttach(peer);
	LogHeader();
}
