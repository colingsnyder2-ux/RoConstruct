#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)
// 2008-06 native RBX::Network::Replicator item/sender rows (inactive): Replicator::ItemSender::~ItemSender 004aba60,
// Replicator::MarkerItem::write 004ae9a0, Replicator::remoteDeleteOnDisconnect 004ab960, ChangePropertyItem::write
// 004b6d10 (near miss), getPlayer 004ae860, closeConnection 004aafd0, requestCharacter 004b49e0 and the +0x2c38 map
// members (implicit ReplicationData destructor 004ab8c0). Shapes after the donor
// tools/rbxgs Client/Network/Replicator.cpp; declarations in native-headers/Network/Replicator2008.h.
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Players.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/ModelInstance.h"
#include "BitStream.h"
#include "Network/Player.h"
#include <typeinfo>
#include "v8datamodel/PartInstance.h" // PartInstance::prop_Size (deserializeValue 004b6ab0)
#include "util/scopedassign.h"
#include "v8datamodel/Camera.h" // wantReplicate 004aaf90
#include <stdexcept>
#include <boost/bind.hpp> // disconnectReplicationData 004afd00 (visitChildren instance 004ae690)

namespace RBX
{
	// Same inline shape as the ConstIterator definition in NetworkReplicator2008StatsItem.cpp (reflection/member.h
	// only declares it); readProperties 004b6f00 inlines the checked vector-iterator increment.
	template<>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator&
	Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator::operator++()
	{
		++iter;
		return *this;
	}

	namespace Network
	{
		// 004aba60: a partly filled packet is terminated with ItemTypeEnd and sent (peer slot 0x34 Send, MEDIUM_PRIORITY,
		// RELIABLE_ORDERED, channel 0, remotePlayerId, no broadcast), then the stream is reset.
		Replicator::ItemSender::~ItemSender()
		{
			int bytesUsed = bitStream.GetNumberOfBytesUsed();
			if (bytesUsed > 0)
			{
				Item::writeItemType(bitStream, Item::ItemTypeEnd);
				peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, replicator.remotePlayerId, false);
			}
			bitStream.Reset(); // outside the if in the target (jle lands on the Reset call)
		}

		// 004ab5d0 (donor Replicator::Item::writeItemType): Delete/New/ChangeProperty are 2-bit codes, every other type is
		// the 2-bit escape 0 followed by the full 32-bit value.
		void Replicator::Item::writeItemType(RakNet::BitStream& stream, ItemType value)
		{
			if (value >= ItemTypeDelete && value <= ItemTypeChangeProperty)
			{
				stream.WriteBits((unsigned char*)&value, 2, true);
			}
			else
			{
				unsigned char zero = 0;
				stream.WriteBits(&zero, 2, true);
				stream.Write(value);
			}
		}

		// 004ae9a0
		void Replicator::MarkerItem::write(RakNet::BitStream& bitStream)
		{
			writeItemType(bitStream, ItemTypeMarker);
			bitStream << (int)id;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication: Sending marker %d to %s", id, replicator.remotePlayerId.ToString(true));
			}

