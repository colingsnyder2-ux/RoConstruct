// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// 004aae80 (26 B): FilePacketLogger::OnAttach(RakPeerInterface*) = PacketLogger::OnAttach(peer) [call 0x645830] then the virtual at vftable
// slot 11 (+0x2c) = LogHeader(). Previously only the whole-file rbxgs Replicator.cpp analog unit defined it (donor Profiling.h, wrong CodeProfiler::log).
#include <stdio.h>
#include <Replicator.h>

void FilePacketLogger::OnAttach(RakPeerInterface* peer)
{
	PacketLogger::OnAttach(peer);
	LogHeader();
}
