// PacketIds2008.h
// RakNet user packet ids of the 2008 replication protocol.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once

namespace RBX
{
	namespace Network
	{
		// Names as FilePacketLogger (004aae00) reports them; ID_DICTIONARIES is INFERRED.
		enum
		{
			ID_SET_GLOBALS = 0x4b,
			ID_REQUEST_CHARACTER = 0x4c,
			ID_DICTIONARIES = 0x4d,
			ID_DATA = 0x4e,
			ID_REQUEST_MARKER = 0x4f,
			ID_PHYSICS = 0x50,
			ID_CHAT_ALL = 0x51,
			ID_REPORT_ABUSE = 0x52
		};
	}
}