			replicator.onSentMarker(id);
		}

		// 004ab960 (virtual slot 20): exact with the donor if/else inline isDescendentOf shape (helper above), which lays
		// the `mov al,1; ret 4` block first. Rejected: raw member comparison with `if (...) return true` (59 B, block
		// order swapped), locals, single `return a || b` (63 B), direct `return instance == findLocalCharacter` (63 B).
		// INFERRED: the donor v8tree/Instance.h inline isDescendentOf body (if/else form); the native Instance.h declares
		// it out of line only (00422ae0), so the inlined first level is spelled here.
		static inline bool isDescendentOfInline(const Instance* self, const Instance* ancestor)
		{
			Instance* thisParent = self->getParent();
			if (ancestor == thisParent)
				return true;

			if (thisParent)
				return thisParent->isDescendentOf(ancestor);
			else
				return false;
		}

		bool Replicator::remoteDeleteOnDisconnect(const Instance* instance) const
		{
			// The target inlines the first level of Instance::isDescendentOf (004ab960 compares the +0x104 parent with
			// players, then calls 00422ae0 on the parent).
			if (isDescendentOfInline(instance, players))
				return true;

			if (instance == Players::findLocalCharacter(instance))
				return true;

			return false;
		}

		// 004b6d10 (donor Replicator::ChangePropertyItem::write; statement order after the server-verified mined analog
		// src/2008-06/004b6d10.cpp). The 2008 replication-scope test is a lookup of the instance in the +0x2c38 map
		// (find 004adfd0) instead of the donor isInReplicationScope; writeItemType 004ab5d0, serializeId 004a8ae0,
		// propNames.send 004aeba0, NetworkSettings printProperties (+0x132), registerGuid 0049bba0,
		// Guid::readableString 004aadd0, "Replication: %s:%s.%s >> %s" 0082501c, serializeValue 004b6890.
		// NEAR MISS (nw04 b23, parked after 3 hypotheses): 491 B vs 490 B. The target loads the instance pointer once into
		// edi before registerGuid and keeps it (lea ebp,[edi+0x10] for getClassName, lea ecx,[edi+8] for the guid); this
		// compile reloads [esi+0xc] after the call. Rejected: (1) separate registerGuid statement on instance.get()
		// (515 B, plus an RBXASSERT compare fixed by the #undef above); (2) a local Instance* for registerGuid /
		// getClassName / getGuid (482 B, lea ebp computed after the call); (3) this comma form inside the argument list.
		// Likely needs the 2008 GuidItem::getGuid() that registers itself (util/GuidItem.h proposal).
		void Replicator::ChangePropertyItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.containerConnections.find(instance.get()) != replicator.containerConnections.end())
			{
				writeItemType(bitStream, ItemTypeChangeProperty);

				replicator.serializeId(bitStream, instance.get());
#ifdef REPLICATOR_HEADER_DECLARES_SEND_BY_POINTER
				replicator.propNames.send(bitStream, &desc);
#else
				replicator.propNames.send(bitStream, desc);
#endif

				if (NetworkSettings::singleton().printProperties)
				{
					// INFERRED: the target registers the guid (0049bba0) inside the argument list, right before
					// Guid::readableString reads it inline (the 2008 getGuid() registers first; util/GuidItem.h proposal).
					StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s.%s >> %s",
						instance->getClassName().c_str(),
						(const_cast<Instance*>(instance.get())->registerGuid(), instance->getGuid()).readableString(4).c_str(),
						desc.name.c_str(),
						replicator.remotePlayerId.ToString(true));
				}

				replicator.serializeValue(Reflection::ConstProperty(desc, instance.get()), true, bitStream);
			}
		}

		// 004afc70 (donor Replicator::NewInstanceItem constructor; identity: stores vtable 00824b20 whose slot 1 is the
		// write 004b8620, called from the descendant-added handler 004aff70 after new(0x10)). The 2008 constructor also
		// records the instance in pendingNewInstances +0x2c90 (set insert 005e8c40, identical-code folded).
		Replicator::NewInstanceItem::NewInstanceItem(Replicator& replicator, const boost::shared_ptr<Instance>& instance)
			: Item(replicator),
			  instance(instance)
		{
			replicator.pendingNewInstances.insert(instance.get());
		}

		// 004afe90 (donor Replicator::DeleteInstanceItem constructor; vtable 00824b2c, slot 1 write 004b47b0, which
		// erases the instance from pendingDeleteInstances as the donor DeleteInstanceItem::write does). The 2008
		// constructor records the instance in pendingDeleteInstances +0x2cb0 (same folded set insert 005e8c40).
		Replicator::DeleteInstanceItem::DeleteInstanceItem(Replicator& replicator, const boost::shared_ptr<const Instance>& instance)
			: Item(replicator),
			  instance(instance)
		{
			replicator.pendingDeleteInstances.insert(instance.get());
		}

		// INFERRED: models the 2008 getGuid() that registers the guid before returning it (0049bba0 then the inline
		// `lea ecx,[instance+8]`, the instance pointer loaded once): util/GuidItem.h proposal. Unit-local, no body.
		static inline const Guid& registeredGuidOf(const Instance* instance)
		{
			const_cast<Instance*>(instance)->registerGuid();
			return instance->getGuid();
		}

		// 004b47b0 (donor Replicator::DeleteInstanceItem::write, vtable 00824b2c slot 1; catch(std::runtime_error&)
		// funclet 004b4965 returns to 004b486c). Identity: pendingDeleteInstances +0x2cb0 erase 005e9f60,
		// "Replication: ~NULL >> %s" 00824d24 (MESSAGE_ERROR), writeItemType 004ab5d0 (ItemTypeDelete), serializeId
		// 004a8ae0, printInstances +0x131, registerGuid 0049bba0, Guid::readableString 004aadd0,
		// "Replication: ~%s:%s >> %s" 00824d08, catch print "Replication: ~%s >> %s, %s" 00824cec (MESSAGE_ERROR,
		// e.what() last); remotePlayerId +0x2d54 ToString(true) 004a98b0. The 2008 strings differ from the donor's.
		void Replicator::DeleteInstanceItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.pendingDeleteInstances.erase(instance.get()))
			{
				if (!instance)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: ~NULL >> %s", replicator.remotePlayerId.ToString(true));
					return;
				}

				try
				{
					writeItemType(bitStream, ItemTypeDelete);
					replicator.serializeId(bitStream, instance.get());

					if (NetworkSettings::singleton().printInstances)
					{
						// INFERRED: registerGuid (0049bba0) runs right before readableString, as in ChangePropertyItem::write.
						StandardOut::singleton()->print(MESSAGE_INFO, "Replication: ~%s:%s >> %s",
							instance->getClassName().c_str(),
							registeredGuidOf(instance.get()).readableString(4).c_str(),
							replicator.remotePlayerId.ToString(true));
					}
				}
				catch (std::runtime_error& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: ~%s >> %s, %s",
						instance->getClassName().c_str(),
						replicator.remotePlayerId.ToString(true),
						e.what());
				}
			}
		}

		// INFERRED: donor Replicator.cpp inline helper (no standalone body in the client: onParentChanged 004b01e0
		// tests the set erase 005e9f60 result through `setne al; test al,al`).
		inline bool Replicator::removeFromPendingNewInstances(const Instance* instance)
		{
			bool removed = pendingNewInstances.erase(instance) != 0;
			return removed;
		}

		// 004afd00 (donor Replicator::disconnectReplicationData; thiscall, shared_ptr by value, ret 8). Identity: the
		// containerConnections (+0x2c38) find 004adfd0, the recursive visitChildren instance 004ae690 over a
		// bind(&Replicator::disconnectReplicationData, this, _1) (the bound pointer is 004afd00 itself), both
		// connection disconnects 00595230 on node +0x18 / +0x28, the removeOnClose test with setParent(NULL) 0055a8f0
		// and the map erase 004aed00; callers onParentChanged 004b01e0 and the delete reader 004b0800.
		bool Replicator::disconnectReplicationData(boost::shared_ptr<Instance> instance)
		{
			if (!instance)
				return false;

			std::map<const Instance*, ReplicationData>::iterator iter = containerConnections.find(instance.get());
			if (iter == containerConnections.end())
				return false;

			instance->visitChildren(boost::bind(&Replicator::disconnectReplicationData, this, _1));

			closeReplicationItem(*iter);   // inlined 004ab850 (one checked dereference after the visit)
			containerConnections.erase(iter);
			return true;
		}

		// 004b01e0 (donor Replicator::onParentChanged; identity: the parent lookup in the +0x2c38 map (find
		// 004adfd0 on instance +0x104), new(0x14) ChangePropertyItem with Instance::propParent 00973d34 and
		// shared_ptr<Item> 004ac160, else disconnectReplicationData 004afd00, pendingNewInstances erase and new(0x10)
		// DeleteInstanceItem 004afe90 with shared_ptr<Item> 004ac1f0; list push_back 004ad860 / 004acb50).
		void Replicator::onParentChanged(boost::shared_ptr<Instance> instance)
		{
			if (containerConnections.find(instance->getParent()) != containerConnections.end())
			{
				pendingItems.push_back(boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, Instance::propParent)));
			}
			else
			{
				disconnectReplicationData(instance);

				if (!removeFromPendingNewInstances(instance.get()))
				{
					pendingItems.push_back(boost::shared_ptr<Item>(new DeleteInstanceItem(*this, instance)));
				}
			}
		}

		// 004b6f00 (donor Replicator::readProperties; identity: the reader twin of writeProperties 004b7f20, strings
		// "   read %s %s, 1 bit" 00825070, "   read %s %s, 1 bit (default)" 00825050, "   read %s %s, %d bits"
		// 00825038; operator>>(bool) 004a5b30, setValue<bool> 004ad1e0, deserializeValue 004b6ab0, NetworkSettings
		// printInstances +0x131 / printProperties +0x132, StandardOut::print 005693a0). Every streamed property except
		// Instance::propParent: a bool is read in place, any other first reads the "equals default" bit.
		// NEAR MISS (nw01 b26, parked): 791 of 846 bytes, identical except that the target expands the StandardOut
		// shared_ptr release after the "1 bit" print (lock xadd pair) where this compile calls ~shared_ptr 00600660,
		// the same residual as writeProperties 004b7f20. Rejected: (1) every read through property.getDescriptor()
		// (815 B, frame 4 bytes short, stream kept in ebx); (2) the named descriptor reference below fixed the frame.
		void Replicator::readProperties(RakNet::BitStream& stream, Instance* instance)
		{
			Reflection::PropertyIterator iter = instance->properties_begin();
			Reflection::PropertyIterator end = instance->properties_end();
			for (; iter != end; ++iter)
			{
				Reflection::Property property = *iter;
				const Reflection::PropertyDescriptor& descriptor = property.getDescriptor();
				if (descriptor.canStreamWrite() && &descriptor != &Instance::propParent)
				{
					if (typeid(bool) == descriptor.type.type)
					{
						bool value;
						stream >> value;
						if (property.getInstance())
							property.setValue<bool>(value);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   read %s %s, 1 bit", descriptor.type.name.c_str(), descriptor.name.c_str());
					}
					else
					{
						bool equalValues;
						stream >> equalValues;
						if (equalValues)
						{
							if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
								StandardOut::singleton()->print(MESSAGE_INFO, "   read %s %s, 1 bit (default)", descriptor.type.name.c_str(), descriptor.name.c_str());
						}
						else
						{
							int bits = stream.GetReadOffset();
							deserializeValue(stream, property);
							if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
								StandardOut::singleton()->print(MESSAGE_INFO, "   read %s %s, %d bits", descriptor.type.name.c_str(), descriptor.name.c_str(), stream.GetReadOffset() - bits + 1);
						}
					}
				}
			}
		}

		// 004b6ab0 (donor Replicator::deserializeValue; identity: the mirror of serializeValue 004b6890 with the same
		// Type::singleton order 0056cdf0 .. 0056cd80, reading through operator>> 004a5b30 / 004a6250 and the
		// deserialize<T> instances 004adac0 (float), 004ae7d0 (double), 004a75b0 (BrickColor), 004adaf0 (Color3),
		// 004acdb0 (Vector3), 004adb20 (CoordinateFrame), deserializeEnum 004a5a70, StringReceiver::deserializeString
		// 004a7150 at SharedStringDictionary +0xe24, readBrickVector 004a67c0 for PartInstance::prop_Size 00976148 and
		// deserialize<std::string> 004a6d60 for ContentId). ScopedAssign<const Property*> over deserializeProperty
		// +0x2cd4 (restored at the shared exit). bool / int are expanded in place (setValue<bool> 004ad1e0, <int>
		// 004ad240 behind the property.getInstance() test), the other types call their deserialize<T>.
		// The Ref branch calls IdSerializer::deserializeRef (thiscall 004a9440, declared in Network/IdSerializer.h).
		void Replicator::deserializeValue(RakNet::BitStream& stream, Reflection::Property& property)
		{
			ScopedAssign<const Reflection::Property*> assign(deserializeProperty, &property);

			if (property.getDescriptor().type == Reflection::Type::singleton<std::string>())
				getSharedDictionary(property.getDescriptor()).deserializeString(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<bool>())
			{
				bool value;
				stream >> value;
				if (property.getInstance())
					property.setValue<bool>(value);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<int>())
			{
				int value;
				stream >> value;
				if (property.getInstance())
					property.setValue<int>(value);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<float>())
				deserialize<float>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<double>())
				deserialize<double>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<BrickColor>())
				deserialize<BrickColor>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Color3>())
				deserialize<G3D::Color3>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector3>())
			{
				if (&property.getDescriptor() == &PartInstance::prop_Size)
				{
					G3D::Vector3 value;
					readBrickVector(stream, value);
					if (property.getInstance())
						property.setValue<G3D::Vector3>(value);
				}
				else
					deserialize<G3D::Vector3>(property, stream);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::CoordinateFrame>())
				deserialize<G3D::CoordinateFrame>(property, stream);
			else if (dynamic_cast<const Reflection::EnumPropertyDescriptor*>(&property.getDescriptor()))
				deserializeEnum(property, stream);
			else if (dynamic_cast<const Reflection::RefPropertyDescriptor*>(&property.getDescriptor()))
				deserializeRef(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<ContentId>())
				deserialize<std::string>(property, stream);
		}

		// 004b7a30 (donor Replicator::readChangedProperty; identity: strings "Replication: %s-%s.%s << %s" 0082515c
		// and "Replication rejected property: %s-%s.%s << %s" 0082512c, deserializeInstanceRef 004a8b60, the inline
		// propNames receive (+0x2c30 bits, +0x2c24 descriptors), printProperties +0x132, Guid::Data::readableString
		// 005a8440, SystemAddress::ToString 004a98b0, virtual slot 16 (replicates) on the instance, deserializeValue
		// 004b6ab0). The 2008 body reads a rejected property into a property without instance (the value is still
		// consumed from the stream) instead of the donor skipValue, and records the property name at +0x2d60.
		void Replicator::readChangedProperty(RakNet::BitStream& stream)
		{
			Instance* instance;
			Guid::Data id;
			deserializeInstanceRef(stream, instance, id);

			const Reflection::PropertyDescriptor* descriptor;
			propNames.receive(stream, descriptor);

			if (NetworkSettings::singleton().printProperties)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s-%s.%s << %s",
					instance ? instance->getClassName().c_str() : "?",
					id.readableString(4).c_str(),
					descriptor->name.c_str(),
					remotePlayerId.ToString(true));
			}

			if (!replicates(instance))
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, "Replication rejected property: %s-%s.%s << %s",
					instance ? instance->getClassName().c_str() : "?",
					id.readableString(4).c_str(),
					descriptor->name.c_str(),
					remotePlayerId.ToString(true));
				instance = NULL;
			}

			Reflection::Property property(*descriptor, instance);
			deserializeValue(stream, property);
			lastReceivedName = &descriptor->name;
		}

