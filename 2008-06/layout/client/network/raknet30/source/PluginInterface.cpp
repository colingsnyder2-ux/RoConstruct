#include "../../../../../../../tools/rbxgs/Client/Network/raknet30/Source/PluginInterface.h"

PluginInterface::PluginInterface()
{
}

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

// 0075b040: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sLocalBackpackItem>();
