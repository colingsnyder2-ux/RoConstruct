// Seat.h
// Declares Seat.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8datamodel/PartInstance.h"
#include <boost/shared_ptr.hpp>
#include <boost/signals/connection.hpp>

struct NativeSeatLayout;

namespace RBX
{
	class Weld;
	class Humanoid;

	extern char sSeat[];

	class Seat : public DescribedCreatable<Seat, PartInstance, sSeat>
	{
		friend struct ::NativeSeatLayout; // tests/NativeSeatLayout.cpp offset asserts (pending PartInstance)

	private:
		boost::signals::scoped_connection seatTouched;      // +0x3e8
		boost::signals::scoped_connection humanoidSeated;   // +0x3fc
		double sleepTime;                                   // +0x410 (getLocalTime() when the character left)
		boost::shared_ptr<Weld> weld;                       // +0x418

	private:
		// 0063cf30: bound to PartInstance::event_Touched by onServiceProvider. Not defined here: see the receipt.
		void onEvent_seatTouched(boost::shared_ptr<Instance> other);
		// 0063c810: bound to the Humanoid "Seated" signal (argument "active") by onEvent_seatTouched.
		void onEvent_humanoidSeated(bool active);
		// 0063c8a0 (829 bytes). Not defined here: see the receipt.
		void seatCharacter(Humanoid* humanoid);

	public:
		Seat();                                             // 0063d390

	protected:
		// 0063d0d0: SignalDesc connect 004a3340 with a third argument 10 the donor signal.h lacks. Not defined here.
		virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider);
	};
}