#ifdef NATIVE_REPLICATOR_DESERIALIZE_REF
		// 004b0800 (donor Replicator::readInstanceDelete; identity: strings "Replication: ~%s:%d << %s" 00824b4c,
		// "NULL" 00824858, "Replication ~??? << %s" 00824b34, deserializeInstanceRef 004a8b60, shared_from<Instance>
		// 00618a40, printInstances +0x131, disconnectReplicationData 004afd00, pendingNewInstances erase 005e9f60,
		// ScopedAssign of removingInstance +0x2cd8 around Instance::setParent(NULL) 0055a8f0, then
		// IdSerializer::resolvePendingBindings(NULL, id) 004a9250). The 2008 print guards the class name against a
		// NULL instance and prints the received id rather than the instance guid.
		// NEAR MISS, parked (nw01 b27; all callees now declared, compiled with the guard defined): 623 of 627 B. The
		// target reloads `instance` ([esp+0x54]) after the ScopedAssign store `mov [esi],ecx` and before setParent;
		// this compile reuses ecx (downstream: the hold shared_ptr release blocks are laid out in the other order).
		// Rejected: (1) pendingNewInstances.erase(instance) instead of the inline helper (608 B); (2) a
		// `const Instance*` removingInstance with ScopedAssign<const Instance*> (scratch header; still 623 B);
		// (3) `Instance* instance = NULL` (632 B, prologue differs); (4, nw03 b36) a by-value ScopedAssign newValue
		// (scratch copy, still 623 B). SOLVED in a scratch measurement (nw03 b36): with the donor ScopedAssign
		// constructor body `*this->value = newValue;` (tools/openrbx util/scopedassign.h; the native core
		// util/scopedassign.h writes `value = newValue` through the parameter reference) this body is 627 B IDENTICAL and
		// the unit gains 004b0800 plus its EH handler 007c8659 with no loss. Remaining blocker: that one-line change to
		// core util/scopedassign.h (proposal). Guarded until it lands.
		void Replicator::readInstanceDelete(RakNet::BitStream& stream)
		{
			Instance* instance;
			Guid::Data id;
			if (deserializeInstanceRef(stream, instance, id))
			{
				boost::shared_ptr<Instance> hold = shared_from(instance);

				if (NetworkSettings::singleton().printInstances)
				{
					StandardOut::singleton()->print(MESSAGE_INFO, "Replication: ~%s:%d << %s",
						instance ? instance->getClassName().c_str() : "NULL",
						id.readableString(4).c_str(),
						remotePlayerId.ToString(true));
				}

				if (disconnectReplicationData(hold))
				{
					removeFromPendingNewInstances(instance);

					ScopedAssign<Instance*> assign(removingInstance, instance);
					instance->setParent(NULL);
				}
			}
			else if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication ~??? << %s", remotePlayerId.ToString(true));
			}

			resolvePendingBindings(NULL, id);
		}
