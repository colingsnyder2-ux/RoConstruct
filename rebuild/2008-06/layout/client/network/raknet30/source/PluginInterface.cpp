// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PluginInterface.h"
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

// ---- merged from PluginInterface_ctor.cpp ----
PluginInterface::PluginInterface() {}

struct Q2Global9336b0 { void forward(int); };
extern Q2Global9336b0 g_q2_9336b0;
extern "C" void fn_00471060(int a) { g_q2_9336b0.forward(a); }
