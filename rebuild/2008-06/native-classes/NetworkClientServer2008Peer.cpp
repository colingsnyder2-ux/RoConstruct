// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Peer (inactive); evidence in native-headers/Network/Peer2008.h.
// Verified by tests/record_native_network_client_server2008.py. Original bodies: constructor 004b4640, destructor
// 004ac830, deleting destructor 004ad7a0, classDescriptor 0049ea10 (atexit 007fba70).
#include "Network/Peer2008.h"
#include "util/Log.h"
#include "util/standardout.h"
#include "GetTime.h"
#include <stdio.h>

namespace RBX
{
	namespace Network
	{
		const char sPeer[] = "NetworkPeer"; // 008244d8 (classDescriptor 0049ea10)

		Peer::Peer()
			: profilePacketsThread(new Profiling::CodeProfiler("Packets Thread"))
		{
			rakPeer.reset(new ProfiledRakPeer(profilePacketsThread.get()));
			rakPeer->AttachPlugin(this);
		}

		Peer::~Peer()
		{
			rakPeer->DetachPlugin(this);
		}

		// 00609a30 (identical-code folded; donor Replicator.cpp Peer::peerInterface)
		RakPeerInterface* Peer::peerInterface()
		{
			return rakPeer.get();
		}
	}
}

// 004ac9e0 Peer::logPackets (INFERRED name; registry placeholder func_004ac9e0): the setter of the reflected function
// BoundFuncDesc<Peer, void(bool), 1> "LogPackets" ("value" 00822468; static init 007f2260 -> 004b4240, descriptor
// 009716c8). The 2007 OpenRBX analog is Peer::updateLogger (NetworkSettings::logPackets); the 2008 body takes the flag
// and replaces the logger unconditionally when enabling: new(0x210) FilePacketLogger(this) 004ab630, rakPeer slot 58
// AttachPlugin (+0xe8); disabling calls slot 59 DetachPlugin (+0xec) before the scoped_ptr reset.
// Declared in Network/Peer2008.h (b46 hn03); the former PEER_HEADER_DECLARES_LOGPACKETS guard is gone.
// Unit-local redeclaration of native-headers/Replicator.h FilePacketLogger (that header redefines Peer, so it cannot be
// included next to Network/Peer2008.h); identical to the Replicator.h declaration.
class FilePacketLogger : public PacketLogger
{
private:
	FILE* packetLogFile;
	
public:
	FilePacketLogger(RBX::Network::Peer*);
	virtual ~FilePacketLogger();
	virtual void OnAttach(RakPeerInterface* peer);
	virtual void WriteLog(const char*);
	// INFERRED: 004aae00 is the UserIDTOString vftable override identified by class RTTI and link order.
	virtual char* UserIDTOString(unsigned char id);
};

// 004ab630 (donor Replicator.cpp FilePacketLogger constructor): PacketLogger() 004baa10, vtable 0082450c, packetLogFile
// +0x20c = NULL, Log::current() (provider 00976b4c) logFile +0x24 copied, rfind('\\') / erase, RakNet::GetTime
// 004c9910 with "PacketLog%i.csv" 00824814, fopen(.., "wt" 00818784), StandardOut::print 005693a0 with
// "Logging packets to %s" 008247fc (MESSAGE_INFO) or "Failed to create log file %s" 008247dc (MESSAGE_WARNING).
FilePacketLogger::~FilePacketLogger()
{
	if (packetLogFile)
		fclose(packetLogFile);
}

FilePacketLogger::FilePacketLogger(RBX::Network::Peer* peer)
	: packetLogFile(NULL)
{
	char filename[256];

	std::string pathName = RBX::Log::current()->logFile;
	pathName.erase(pathName.rfind('\\') + 1);

	sprintf(filename, "PacketLog%i.csv", RakNet::GetTime());
	pathName += filename;

	packetLogFile = fopen(pathName.c_str(), "wt");

	if (packetLogFile)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "Logging packets to %s", pathName.c_str());
	}
	else
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "Failed to create log file %s", pathName.c_str());
	}
}

namespace RBX
{
	namespace Network
	{
		void Peer::logPackets(bool value)
		{
			if (!value)
			{
				if (logger)
				{
					rakPeer->DetachPlugin(logger.get());
					logger.reset();
				}
			}
			else
			{
				logger.reset(new FilePacketLogger(this));
				rakPeer->AttachPlugin(logger.get());
			}
		}

		// 009716c8 (static initializer 007f2260: "LogPackets", "value", ctor 004b4240, AnyCaller). INFERRED: object name.
		static Reflection::BoundFuncDesc<Peer, void(bool), 1> f_logPackets(&Peer::logPackets, "LogPackets", "value", Reflection::FunctionDescriptor::AnyCaller);
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::scoped_ptr<PacketLogger>;
template class boost::scoped_ptr<RBX::Profiling::CodeProfiler>;