#endif

		// 004ae860 (donor Replicator.h inline getPlayer; findTargetPlayer slot 17, shared_from<Player> 00618a40)
		boost::shared_ptr<Instance> Replicator::getPlayer()
		{
			return shared_from(findTargetPlayer());
		}

		// 004aaf90 (donor Replicator::wantReplicate, vtable 008254fc slot 18; identity: decorated name
		// ?wantReplicate@Replicator@Network@RBX@@MBE_NPBVInstance@3@@Z, __RTDynamicCast from Instance 0092907c to
		// Camera 0093ab54, `sete al`, ret 4).
		bool Replicator::wantReplicate(const Instance* source) const
		{
			return dynamic_cast<const Camera*>(source) == NULL ? true : false;
		}

		// 004aafd0 (donor Replicator::closeConnection; the 2008 body tests peer first): CloseConnection slot 0x64.
		void Replicator::closeConnection()
		{
			if (peer)
				peer->CloseConnection(remotePlayerId, true);
			setParent(NULL);
		}

		// 004b49e0 (donor Replicator::requestCharacter; the 2008 body first throws without a connection):
		// "Attempting to send a Character request without a connection" 00824da8 / "... without a local Player"
		// 00824d68, operator<<(uchar) 004a6350 with 0x4c (2008 ID_REQUEST_CHARACTER), serializeId 004a8ae0,
		// printInstances (+0x131), registerGuid 0049bba0, Guid::Data::readableString 005a8440,
		// "Replicator: Requesting character for %s" 00824d40, Send(MEDIUM_PRIORITY, RELIABLE_ORDERED, 0).
		void Replicator::requestCharacter()
		{
			if (!peer)
				throw std::runtime_error("Attempting to send a Character request without a connection");

			Player* player = findTargetPlayer();
			if (!player)
				throw std::runtime_error("Attempting to send a Character request without a local Player");

			RakNet::BitStream bitStream;
			bitStream << (unsigned char)0x4c; // ID_REQUEST_CHARACTER

			serializeId(bitStream, player);

			if (NetworkSettings::singleton().printInstances)
			{
				// INFERRED: the target registers the guid (0049bba0) before copying it inline (+8 / +0xc).
				player->registerGuid();
				Guid::Data id;
				player->getGuid().extract(id);

				StandardOut::singleton()->print(MESSAGE_INFO, "Replicator: Requesting character for %s", id.readableString(4).c_str());
			}

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}

		// 004aeba0 (registry placeholder func_004aeba0, 102 B, thiscall ret 8): DescriptorDictionary<Descriptor>::send,
		// declared by Network/Replicator2008.h; called by ChangePropertyItem::write 004b6d10 on propNames (+0x2bf4) and by
		// 004b8781. Body: map::find 00451600 (COMDAT) keyed by the descriptor address, the checked iterator ->second
		// (two _invalid_parameter_noinfo tests), then BitStream::WriteBits 004a5600 of `bits` (+0x20), right aligned.
		// Batch 55 r02pn: the target passes the address of the incoming argument slot itself as the map::find key
		// (`lea eax,[esp+0x20]`, no temporary), so the parameter is the key type `const Descriptor*`, not a reference
		// (a reference needs a spilled &descriptor temporary: 110 B). With the pointer parameter this body measured
		// 102 B, IDENTICAL (relocs masked) against 004aeba0 (scratch header copy). Guarded until
		// Network/Replicator2008.h declares `void send(RakNet::BitStream&, const Descriptor* descriptor);` (proposal).
