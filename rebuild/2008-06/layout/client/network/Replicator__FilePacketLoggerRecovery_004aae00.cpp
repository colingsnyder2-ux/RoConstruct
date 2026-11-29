// =============================================================================
// Replicator__FilePacketLoggerRecovery_004aae00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/Replicator__FilePacketLoggerRecovery_004aae00.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdio.h>
#include <Replicator.h>

void FilePacketLogger::WriteLog(const char* str)
{
	if (packetLogFile)
	{
		fputs(str, packetLogFile);
		fputs("\n", packetLogFile);
	}
}

FilePacketLogger::~FilePacketLogger()
{
	if (packetLogFile)
		fclose(packetLogFile);
}

char* FilePacketLogger::UserIDTOString(unsigned char id)
{
	switch (id)
	{
	case 0x4b: return "ID_SET_GLOBALS";
	case 0x4c: return "ID_REQUEST_CHARACTER";
	case 0x4e: return "ID_DATA";
	case 0x4f: return "ID_REQUEST_MARKER";
	case 0x50: return "ID_PHYSICS";
	case 0x51: return "ID_CHAT_ALL";
	case 0x52: return "ID_REPORT_ABUSE";
	default: return "Unknown";
	}
}
