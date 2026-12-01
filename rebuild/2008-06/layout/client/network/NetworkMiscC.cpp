// 00496c20: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <string>
#include <boost/shared_ptr.hpp>

typedef boost::shared_ptr<void> Shared;

namespace RBX {
    void __cdecl makeGuidString(std::string& s);
}

struct S {
    std::string first;
    std::string second;
    Shared owner;
    Shared empty;
    S(const char* text, Shared value);
};

S::S(const char* text, Shared value)
    : first(), second(text), owner(value), empty()
{
    RBX::makeGuidString(first);
}

#undef _RELEASEASSERT // 004b7f20 builds its ConstProperty without RBXASSERT(isMemberOf): 00570c40 has one caller in the exe
// 2008-06 native RBX::Network::Replicator::ReplicatorStatsItem rows that do not depend on the (partial) Replicator
// layout (inactive); evidence in native-headers/Network/Replicator2008.h. Verified by
// tests/record_native_network_replicator2008.py. Original bodies: Creatable<Instance>::create<ReplicatorStatsItem,
// shared_ptr<Replicator>, RakNetStatistics*> 004b7e50 (Replicator::createStatsItems 004b82d0 calls it) and
// shared_ptr<ReplicatorStatsItem>(ReplicatorStatsItem*, Creatable<Instance>::Deleter) 004acf50. The constructor
// 004b62c0 and update 004b6530 read Replicator members past +0x2b90 and stay open; the implicit destructor 004b6690,
// deleting destructor 004b6710 and its thunks are only emitted with the constructor's vtable.
// Replicator members here: getDefault 004b4bb0, getSharedDictionary 004b6730, writeProperties 004b7f20 (parked);
// serializeValue 004b6890.
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "util/standardout.h"
#include "BitStream.h"
#include "RakPeerInterface.h"
#include "RakNetStatistics.h"
#include "security/SecurityContext.h"
#include "v8datamodel/PartInstance.h"
#include <typeinfo>

namespace RBX
{
	// Same inline definition as AppUnit558_2008Instance.cpp (reflection/member.h only declares it); the target inlines it.
	template<>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator&
	Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator::operator++()
	{
		++iter;
		return *this;
	}

	namespace Network
	{
		// 004b4bb0 (donor Replicator::getDefault; Impersonator(Replicator) 0042bc10, map find 00591bd0 and operator[]
		// 00592610 (both identical-code folded with other pointer-keyed maps), AbstractFactoryProduct<Instance>::create
		// 00420190, "Replication: Can't create default object of type %s" 00824de4 at MESSAGE_ERROR).
		const Instance* Replicator::getDefault(const Name& className)
		{
			Security::Impersonator impersonate(Security::Replicator);

			std::map<const Name*, boost::shared_ptr<Instance> >::iterator iter = defaultObjects.find(&className);

			if (iter == defaultObjects.end())
			{
				boost::shared_ptr<Instance> instance = AbstractFactoryProduct<Instance>::create(className);

				if (!instance)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: Can't create default object of type %s", className.c_str());
				}

				defaultObjects[&className] = instance;
				return instance.get();
			}
			else
			{
				return iter->second.get();
			}
		}

		// 004b6730 (donor Replicator::getSharedDictionary; strings +0x2b90 find 00591bd0 / operator[] 00592610 (identical-
		// code folded), new(0x2a24) SharedStringDictionary 004b3d10, shared_count(SharedStringDictionary*) 004b5d20).
		SharedStringDictionary& Replicator::getSharedDictionary(const Reflection::PropertyDescriptor& descriptor)
		{
			std::map<const Reflection::PropertyDescriptor*, boost::shared_ptr<SharedStringDictionary> >::iterator iter = strings.find(&descriptor);

			if (iter == strings.end())
			{
				boost::shared_ptr<SharedStringDictionary> result(new SharedStringDictionary);

				strings[&descriptor] = result;
				return *result;
			}
			else
			{
				return *iter->second;
			}
		}