#ifdef REPLICATOR_HEADER_DECLARES_SEND_BY_POINTER
		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& bitStream, const Descriptor* descriptor)
		{
			int index = dictionary.find(descriptor)->second;
			bitStream.WriteBits((const unsigned char*)&index, bits, true);
		}
#else
		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& bitStream, const Descriptor& descriptor)
		{
			int index = dictionary.find(&descriptor)->second;
			bitStream.WriteBits((const unsigned char*)&index, bits, true);
		}
#endif

		// 004ab850 (static; template-instance caller: for_each over containerConnections +0x2c38)
		void Replicator::closeReplicationItem(const std::pair<const Instance* const, ReplicationData>& item)
		{
			item.second.connection0.disconnect();
			item.second.connection1.disconnect();
			if (item.second.removeOnClose)
				item.second.instance->setParent(NULL);
		}
	}
}

// Template members emitted by this unit: the containerConnections (+0x2c38) map, whose node destruction emits the
// implicit Replicator::ReplicationData destructor 004ab8c0 (two ~connection 00595370, then the shared_ptr release).
template class std::map<const RBX::Instance*, RBX::Network::Replicator::ReplicationData>;

// 2008-06 native Creatable<Instance>::create<Replicator, SystemAddress, RakPeerInterface*> 0049f500 (inactive): malloc(0x2d68)
// + Replicator 004b9bd0 + shared_ptr with the Creatable deleter (Replicator2008.h size note). Explicit instantiation of the header template.

namespace RBX
{
	template boost::shared_ptr<Network::Replicator>
	Creatable<Instance>::create<Network::Replicator, SystemAddress, RakPeerInterface*>(SystemAddress, RakPeerInterface*); // 0049f500
}

#undef _RELEASEASSERT // 004b8490 has no RBXASSERT(marker == incomingMarkers.front()) code in the release binary
// 2008-06 native RBX::Network::Replicator::readMarker 004b8490 (inactive; unit Network/Replicator.cpp).
// INFERRED identity (registry name ?readMarker@Replicator@...AAEXAAVBitStream@RakNet@@@Z, donor
// tools/rbxgs Client/Network/Replicator.cpp readMarker). Evidence: 280 bytes, ret 4, BitStream& read of a
// 4-byte id (004a61d0), printInstances (+0x131) -> "Received marker %d from %s" (008251c8), then
// incomingMarkers (+0x2cdc) front -> Marker::event_Returned (0x971690) fire, then pop_front 004ae2f0.
#include "Network/ReplicatorMarker.h"

namespace RBX
{
	namespace Network
	{
		// INFERRED: Marker::event_Returned is a public static of Marker in the donor header; the native
		// ReplicatorMarker.h keeps it unit-local, so the signal is redeclared here (same descriptor, "Received").
		static Reflection::SignalDesc<Marker, void(void)> event_Returned("Received");

		void Replicator::readMarker(RakNet::BitStream& inBitstream)
		{
			long markerId;
			inBitstream >> markerId;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Received marker %d from %s", (int)markerId, remotePlayerId.ToString());
			}

			event_Returned.fire(incomingMarkers.front().get());
			incomingMarkers.pop();
		}
	}
}

#include "AppUnit4AC/PeerHeartbeat.h"

// 004aaf50: donor Replicator.cpp checkDisconnect (pushed by Peer::onEvent 004add50 for for_eachChild): removes
// replicators whose +0x2d4d disconnected flag is set (setParent 0055a8f0).
void checkDisconnect(RBX::Instance* instance)
{
	RBX::Network::Replicator* repl = dynamic_cast<RBX::Network::Replicator*>(instance);

	if (repl && repl->disconnected)
	{
		repl->setParent(NULL);
	}
}

namespace RBX { namespace Network {
bool Replicator::canSendItems() { return receivedGlobals; }
Player* Replicator::findTargetPlayer() { return players ? players->getLocalPlayer() : 0; }
} }

// RBX::Network::Peer::~Peer() 004ac830 (rakPeer->DetachPlugin(this); __ehhandler 007c8420) is exact in
// NetworkClientServer2008Peer.cpp. The duplicate was removed so the body is kept only once; this unit previously
// failed to compile (no flags line: ReliabilityLayer.h could not find DS_LinkedList.h).

// RBX::Network::Peer::Peer() 004b4640 (and its __ehhandler 007c888e) is exact in NetworkClientServer2008Peer.cpp,
// with the same body this unit held (profilePacketsThread(new CodeProfiler("Packets Thread")), rakPeer.reset(new
// ProfiledRakPeer(...)), rakPeer->AttachPlugin(this)). The duplicate was removed so the body is kept only once;
// this unit previously failed to compile (no flags line: ReliabilityLayer.h could not find DS_LinkedList.h).

#include "Network/Peer2008.h"
#include <G3D/System.h>

