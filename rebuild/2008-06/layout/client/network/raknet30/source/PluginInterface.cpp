// =============================================================================
// PluginInterface.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/raknet30/source/PluginInterface.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "../../../../../../../tools/rbxgs/Client/Network/raknet30/Source/PluginInterface.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "util/Name.h"

PluginInterface::~PluginInterface()
{
}

void PluginInterface::OnAttach(RakPeerInterface*)
{
}

void PluginInterface::OnDetach(RakPeerInterface*)
{
}

void PluginInterface::OnStartup(RakPeerInterface*)
{
}

void PluginInterface::Update(RakPeerInterface*)
{
}

PluginReceiveResult PluginInterface::OnReceive(RakPeerInterface*, Packet*)
{
	return RR_CONTINUE_PROCESSING;
}

void PluginInterface::OnShutdown(RakPeerInterface*)
{
}

void PluginInterface::OnCloseConnection(RakPeerInterface*, SystemAddress)
{
}

void PluginInterface::OnDirectSocketSend(const char*, const unsigned, SystemAddress)
{
}

void PluginInterface::OnDirectSocketReceive(const char*, const unsigned, SystemAddress)
{
}

void PluginInterface::OnInternalPacket(InternalPacket*, unsigned, SystemAddress, RakNetTime, bool)
{
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Name::callDoDeclare<RBX::sLocalBackpackItem>();