		// 004b6890 (donor Replicator::serializeValue). StringSender::serializeString 004a83e0 and IdSerializer::serializeRef
		// 004a8b90 are in AppUnit49C_2008IdSerializerTemplates.cpp. Branch order and callees read from the target:
		// singleton<std::string> 0056cdf0 -> getSharedDictionary 004b6730 + serializeString; <bool> 0056cc30 ->
		// getValue<bool> 004ad000 + operator<<(bool) 004a5b10; <int> 0056cbc0 -> 004ad060 + 004a61a0; <float> 0056cca0
		// -> 004ad0c0 + 004a6400; <double> 0056cd10 -> serialize<double> 004ae7b0; <BrickColor> 0056d120 -> 004a7570;
		// <Color3> 0056cf40 -> 004ada80; <Vector3> 0056ce60 -> PartInstance::prop_Size 00976148 ? writeBrickVector
		// 004a6700 (getValue<Vector3> 004accd0) : serialize<Vector3> 004acd30; <CoordinateFrame> 00599a00 -> 004adaa0;
		// dynamic_cast EnumPropertyDescriptor (0092fea4) -> serializeEnum 004a5a30; RefPropertyDescriptor (0092fe70) ->
		// serializeRef; <ContentId> 0056cd80 -> 004a6d00 (serialize<std::string>: the ContentId instance is identical-code
		// folded or the 2008 source streams the content string). The bool argument is never read in 2008.
		void Replicator::serializeValue(const Reflection::ConstProperty& property, bool, RakNet::BitStream& stream)
		{
			if (property.getDescriptor().type == Reflection::Type::singleton<std::string>())
				getSharedDictionary(property.getDescriptor()).serializeString(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<bool>())
				stream << property.getValue<bool>();
			else if (property.getDescriptor().type == Reflection::Type::singleton<int>())
				stream << property.getValue<int>();
			else if (property.getDescriptor().type == Reflection::Type::singleton<float>())
				stream << property.getValue<float>();
			else if (property.getDescriptor().type == Reflection::Type::singleton<double>())
				serialize<double>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<BrickColor>())
				serialize<BrickColor>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Color3>())
				serialize<G3D::Color3>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector3>())
			{
				if (&property.getDescriptor() == &PartInstance::prop_Size)
					writeBrickVector(stream, property.getValue<G3D::Vector3>());
				else
					serialize<G3D::Vector3>(property, stream);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::CoordinateFrame>())
				serialize<G3D::CoordinateFrame>(property, stream);
			else if (dynamic_cast<const Reflection::EnumPropertyDescriptor*>(&property.getDescriptor()))
				serializeEnum(property, stream);
			else if (dynamic_cast<const Reflection::RefPropertyDescriptor*>(&property.getDescriptor()))
				serializeRef(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<ContentId>())
				serialize<std::string>(property, stream);
		}

		// 004b7f20 (name INFERRED, see Replicator2008.h; getDefault 004b4bb0, serializeValue 004b6890,
		// operator<<(bool) 004a5b10, NetworkSettings::singleton 0049e890 +0x131 / +0x132, StandardOut::print 005693a0).
		// PARKED, not exact (848 of 938 bytes): same control flow and calls, but the target inlines the StandardOut
		// shared_ptr release after the "1 bit" and "%d bits" prints (lock xadd, ebx = -1) and calls ~shared_ptr
		// 00600660 only after the "(default)" print; this compile calls 00600660 after all three prints.
		// Building the ConstProperty first and reading the descriptor through it gives the target's stack slots
		// (described instance at esp+0x14, end at the argument slot); first divergence is now insn 28 (004b7f75).
		// Rejected: ConstProperty from *iter (does not compile: Describing is Property), RBXASSERT(isMemberOf)
		// active (target has no 00570c40 call), "%d bits" branch written before the "(default)" branch (same object,
		// also with this form), a descriptor reference taken from property.getDescriptor() (first divergence insn 20).
		void Replicator::writeProperties(const Instance* instance, RakNet::BitStream& stream)
		{
			const Instance* defaultInstance = getDefault(instance->getClassName());

			Reflection::ConstPropertyIterator iter = instance->properties_begin();
			Reflection::ConstPropertyIterator end = instance->properties_end();
			for (; iter != end; ++iter)
			{
				Reflection::ConstProperty property(iter.getDescriptor(), instance);
				if (property.getDescriptor().canStreamWrite() && &property.getDescriptor() != &Instance::propParent)
				{
					if (typeid(bool) == property.getDescriptor().type.type)
					{
						serializeValue(property, false, stream);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, 1 bit", property.getDescriptor().type.name.c_str(), property.getDescriptor().name.c_str());
					}
					else if (defaultInstance && property.getDescriptor().equalValues(instance, defaultInstance))
					{
						stream << true;
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, 1 bit (default)", property.getDescriptor().type.name.c_str(), property.getDescriptor().name.c_str());
					}
					else
					{
						int bits = stream.GetNumberOfBitsUsed();
						stream << false;
						serializeValue(property, false, stream);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, %d bits", property.getDescriptor().type.name.c_str(), property.getDescriptor().name.c_str(), stream.GetNumberOfBitsUsed() - bits);
					}
				}
			}
		}

		// 004b6530 (donor Replicator::ReplicatorStatsItem::update without the 2007 bps row): peer slots GetLowestPing
		// 0x94, GetAveragePing 0x8c, GetLastPing 0x90 (twice), formatValue(double, const char*, ...) 005c8f20 with
		// "%d avg:%d best:%d" 00825008, formatValue<unsigned int> 005c9140 on waitItems.size() (+0x2b70),
		// "%.1g%%" 00825000, formatMem 005c8ea0.
		void Replicator::ReplicatorStatsItem::update()
		{
			if (replicator->peer)
			{
				ping->formatValue(
					replicator->peer->GetLastPing(replicator->remotePlayerId),
					"%d avg:%d best:%d",
					replicator->peer->GetLastPing(replicator->remotePlayerId),
					replicator->peer->GetAveragePing(replicator->remotePlayerId),
					replicator->peer->GetLowestPing(replicator->remotePlayerId)
				);

				waitingRefs->formatValue(replicator->waitItems.size());

				// INFERRED: double holder (the donor has float ratio): the target divides with float conversions (fadd dword
				// 2^32) but never rounds the quotient to a float before both uses.
				double ratio = (float)statistics->messagesTotalBitsResent / statistics->totalBitsSent;
				packetLoss->formatValue(ratio, "%.1g%%", ratio * 100.0);

				instanceSize->formatMem(instanceCount != 0 ? instanceBits / (instanceCount * 8) : 0);
			}
		}

		// 004b62c0 (donor Replicator::ReplicatorStatsItem constructor, 2008 profiler tree read from the target): Item()
		// 0045ebe0, createChildItem 005c9c70 ("Ping" 00824f34, "Packet Loss" 00824f14, "Instance size (In)" 00824f00,
		// "Waiting Refs" 00824ef0), createBoundChildItem(const Profiler&) 005ca240 on the Replicator profilers
		// +0x2d1c..+0x2d48 (read through the argument), createBoundChildItem<bool> 004b60c0 ("Bandwidth Exceeded"
		// 00824f20, statistics->bandwidthExceeded +0xc4). Emitting it also emits the implicit destructor 004b6690 and
		// the deleting destructor 004b6710 with the vtable 00824fbc.
		Replicator::ReplicatorStatsItem::ReplicatorStatsItem(const boost::shared_ptr<Replicator>& replicator, const RakNetStatistics* statistics)
			: replicator(replicator),
			  statistics(statistics),
			  instanceCount(0),
			  instanceBits(0)
		{
			ping = createChildItem("Ping");
			// A named item: the target calls 005ca240 before pushing the arguments of 004b60c0.
			Item* bitsSent = createBoundChildItem(*replicator->profileBitsSent);
			bitsSent->createBoundChildItem<bool>("Bandwidth Exceeded", statistics->bandwidthExceeded);

			packetLoss = createChildItem("Packet Loss");
			createBoundChildItem(*replicator->profileBitsReceived);
			createBoundChildItem(*replicator->profileUnsplitMessagesSent);
			createBoundChildItem(*replicator->profileSplitMessagesSent);

			Item* rep = createBoundChildItem(*replicator->profileReplication);
			rep->createBoundChildItem(*replicator->profileDataListening);
			rep->createBoundChildItem(*replicator->profileDataOut);
			Item* physicsOut = rep->createBoundChildItem(*replicator->profilePhysicsOut);
			physicsOut->createBoundChildItem(*replicator->profileStep);
			physicsOut->createBoundChildItem(*replicator->profileWrite);
			rep->createBoundChildItem(*replicator->profileDataIn);
			rep->createBoundChildItem(*replicator->profilePhysicsIn);

			instanceSize = rep->createChildItem("Instance size (In)");
			waitingRefs = rep->createChildItem("Waiting Refs");
		}
	}

	template boost::shared_ptr<Network::Replicator::ReplicatorStatsItem>
	Creatable<Instance>::create<Network::Replicator::ReplicatorStatsItem, boost::shared_ptr<Network::Replicator>,
								RakNetStatistics*>(boost::shared_ptr<Network::Replicator>, RakNetStatistics*); // 004b7e50
}