namespace RBX
{
	namespace Network
	{
		// 004add50
		void Peer::onEvent(const RunService* source, Heartbeat event)
		{
			double tick = G3D::System::getTick() + event.step / 5.0;

			do
			{
				Packet* receivedPacket = rakPeer->Receive();
				if (receivedPacket)
					rakPeer->DeallocatePacket(receivedPacket);
				else
					break;
			}
			while (G3D::System::getTick() < tick);

			for_eachChild(&checkDisconnect);
		}
	}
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
#include "RakNetStatistics.h"
#include "security/SecurityContext.h"
#include "v8datamodel/PartInstance.h"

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

// 2008-06 native RBX::Network::Replicator::readItems 004b8970 (inactive; INFERRED name). Shape from the mined analog of the
// donor Replicator receive loop: impersonate the Replicator identity (6), then read a 2-bit item type (an out-of-range value
// 0 or >3 reads a full 32-bit type), dispatch (1 readInstanceDelete, 2 readInstanceNew, 3 readChangedProperty, 4 readMarker,
// 0 ends the loop) and remember the last type in counter0 (+0x2d5c).

namespace RBX
{
	namespace Network
	{
		void Replicator::readItems(RakNet::BitStream& stream)
		{
			Security::Impersonator impersonate(Security::Replicator);

			bool done = false;
			do
			{
				int value = 0;
				stream.ReadBits((unsigned char*)&value, 2, true);
				if (value < 1 || value > 3)
					stream.ReadBits((unsigned char*)&value, 32, true);

				switch (value)
				{
				case 1: readInstanceDelete(stream); break;
				case 2: readInstanceNew(stream); break;
				case 3: readChangedProperty(stream); break;
				case 4: readMarker(stream); break;
				case 0: done = true; break;
				}
				counter0 = value;
			} while (!done);
		}
	}
}

// 2008-06 native RBX::Network::Replicator constructor 004b9bd0 and destructor 004b96b0 (inactive). Declarations and member
// layout in native-headers/Network/Replicator2008.h. Constructor statement order after the server-verified mined analog
// src/2008-06/004b9bd0.cpp. Destructor after the server-verified mined analog src/2008-06/004b96b0.cpp:
// the only user statement is peer->DetachPlugin(this) (RakPeerInterface slot 59, +0xec, PluginInterface subobject
// +0x2b74) behind a NULL test; the members are then destroyed in reverse declaration order (+0x2d48 .. +0x2b80).
#include "util/Profiling.h"
#include "Network/PhysicsSenders2008.h"
#include "reflection/signal.h"

namespace RBX
{
	namespace Network
	{
		// Dynamic initializer 007f2170 (registry placeholder func_007f2170; atexit 007fc320): SignalDesc<Replicator,
		// void(std::string, bool)> constructor 004b3e00 (vtable 00824c98, RTTI .?AV?$SignalDesc@VReplicator@...) on
		// 009717d0 with "Disconnection" 008256a8, "peer" 00823258, "lostConnection" 008256b8 (donor Replicator.h
		// event_Disconnection). INFERRED: file-local here because Network/Replicator2008.h (not this lease) does not
		// declare the static member; the descriptor object and its constructor are the same.
		Reflection::SignalDesc<Replicator, void(std::string, bool)> Replicator::event_Disconnection("Disconnection", "peer", "lostConnection");

		// 004b9bd0 (ret 0xc): DescribedNonCreatable 004b9ad0, PluginInterface 0049ed30, G3D::System::time 00508410,
		// DescriptorDictionary constructors 004b1570 / 004b1620, CodeProfiler(const char*) 005c43a0 ("Replication" ..
		// "Write"), CountProfiler(const char*) 005c43d0 ("Bits Received" .. "Split Messages Sent"), NetworkSettings
		// physicsSendMethod (+0x134: PhysicsSender 004ccb10 / RoundRobinPhysicsSender 004c99c0) and physicsReceiveMethod
		// (+0x138: inline DirectPhysicsReceiver / InterpolatingPhysicsReceiver 004b5e80), AttachPlugin (slot 58, +0xe8),
		// SystemAddress::ToString 004a98b0 on the argument, Instance::setName 0055af90, profiler parents (+0xc040).
		Replicator::Replicator(SystemAddress remotePlayerId, RakPeerInterface* peer)
			: lastSendTime(G3D::System::time()),
			  players(NULL),
			  sendPhysicsEnabled(false),
			  deserializeProperty(NULL),
			  removingInstance(NULL),
			  profileReplication(new Profiling::CodeProfiler("Replication")),
			  profileDataListening(new Profiling::CodeProfiler("Data Listening")),
			  profileDataIn(new Profiling::CodeProfiler("Data In")),
			  profileDataOut(new Profiling::CodeProfiler("Data Out")),
			  profilePhysicsIn(new Profiling::CodeProfiler("Physics In")),
			  profilePhysicsOut(new Profiling::CodeProfiler("Physics Out")),
			  profileStep(new Profiling::CodeProfiler("Step")),
			  profileWrite(new Profiling::CodeProfiler("Write")),
			  profileBitsReceived(new Profiling::CountProfiler("Bits Received")),
			  profileBitsSent(new Profiling::CountProfiler("Bits Sent")),
			  profileUnsplitMessagesSent(new Profiling::CountProfiler("Unsplit Messages Sent")),
			  profileSplitMessagesSent(new Profiling::CountProfiler("Split Messages Sent")),
			  receivedGlobals(false),
			  disconnected(false),
			  peer(peer),
			  remotePlayerId(remotePlayerId),
			  counter0(0),
			  lastReceivedName(NULL)
		{
			switch (NetworkSettings::singleton().physicsSendMethod)
			{
			case NetworkSettings::ErrorComputation:
				physicsSender.reset(new PhysicsSender(this));
				break;
			case NetworkSettings::RoundRobin:
				physicsSender.reset(new RoundRobinPhysicsSender(this));
				break;
			}

			switch (NetworkSettings::singleton().physicsReceiveMethod)
			{
			case NetworkSettings::Direct:
				physicsReceiver.reset(new DirectPhysicsReceiver(this));
				break;
			case NetworkSettings::Interpolation:
				physicsReceiver.reset(new InterpolatingPhysicsReceiver(this));
				break;
			}

			if (peer)
				peer->AttachPlugin(this);

			Instance::setName(remotePlayerId.ToString(true));

			profileDataListening->parent = profileReplication.get();
			profileDataIn->parent = profileReplication.get();
			profileDataOut->parent = profileReplication.get();
			profilePhysicsIn->parent = profileReplication.get();
			profilePhysicsOut->parent = profileReplication.get();
			profileStep->parent = profilePhysicsOut.get();
			profileWrite->parent = profilePhysicsOut.get();
		}

