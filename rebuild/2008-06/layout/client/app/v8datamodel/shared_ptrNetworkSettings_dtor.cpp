// =============================================================================
// shared_ptrNetworkSettings_dtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/shared_ptrNetworkSettings_dtor.cpp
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
#include "v8datamodel/JointsService.h"
#include "v8datamodel/PhysicsService.h"
#include "Network/NetworkSettings.h"

struct NativeServicesLayout
{
	typedef char JointsWorld[offsetof(RBX::JointsService, world) == 0x150 ? 1 : -1];
	typedef char PhysicsParts[offsetof(RBX::PhysicsService, parts) == 0x138 ? 1 : -1];
	typedef char NetPrintPhysicsErrors[offsetof(RBX::NetworkSettings, printPhysicsErrors) == 0x130 ? 1 : -1];
	typedef char NetPrintPacketBuffer[offsetof(RBX::NetworkSettings, printPacketBuffer) == 0x133 ? 1 : -1];
	typedef char NetPhysicsSend[offsetof(RBX::NetworkSettings, physicsSendMethod) == 0x134 ? 1 : -1];
	typedef char NetPhysicsReceive[offsetof(RBX::NetworkSettings, physicsReceiveMethod) == 0x138 ? 1 : -1];
	typedef char NetUpdateRate[offsetof(RBX::NetworkSettings, physicsReplicationUpdateRate) == 0x13c ? 1 : -1];
	typedef char NetTest1[offsetof(RBX::NetworkSettings, test1) == 0x140 ? 1 : -1];
	typedef char NetTest4[offsetof(RBX::NetworkSettings, test4) == 0x143 ? 1 : -1];
	typedef char NetPhysicsMtu[offsetof(RBX::NetworkSettings, physicsMtuAdjust) == 0x144 ? 1 : -1];
	typedef char NetReplicationMtu[offsetof(RBX::NetworkSettings, replicationMtuAdjust) == 0x148 ? 1 : -1];
	typedef char NetMaxSendBuffer[offsetof(RBX::NetworkSettings, maxSendBuffer) == 0x14c ? 1 : -1];
	typedef char NetSendRate[offsetof(RBX::NetworkSettings, sendRate) == 0x150 ? 1 : -1];
	typedef char NetMaxSendBPS[offsetof(RBX::NetworkSettings, maxSendBPS) == 0x154 ? 1 : -1];
	typedef char NetMinExtraPing[offsetof(RBX::NetworkSettings, minExtraPing) == 0x158 ? 1 : -1];
	typedef char NetExtraPingVariance[offsetof(RBX::NetworkSettings, extraPingVariance) == 0x15c ? 1 : -1];
};

size_t nativeJointsServiceSize() { return sizeof(RBX::JointsService); }
size_t nativePhysicsServiceSize() { return sizeof(RBX::PhysicsService); }
size_t nativeNetworkSettingsSize() { return sizeof(RBX::NetworkSettings); }

// The original emits these creators in the units that first create each service (ServiceProvider::create).
template boost::shared_ptr<RBX::JointsService> RBX::Creatable<RBX::Instance>::create<RBX::JointsService>();
template boost::shared_ptr<RBX::PhysicsService> RBX::Creatable<RBX::Instance>::create<RBX::PhysicsService>();
template boost::shared_ptr<RBX::NetworkSettings> RBX::Creatable<RBX::Instance>::create<RBX::NetworkSettings>();
