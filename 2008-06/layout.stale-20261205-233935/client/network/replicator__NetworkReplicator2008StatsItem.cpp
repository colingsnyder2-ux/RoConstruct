// =============================================================================
// replicator__NetworkReplicator2008StatsItem.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/replicator__NetworkReplicator2008StatsItem.cpp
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

#undef _RELEASEASSERT // 004b7f20 builds its ConstProperty without RBXASSERT(isMemberOf): 00570c40 has one caller in the exe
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
		const Instance* Replicator::getDefault(const Name& className)
		{
			Security::Impersonator impersonate(Security::Replicator);

			std::map<const Name*, boost::shared_ptr<Instance> >::iterator iter = defaultObjects.find(&className);

			if (iter == defaultObjects.end())
			{
				boost::shared_ptr<Instance> instance = AbstractFactoryProduct<Instance>::create(className);

				if (!instance)
				{
					StandardOut::singleton()->print(
						MESSAGE_ERROR,
						"Replication: Can't create default object of type %s",
						className.c_str());
				}

				defaultObjects[&className] = instance;
				return instance.get();
			}
			else
			{
				return iter->second.get();
			}
		}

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
							StandardOut::singleton()->print(
								MESSAGE_INFO,
								"   write %s %s, 1 bit",
								property.getDescriptor().type.name.c_str(),
								property.getDescriptor().name.c_str());
					}
					else if (defaultInstance && property.getDescriptor().equalValues(instance, defaultInstance))
					{
						stream << true;
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(
								MESSAGE_INFO,
								"   write %s %s, 1 bit (default)",
								property.getDescriptor().type.name.c_str(),
								property.getDescriptor().name.c_str());
					}
					else
					{
						int bits = stream.GetNumberOfBitsUsed();
						stream << false;
						serializeValue(property, false, stream);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(
								MESSAGE_INFO,
								"   write %s %s, %d bits",
								property.getDescriptor().type.name.c_str(),
								property.getDescriptor().name.c_str(),
								stream.GetNumberOfBitsUsed() - bits);
					}
				}
			}
		}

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
				double ratio = (float)statistics->messagesTotalBitsResent / statistics->totalBitsSent;
				packetLoss->formatValue(ratio, "%.1g%%", ratio * 100.0);

				instanceSize->formatMem(instanceCount != 0 ? instanceBits / (instanceCount * 8) : 0);
			}
		}

		Replicator::ReplicatorStatsItem::ReplicatorStatsItem(const boost::shared_ptr<Replicator>& replicator, const RakNetStatistics* statistics)
			: replicator(replicator),
			  statistics(statistics),
			  instanceCount(0),
			  instanceBits(0)
		{
			ping = createChildItem("Ping");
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

#ifdef REPLICATOR_HEADER_DECLARES_STATS_AND_MARKER
#include "Network/ReplicatorMarker.h"

namespace RBX
{
	namespace Network
	{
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

template class boost::shared_ptr<RBX::Network::Replicator::ReplicatorStatsItem>;
template class boost::shared_ptr<RBX::Network::Replicator>;