		// 004b96b0
		Replicator::~Replicator()
		{
			if (peer)
				peer->DetachPlugin(this);
		}
	}
}

// 004b4110 (registry placeholder func_004b4110, ret 8): dynamic_cast<Replicator&> (__RTDynamicCast with the
// DescribedBase 009291fc / Replicator 00938db4 type descriptors, std::bad_cast on failure), then the bound void()
// member through the descriptor's pointer-to-member at +0x38 / +0x3c: BoundFuncDesc<Replicator, void(void), 0>::execute.
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, void(void), 0>;

// INFERRED: RBX::GuidItem::sub_004b3dd0 (placeholder name for 004b3dd0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/GuidItem.h"

namespace RBX { class Instance; }

void RBX::GuidItem<RBX::Instance>::sub_004b3dd0(const RBX::Guid::Data& data)
{
    this->~GuidItem();
    guid.assign(data);
    registerGuid();
    onGuidChanged();
}

// 2008-06 native RBX::Network::Peer (inactive); evidence in native-headers/Network/Peer2008.h.
// Verified by tests/record_native_network_client_server2008.py. Original bodies: constructor 004b4640, destructor
// 004ac830, deleting destructor 004ad7a0, classDescriptor 0049ea10 (atexit 007fba70).
#include "util/Log.h"
#include "GetTime.h"
#include <stdio.h>

namespace RBX
{
	namespace Network
	{
		const char sPeer[] = "NetworkPeer"; // 008244d8 (classDescriptor 0049ea10)

		Peer::Peer()
			: profilePacketsThread(new Profiling::CodeProfiler("Packets Thread"))
		{
			rakPeer.reset(new ProfiledRakPeer(profilePacketsThread.get()));
			rakPeer->AttachPlugin(this);
		}

		Peer::~Peer()
		{
			rakPeer->DetachPlugin(this);
		}

		// 00609a30 (identical-code folded; donor Replicator.cpp Peer::peerInterface)
		RakPeerInterface* Peer::peerInterface()
		{
			return rakPeer.get();
		}
	}
}

// 004ac9e0 Peer::logPackets (INFERRED name; registry placeholder func_004ac9e0): the setter of the reflected function
// BoundFuncDesc<Peer, void(bool), 1> "LogPackets" ("value" 00822468; static init 007f2260 -> 004b4240, descriptor
// 009716c8). The 2007 OpenRBX analog is Peer::updateLogger (NetworkSettings::logPackets); the 2008 body takes the flag
// and replaces the logger unconditionally when enabling: new(0x210) FilePacketLogger(this) 004ab630, rakPeer slot 58
// AttachPlugin (+0xe8); disabling calls slot 59 DetachPlugin (+0xec) before the scoped_ptr reset.
// Declared in Network/Peer2008.h (b46 hn03); the former PEER_HEADER_DECLARES_LOGPACKETS guard is gone.
// Unit-local redeclaration of native-headers/Replicator.h FilePacketLogger (that header redefines Peer, so it cannot be
// included next to Network/Peer2008.h); identical to the Replicator.h declaration.
class FilePacketLogger : public PacketLogger
{
private:
	FILE* packetLogFile;
	
public:
	FilePacketLogger(RBX::Network::Peer*);
	virtual ~FilePacketLogger();
	virtual void OnAttach(RakPeerInterface* peer);
	virtual void WriteLog(const char*);
	// INFERRED: 004aae00 is the UserIDTOString vftable override identified by class RTTI and link order.
	virtual char* UserIDTOString(unsigned char id);
};

// 004ab630 (donor Replicator.cpp FilePacketLogger constructor): PacketLogger() 004baa10, vtable 0082450c, packetLogFile
// +0x20c = NULL, Log::current() (provider 00976b4c) logFile +0x24 copied, rfind('\\') / erase, RakNet::GetTime
// 004c9910 with "PacketLog%i.csv" 00824814, fopen(.., "wt" 00818784), StandardOut::print 005693a0 with
// "Logging packets to %s" 008247fc (MESSAGE_INFO) or "Failed to create log file %s" 008247dc (MESSAGE_WARNING).
FilePacketLogger::FilePacketLogger(RBX::Network::Peer* peer)
	: packetLogFile(NULL)
{
	char filename[256];

	std::string pathName = RBX::Log::current()->logFile;
	pathName.erase(pathName.rfind('\\') + 1);

	sprintf(filename, "PacketLog%i.csv", RakNet::GetTime());
	pathName += filename;

	packetLogFile = fopen(pathName.c_str(), "wt");

	if (packetLogFile)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "Logging packets to %s", pathName.c_str());
	}
	else
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "Failed to create log file %s", pathName.c_str());
	}
}

