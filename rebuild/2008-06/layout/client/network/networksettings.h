// networksettings.h
// Declares NetworkSettings, PhysicsSendMethod, PhysicsReceiveMethod.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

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
