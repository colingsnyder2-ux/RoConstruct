// SpawnLocation.h
// Declares SpawnLocation.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8datamodel/PartInstance.h"
#include <boost/signals/connection.hpp>

struct NativeSpawnLayout;

namespace RBX
{
	extern char sSpawnLocation[];

	class SpawnLocation : public DescribedCreatable<SpawnLocation, PartInstance, sSpawnLocation>
	{
		friend struct ::NativeSpawnLayout; // tests/NativeSpawnLayout.cpp offset asserts (pending PartInstance)

	private:
		BrickColor teamColor;                               // +0x3e8
		boost::signals::scoped_connection spawnerTouched;   // +0x3ec

	public:
		bool neutral;                                       // +0x400
		bool allowTeamChangeOnTouch;                        // +0x401
		int duration;                                       // +0x404 ("Duration", category "Forcefield")

	public:
		static Reflection::BoundProp<int, 1> prop_Duration;
		static Reflection::BoundProp<bool, 1> prop_Neutral;
		static Reflection::BoundProp<bool, 1> prop_AllowTeamChangeOnTouch;

	public:
		SpawnLocation();                                    // 005d3490

		BrickColor getTeamColor() const;                    // 005d1ba0
		void setTeamColor(BrickColor color);                // 005d37b0

	protected:
		// 005d37d0: connects PartInstance::event_Touched (SignalDesc connect 004a3340 with a third argument 10)
		// and registers with SpawnerService. Not defined here: see the receipt.
		virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider);

	private:
		// 005d1ec0 (registry placeholder func_005d1ec0): the PartInstance::event_Touched slot bound by onServiceProvider
		// 005d37d0 (openrbx SpawnLocation.h name). Body: native-classes/SpawnLocationTouched.cpp.
		void onEvent_spawnerTouched(boost::shared_ptr<Instance> other);
	};
}