namespace RBX
{
	namespace Network
	{
		void Peer::logPackets(bool value)
		{
			if (!value)
			{
				if (logger)
				{
					rakPeer->DetachPlugin(logger.get());
					logger.reset();
				}
			}
			else
			{
				logger.reset(new FilePacketLogger(this));
				rakPeer->AttachPlugin(logger.get());
			}
		}
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::scoped_ptr<PacketLogger>;
template class boost::scoped_ptr<RBX::Profiling::CodeProfiler>;

// 2008-06 native RBX::Network::Replicator::isSerializePending (inactive), declared in Network/Replicator2008.h.
//
// 004aeac0  RBX::Network::Replicator::isSerializePending(const Instance*) const - INFERRED identity (registry
//   placeholder func_004aeac0): donor tools/rbxgs/Client/Network/Replicator.cpp (verbatim body below) and the donor
//   Replicator.h public declaration `bool isSerializePending(const Instance* instance) const;`.
// Evidence (2008-06 binary):
//   * 74 bytes, ret 4, one stack parameter, this in ecx, no writes - a const member taking a 4-byte pointer.
//   * reads [ecx+0x2c90] / [ecx+0x2ca8]: Replicator::pendingNewInstances (+0x2c90, its head node +0x18) as declared
//     in Network/Replicator2008.h; 004ae060 is that set's out-of-line find (_SECURE_SCL checked iterator compare).
//   * callers: RoundRobinPhysicsSender::sendPhysicsData 004caaf0 (this = [sender+0x4] = Replicator*) and the
//     PhysicsSender row 004ca980 (this = [sender+0x3c]); both pass one PartInstance* on the stack.

namespace RBX
{
	namespace Network
	{
		// 004aeac0
		bool Replicator::isSerializePending(const Instance* instance) const
		{
			return pendingNewInstances.find(instance) != pendingNewInstances.end();
		}
	}
}

#include "v8datamodel/Selection.h"
#include "util/Debug.h"

namespace RBX {
// 00568180
Selection::Selection() : selection(std::vector<boost::shared_ptr<Instance> >()) { setName("Selection"); }
// 00566f00
Selection::~Selection() { RBXASSERT(size() == 0); }
// create<Selection> 00409620 is instantiated by its owner unit, AppUnit400_2008Creators.cpp.
}

// 004ac330: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "v8datamodel/JointInstance.h"

// INFERRED: sWeld is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX { const char sWeld[] = "Weld"; }
template void RBX::Name::callDoDeclare<RBX::sWeld>();

// 2008-06 native RBX::Network::Peer::onServiceProvider 004b5700 and Peer::updateNetworkSimulator 004ae950 (inactive). The Peer unit (NetworkClientServer2008Peer.cpp)
// holds the constructor/destructor; this body is kept in its own unit. Declaration in native-headers/Network/Peer2008.h.
// Statement order follows the server-verified mined analog src/2008-06/004b5700.cpp; callees read from the target:
// ServiceProvider::find<StatsService>() 00457b60, Instance::findFirstChildByName 00557950, shared_from_polymorphic_downcast
// 004c7530 (the caller converts to enable_shared_from_this<Instance> +0xe4 with a NULL test), Instance::setParent 0055a8f0,
// ServiceProvider::find<RunService>() 00452c80, Notifier<RunService, Heartbeat>::removeListener 005e5a80 / addListener
// 004218a0 (identical-code folded), Creatable<Instance>::create<Stats::Item> 004b4e50, "Network" 00824384,
// Stats::Item::createBoundChildItem(const Profiler&) 005ca240 with profilePacketsThread (+0x13c).
#include "stats/Stats.h"
#include "v8tree/Service.h"

namespace RBX
{
	namespace Network
	{
		// 004b5700
		void Peer::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider)
			{
				if (Stats::StatsService* stats = oldProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Instance> network = shared_from_polymorphic_downcast<Instance>(stats->findFirstChildByName("Network"));
					if (network)
						network->setParent(NULL);
				}
			}

			Listener<RunService, Heartbeat>* listener = this;
			if (oldProvider)
			{
				if (RunService* runService = oldProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::removeListener(listener);
			}

			Listener<RunService, Heartbeat>* newListener = this;
			if (newProvider)
			{
				if (RunService* runService = newProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::addListener(newListener);

				if (Stats::StatsService* stats = newProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Stats::Item> item = Creatable<Instance>::create<Stats::Item>();
					item->setName("Network");
					item->setParent(stats);
					item->createBoundChildItem(*profilePacketsThread);
				}
			}
		}
	}
}

namespace RBX
{
	namespace Network
	{
		// 004ae950 (donor Replicator.cpp Peer::updateNetworkSimulator; NetworkSettings::singleton 0049e890, rakPeer
		// slot 0x100 ApplyNetworkSimulator(double, unsigned short, unsigned short))
		void Peer::updateNetworkSimulator()
		{
			rakPeer->ApplyNetworkSimulator(
				NetworkSettings::singleton().maxSendBPS,
				NetworkSettings::singleton().minExtraPing,
				NetworkSettings::singleton().extraPingVariance
			);
		}
	}
}

namespace RBX
{
	template const Name& Name::declare<sSnap>();
	template const Name& Name::declare<sWeld>();
	template const Name& Name::declare<sGlue>();
	template const Name& Name::declare<sRotate>();
	template const Name& Name::declare<sRotateP>();
	template const Name& Name::declare<sRotateV>();
	template const Name& Name::declare<sMotor>();
}

#include <stdlib.h>

// INFERRED: no native headers were provided, so the types below are minimal local stand-ins.
// The shared_ptr is modelled as a plain {px, pn} pair.
struct SharedPtrStats {
    void* px;
    void* pn;
};

// INFERRED: Creatable<Instance>::Deleter is passed by value as one 4-byte stack argument, initialised to 0.
struct CreatableDeleter {
    int flag;
};

// RBX::Stats::StatsService::StatsService() at 0x00458520 (thiscall)
extern "C" void __fastcall fn_00458520(void* self, int unusedEdx);

// boost::shared_ptr<...>::shared_ptr<..., Creatable<Instance>::Deleter>(T*, Deleter) at 0x00456f10
// (thiscall, callee pops the 8 bytes of stack args)
extern "C" void __fastcall fn_00456f10(SharedPtrStats* self, int unusedEdx, void* p, CreatableDeleter d);

// INFERRED: the target is unnamed, so it uses the fn_ convention. It returns the shared_ptr
// through a hidden return pointer, which matches the disassembly (esi = arg, eax = esi).
extern "C" SharedPtrStats fn_00458590()
{
    SharedPtrStats result;
    CreatableDeleter deleter;
    deleter.flag = 0;

    void* mem = malloc(0x130);
    void* obj = 0;
    if (mem) {
        fn_00458520(mem, 0);
        obj = mem;
    }
    fn_00456f10(&result, 0, obj, deleter);
    return result;
}