// REPLICATOR_HEADER_DECLARES_STATS_AND_MARKER (header proposals, batch 47 nr01): needs
//   Network/Replicator2008.h  (Replicator, private, after readInstanceDelete):
//       void createStatsItems(Stats::StatsService* stats);                     // 004b82d0
//       void readMarker(RakNet::BitStream& inBitstream);                       // 004b8490
//   Network/ReplicatorMarker.h (Marker, public; #include "reflection/signal.h"):
//       static Reflection::SignalDesc<Marker, void(void)> event_Returned;     // 00971690
//   v8tree/Instance.h (public, after setParent): the donor inline
//       void setParent2(boost::shared_ptr<Instance> instance) { setParent(instance.get()); } // out of line 004ab530
// Measured with those three lines in scratch header copies: 004b82d0, 004b8490 and 004ab530 byte-identical
// (relocations masked). The native RakPeerInterface.h (/I{headers} first on the flags line) supplies the 2008
// SetPerConnectionOutgoingBandwidthLimit slot, which puts GetStatistics at +0x10c as in 004b8384.
#ifdef REPLICATOR_HEADER_DECLARES_STATS_AND_MARKER
#include "Network/ReplicatorMarker.h"

namespace RBX
{
	namespace Network
	{
		// 004b82d0 (donor Replicator::createStatsItems): Instance::setParent(NULL) 0055a8f0, shared_ptr reset 00456e80,
		// findFirstChildByName 00557950 ("Network" 00824384), shared_from_polymorphic_downcast 004c7530 (from the
		// enable_shared_from_this base +0xe4), shared_from 00618a40, peer->GetStatistics (slot +0x10c),
		// Creatable<Instance>::create<ReplicatorStatsItem> 004b7e50, setName (slot 1) with the name +0x110,
		// Instance::setParent2 004ab530.
		void Replicator::createStatsItems(Stats::StatsService* stats)
		{
			if (statsItem)
			{
				statsItem->setParent(NULL);
				statsItem.reset();
			}

			if (stats)
			{
				boost::shared_ptr<Stats::Item> network = shared_from_polymorphic_downcast<Stats::Item>(stats->findFirstChildByName("Network"));

				if (network)
				{
					statsItem = Creatable<Instance>::create<ReplicatorStatsItem>(shared_from(this), peer->GetStatistics(remotePlayerId));
					statsItem->setName(getName());
					statsItem->setParent2(network);
				}
			}
		}

#ifdef REPLICATOR_STATS_DUPLICATE_READMARKER // readMarker 004b8490 lives in ReplicatorReadMarker_004b8490.cpp
		// 004b8490 (donor Replicator::readMarker; caller 004b8970): operator>>(BitStream&, long&) 004a61d0,
		// NetworkSettings::singleton 0049e890 printInstances +0x131, "Received marker %d from %s" 008251c8,
		// SystemAddress::ToString 004a98b0, SignalDescriptor::findSignalInstance 0056b620 on Marker::event_Returned
		// 00971690, signal0::operator() 004b5950, deque pop_front 004ae2f0.
		void Replicator::readMarker(RakNet::BitStream& inBitstream)
		{
			long markerId;
			inBitstream >> markerId;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Received marker %d from %s", (int)markerId, remotePlayerId.ToString());
			}

			Marker::event_Returned.fire(incomingMarkers.front().get());
			incomingMarkers.pop();
		}
#endif
	}
}
#endif

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::Network::Replicator::ReplicatorStatsItem>;
template class boost::shared_ptr<RBX::Network::Replicator>;
