// =============================================================================
// Exact_NativeNetworkPlayersLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Exact_NativeNetworkPlayersLayout.cpp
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

#include <stddef.h>
#include "Network/Players.h"

struct NativeNetworkPlayersLayout
{
	typedef RBX::Network::Players P;
	typedef char AbuseReporter[offsetof(P, abuseReporter) == 0x174 ? 1 : -1];
	typedef char ChatHistory[offsetof(P, chatHistory) == 0x178 ? 1 : -1];
	typedef char Plugin[offsetof(P, plugin) == 0x194 ? 1 : -1];
	typedef char PlayerList[offsetof(P, players) == 0x198 ? 1 : -1];
	typedef char LocalPlayer[offsetof(P, localPlayer) == 0x1a0 ? 1 : -1];
	typedef char Peer[offsetof(P, peer) == 0x1a8 ? 1 : -1];
	typedef char MaxPlayers[offsetof(P, maxPlayers) == 0x1ac ? 1 : -1];
};

int nativePlayersSize() { return sizeof(RBX::Network::Players); }
int nativePlayersChatNotifierOffset() { return (int)(size_t)static_cast<RBX::Notifier<RBX::Network::Players, RBX::Network::ChatMessage>*>((RBX::Network::Players*)0x1000) - 0x1000; }
int nativePlayersSuperSafeNotifierOffset() { return (int)(size_t)static_cast<RBX::Notifier<RBX::Network::Players, RBX::SuperSafeChanged>*>((RBX::Network::Players*)0x1000) - 0x1000; }
int nativePlayersListenerOffset() { return (int)(size_t)static_cast<RBX::Listener<RBX::Network::Player, RBX::Network::CharacterAdded>*>((RBX::Network::Players*)0x1000) - 0x1000; }
int nativePlayersServiceOffset() { return (int)(size_t)static_cast<RBX::Service*>((RBX::Network::Players*)0x1000) - 0x1000; }
int nativeChatMessageSize() { return sizeof(RBX::Network::ChatMessage); }
int nativeChatHistorySize() { return sizeof(std::list<RBX::Network::ChatMessage>); }
