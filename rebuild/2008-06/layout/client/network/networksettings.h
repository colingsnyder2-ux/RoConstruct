// =============================================================================
// networksettings.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/networksettings.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include "v8datamodel/GlobalSettings.h"

struct NativeServicesLayout;

namespace RBX
{
	extern const char sNetworkSettings[];

	class NetworkSettings : public GlobalSettingsItem<NetworkSettings, sNetworkSettings>
	{
		friend struct ::NativeServicesLayout; // tests/NativeServicesLayout.cpp offset asserts

	public:
		enum PhysicsSendMethod
		{
			ErrorComputation,
			RoundRobin
		};

		enum PhysicsReceiveMethod
		{
			Direct,
			Interpolation
		};

	public:
		bool printPhysicsErrors;                   // +0x130
		bool printInstances;                       // +0x131
		bool printProperties;                      // +0x132
		bool printPacketBuffer;                    // +0x133
		PhysicsSendMethod physicsSendMethod;       // +0x134
		PhysicsReceiveMethod physicsReceiveMethod; // +0x138
		int physicsReplicationUpdateRate;          // +0x13c
		bool test1;                                // +0x140
		bool test2;                                // +0x141
		bool test3;                                // +0x142
		bool test4;                                // +0x143
		int physicsMtuAdjust;                      // +0x144
		int replicationMtuAdjust;                  // +0x148
		int maxSendBuffer;                         // +0x14c
		float sendRate;                            // +0x150
		int maxSendBPS;                            // +0x154
		int minExtraPing;                          // +0x158
		int extraPingVariance;                     // +0x15c

	public:
		NetworkSettings();                         // 004aabc0

		PhysicsSendMethod getPhysicsSendMethod() const          // ICF-shared 00445220
		{
			return physicsSendMethod;
		}
		void setPhysicsSendMethod(const PhysicsSendMethod& value); // 004aad70

		PhysicsReceiveMethod getPhysicsReceiveMethod() const    // ICF-shared 006a6ee0
		{
			return physicsReceiveMethod;
		}
		void setPhysicsReceiveMethod(const PhysicsReceiveMethod& value); // 004aada0
	};
}
