// PhysicsSenders.h
// Declares PhysicsSender, PartItem, InterpolatingPhysicsReceiver, History.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "Network/PhysicsReplication.h"
#include <boost/shared_ptr.hpp>
#include <boost/functional/hash.hpp>
#include <boost/multi_index_container.hpp>
#include <boost/multi_index/hashed_index.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/signals/connection.hpp>
#include <G3D/CoordinateFrame.h>
#include <functional>
#include <vector>

struct NativeNetworkPhysicsSendersLayout;

namespace RBX
{
	class Instance;
	class ModelInstance;
	class PartInstance;
	class PhysicsService;

	// Out-of-line hash of the part pointer (004ca5b0, cdecl: `return p + (p >> 3)` of part.get()). boost::hash<
	// shared_ptr<PartInstance> > reaches it by ADL. The receiver's find 004c72b0, unchecked_rehash 004c7330, replace_
	// 004c8b70 and insert_ 004c8e40 call it (004c72ba, 004c73e5, 004c8bc0, 004c8e60, `add esp, 4` after each).
	std::size_t hash_value(const boost::shared_ptr<PartInstance>& part);

	namespace Network
	{
		class PhysicsSender : public IPhysicsSender
		{
			friend struct ::NativeNetworkPhysicsSendersLayout; // tests/NativeNetworkPhysicsSenders2008Layout.cpp
		public:
			struct PartItem
			{
				boost::shared_ptr<PartInstance> part;                              // +0x0  (index 0 key)
				double priority;                                                   // +0x8  (index 1 key)
				G3D::CoordinateFrame lastFrame;                                    // +0x10
				float accumulated;                                                 // +0x40
				int lastSendStep;                                                  // +0x44 (index 2 key)
				float error;                                                       // +0x48

				// 004ca500 (registry placeholder; thiscall `ret 8`, the shared_ptr by value; only caller addPhysicsInstance
				// 004cd170): part (add-ref), lastFrame = CoordinateFrame() 004782d0, accumulated = the sender unit's .data
				// float 0093cc40 (physicsResetValue, PhysicsSenderRecovery_004cce00.cpp), lastSendStep = -1; priority and
				// error are not written; the by-value argument is released at the end.
				PartItem(boost::shared_ptr<PartInstance> part);
				// INFERRED: 004c9e30, called by step with the player frame, character and step counter.
				bool update(const G3D::CoordinateFrame& reference, ModelInstance* character, int newSequence);
			};
			typedef boost::multi_index::multi_index_container<
				PartItem,
				boost::multi_index::indexed_by<
					boost::multi_index::hashed_unique<
						boost::multi_index::member<PartItem, boost::shared_ptr<PartInstance>, &PartItem::part> >,
					boost::multi_index::ordered_non_unique<
						boost::multi_index::member<PartItem, double, &PartItem::priority>, std::greater<double> >,
					boost::multi_index::ordered_non_unique<
						boost::multi_index::member<PartItem, int, &PartItem::lastSendStep> >
				>
			> PartItems;

		private:
			PartItems items;                                                       // +0x4
			PartItems::nth_index<1>::type::iterator nextItem;                      // +0x38
			Replicator* replicator;                                                // +0x3c
			int stepCount;                                                         // +0x40
			boost::shared_ptr<PhysicsService> physicsService;                      // +0x44
			boost::signals::scoped_connection partAddedConnection;                 // +0x4c
			boost::signals::scoped_connection secondConnection;                    // +0x60 (dtor 004ccb90)

			// INFERRED: 004cd170; bound by step's initial parts walk and AssemblyAdded connection.
			void addPhysicsInstance(boost::shared_ptr<Instance> instance);
			// INFERRED: 004ca980; called by sendPackets before the assembly/reset update.
			bool writePhysicsSnapshot(RakNet::BitStream& stream, const PartItem& item);

		public:
			PhysicsSender(Replicator* replicator);                                 // 004ccb10
			~PhysicsSender();                                                      // 004ccb90 (??_G 004ccde0)
			/*override*/ virtual void step();                                      // 004cd920 (open)
			/*override*/ virtual int sendPackets(int maxPackets);                  // 004cce00 (open)
		};

		class InterpolatingPhysicsReceiver : public IPhysicsReceiver
		{
			friend struct ::NativeNetworkPhysicsSendersLayout; // tests/NativeNetworkPhysicsSenders2008Layout.cpp
		public:
			struct History
			{
				unsigned int timestamp;                                            // +0x0
				G3D::CoordinateFrame frame;                                        // +0x4
				std::vector<float> motorAngles;                                    // +0x34
			};
			struct PartItem
			{
				boost::shared_ptr<PartInstance> part;                              // +0x0  (index 0 key)
				unsigned int timestamp;                                            // +0x8  (index 1 key)
				double interval;                                                   // +0x10
				int head;                                                          // +0x18
				int count;                                                         // +0x1c
				History history[8];                                                // +0x20
				// 004c7a10 (ret 4, only caller receivePacket 004c9120): copies the part (add-ref), zeroes interval (fldz /
				// fstp qword +0x10), head and count (+0x18 / +0x1c); the eh vector constructor 006a1598 runs History()
				// 004c76a0 over history[8]. The ordered key +8 is not written.
				PartItem(const boost::shared_ptr<PartInstance>& part);
				// 004c8150 (thiscall ret 0xc; only caller receivePacket 004c9120): pushes one received sample into the
				// history ring (InterpolatingPhysicsReceiverRecovery_004b6290.cpp).
				void receive(RakNet::BitStream& bitStream, unsigned int timestamp, ModelInstance* character);
				// Reached from InterpolatingPhysicsReceiver::step 004c8fa0 (registry placeholders; analog names, bodies in
				// InterpolatingPhysicsReceiverRecovery_004b6290.cpp): step 004c6f70, setPosition 004c6ed0 and
				// interpolate 004c6dc0 (thiscall `ret 0xc`: lerped frame through setPhysics plus the motor angles).
				bool step(unsigned int time);                                      // 004c6f70
				void setPosition(const History& history);                          // 004c6ed0
				void interpolate(const History& from, const History& to, float alpha); // 004c6dc0
			};
			typedef boost::multi_index::multi_index_container<
				PartItem,
				boost::multi_index::indexed_by<
					boost::multi_index::hashed_unique<
						boost::multi_index::member<PartItem, boost::shared_ptr<PartInstance>, &PartItem::part> >,
					boost::multi_index::ordered_non_unique<
						boost::multi_index::member<PartItem, unsigned int, &PartItem::timestamp> >
				>
			> PartItems;

		private:
			Replicator* replicator;                                                // +0x4
			PartItems items;                                                       // +0x8
#ifdef __EMSCRIPTEN__
			bool clockSynced;                                                      // browser-clock normalization (see InterpolationReceiverRecovery receivePacket): sender RakNet clocks are per-process in Wasm, so raw timestamps skew against step()'s local time
			long long clockOffsetMs;
			int clockSamples;                                                    // packets used for the offset estimate; frozen after the first 30 so later transit jitter cannot shift stored history timestamps
#endif

		public:
			InterpolatingPhysicsReceiver(Replicator* replicator);                  // 004b5e80
			/*override*/ virtual void step(unsigned int time);                     // 004c8fa0 (open)
			/*override*/ virtual void receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp); // 004c9120 (open)
		};
	}
}
