// 2008-06 native STL instances of the Network/Streaming.cpp unit on the element types of RBX::Network::IdSerializer
// and StringSender (read-only native-headers/Network/IdSerializer.h), inside the application range 0049c000..004a8000
// (inactive). The original emits them for IdSerializer::resolvePendingBindings / deserializeInstanceRef and
// StringSender::send (callers 004a8110..004a9440, past this range): std::vector<IdSerializer::WaitItem> (0xc bytes:
// desc +0, shared_ptr<Instance> +4), std::map<Guid::Data, std::vector<WaitItem> > (IdSerializer +0x2b54) and the
// StringSender dictionary std::map<std::string, unsigned char> (+0x00). Explicit instantiations only (the usual access
// checks do not apply to names in an explicit instantiation, so the protected WaitItem can be named).
// Verified by tests/record_native_app_unit49c_2008.py.
#include "Network/IdSerializer.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "reflection/property.h"
#include <BitStream.h>
#include <boost/bind.hpp>
#include <algorithm>
#include <stdexcept>

// StringReceiver / StringSender members of the same Network/Streaming.cpp unit, in the original's address order.
// Shape after the donor tools/rbxgs/Client/Network/Streaming.cpp; 2008 keeps std::string strings[] arrays (see
// IdSerializer.h). The original's `stream << (unsigned char)x` is the same unit's operator<< 004a6350
// (AppUnit49C_2008Streaming.cpp), which it inlines to BitStream::Write<unsigned char> (WriteBits(&x, 8, true)); this
// unit does not define that operator, so the bodies call Write directly (a codegen analog of the inlined operator).
namespace RBX
{
	namespace Network
	{
		// Donor Streaming.cpp static IdSerializer::setRefValue (cdecl, 004a6de0): RefPropertyDescriptor slot 0x34 with
		// both Instance pointers converted to DescribedBase (NULL-checked +0x14). Bound by resolvePendingBindings 004a9250.
		void IdSerializer::setRefValue(WaitItem& wi, Instance* instance)                      // 004a6de0
		{
			wi.desc->setRefValue(wi.instance.get(), instance);
		}

		void StringReceiver::receive(RakNet::BitStream& stream, std::string& value)          // 004a6e20
		{
			unsigned char id;
			stream >> id;                                                                     // 004a6380

			if (id == 0)
			{
				value.clear();
			}
			else if (id >> 7)
			{
				stream >> value;                                                              // 004a6610
				strings[id & 127] = value;
			}
			else
			{
				value = strings[id];
			}
		}

		void StringReceiver::receive(RakNet::BitStream& stream, const Name*& value)          // 004a6f70
		{
			std::string s;
			receive(stream, s);

			value = &Name::declare(s.c_str(), -1);                                            // 00553f90
		}

		// 004a70b0 (donor Streaming.cpp IdSerializer::deserializeId; identity: thiscall ret 8, receive(const Name*&)
		// 004a6f70 on scopeNames' StringReceiver (+0x130 + 0xe24 = +0xf54), Name::getNullName 00554270, then
		// BitStream::ReadBits 004a5210 (24 bits, right-aligned). 2008 throws on a short read: string 00823e90
		// "BitStream >> RBX::Guid::Data failed" (std::runtime_error, throw info 008d1bc8).
		void IdSerializer::deserializeId(RakNet::BitStream& stream, Guid::Data& id)
		{
			scopeNames.receive(stream, id.scope);
			if (id.scope != &Name::getNullName())
			{
				id.index = 0;
				if (!stream.ReadBits((unsigned char*)&id.index, 24))
					throw std::runtime_error("BitStream >> RBX::Guid::Data failed");
			}
			else
			{
				id.index = 0;
			}
		}

		bool StringSender::trySend(RakNet::BitStream& stream, const std::string& value)      // 004a7ba0
		{
			if (value == "")
			{
				stream.Write((unsigned char)0);
				return true;
			}

			std::map<std::string, unsigned char>::const_iterator iter = dictionary.find(value);

			if (iter == dictionary.end())
			{
				return false;
			}
			else
			{
				stream.Write(iter->second);
				return true;
			}
		}

		// 2008 differs from the donor: the new entry is inserted with the current lastIndex, the evicted string is
		// erased afterwards (map erase(key) 004a7d30) and lastIndex advances last.
		void StringSender::send(RakNet::BitStream& stream, const std::string& value)         // 004a7e20
		{
			if (value == "")
			{
				stream.Write((unsigned char)0);
				return;
			}

			std::pair<std::map<std::string, unsigned char>::iterator, bool> pair =
				dictionary.insert(std::pair<const std::string, unsigned char>(value, (unsigned char)lastIndex)); // 004a7a30

			if (!pair.second)
			{
				stream.Write(pair.first->second);
			}
			else
			{
				dictionary.erase(strings[lastIndex]);
				strings[lastIndex] = value;

				stream.Write((unsigned char)(lastIndex | 0x80));
				stream << value;                                                              // 004a6560
				lastIndex = lastIndex % 127 + 1;
			}
		}

		// Donor Streaming.cpp StringSender::serializeString: the instance goes DescribedBase -> Instance -> DescribedBase
		// (two NULL-checked +-0x14 adjustments before descriptor slot 0x1c getStringValue), then send 004a7e20.
		void StringSender::serializeString(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a83e0
		{
			const Instance* instance = static_cast<const Instance*>(property.getInstance());
			const Reflection::PropertyDescriptor& desc = property.getDescriptor();

			std::string value = desc.getStringValue(instance);
			send(bitStream, value);
		}

		// 004a8ae0 (registry placeholder func_004a8ae0; donor Streaming.cpp IdSerializer::serializeId, declared in
		// Network/IdSerializer.h). Evidence: thiscall, ret 8; a NULL instance sends Name::getNullName() 00554270 (+4 name
		// string) through scopeNames (+0x130) StringSender::send 004a7e20; otherwise GuidItem<Instance>::registerGuid
		// 0049bba0, the Guid::Data copied inline from +8 / +0xc, StringSender::send 004a7e20 with scope->name (+4) and
		// WriteBits 004a5600 (&id.index, 24, true). Same shape as trySerializeId 004a8cc0 (IdSerializerTrySerializeId.cpp).
		void IdSerializer::serializeId(RakNet::BitStream& stream, const Instance* instance)
		{
			if (instance)
			{
				// INFERRED: the 2008 getGuid() registers first (util/GuidItem.h proposal); registerGuid is non-const.
				const_cast<Instance*>(instance)->registerGuid();
				Guid::Data id;
				instance->getGuid().extract(id);
				scopeNames.send(stream, id.scope->name);
				stream.WriteBits((unsigned char*)&id.index, 24);
			}
			else
			{
				scopeNames.send(stream, Name::getNullName().name);
			}
		}

		// Donor Streaming.cpp IdSerializer::serializeRef: RefPropertyDescriptor slot 0x30 getRefValue, NULL-checked -0x14
		// to Instance, then serializeId 004a8ae0.
		void IdSerializer::serializeRef(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a8b90
		{
			const Reflection::RefPropertyDescriptor& prop = static_cast<const Reflection::RefPropertyDescriptor&>(property.getDescriptor());
			serializeId(bitStream, (Instance*)prop.getRefValue(property.getInstance()));
		}

#ifdef NATIVE_GUID_REGISTRY_LOOKUP
		// BLOCKED: both bodies call the static GuidItem<Instance> registry lookup 0049ba80 (cdecl, ret 0: returns true
		// with NULL for the null scope Name 00554270, else locks the registry mutex at singleton 009705e8 +0x20 and finds
		// the Guid::Data), which core util/GuidItem.h does not declare. Proposal: declare it there as
		// `static bool sub_0049ba80(const Guid::Data& id, T*& item); // INFERRED: 0049ba80` (placeholder name, the
		// sub_004b3dd0 pattern); this guard's spelling of the call follows that proposal.

		// 004a8b60 (donor Streaming.h IdSerializer::deserializeInstanceRef(stream, Instance*&, Guid::Data&); identity:
		// ret 0xc, `this` passed through unchanged to deserializeId 004a70b0, then the registry lookup 0049ba80(id,
		// instance) whose bool is returned; callers Replicator::readChangedProperty 004b7a30 / readInstanceDelete 004b0800).
		bool IdSerializer::deserializeInstanceRef(RakNet::BitStream& stream, Instance*& instance, Guid::Data& id)
		{
			deserializeId(stream, id);
			return GuidItem<Instance>::sub_0049ba80(id, instance);
		}
#endif

		// 004a9250 (donor Streaming.cpp IdSerializer::resolvePendingBindings; identity: waitItems +0x2b54 find 004a7b20,
		// std::for_each 004a7920 over the WaitItem vector with boost::bind(&setRefValue 004a6de0, _1, instance), then
		// erase(iterator) 004a8d50; ret 0xc for the by-value Guid::Data).
		void IdSerializer::resolvePendingBindings(Instance* instance, Guid::Data id)
		{
			std::map<Guid::Data, std::vector<WaitItem> >::iterator iter = waitItems.find(id);
			if (iter != waitItems.end())
			{
				std::for_each(iter->second.begin(), iter->second.end(), boost::bind(&IdSerializer::setRefValue, _1, instance));
				waitItems.erase(iter);
			}
		}

#ifdef NATIVE_GUID_REGISTRY_LOOKUP
		// 004a9440 (donor Streaming.h IdSerializer::deserializeRef; identity: caller Replicator::deserializeValue 004b6ab0
		// (Ref branch), deserializeId 004a70b0, registry lookup 0049ba80, RefPropertyDescriptor slot 0x34 setRefValue,
		// else a WaitItem {desc, shared_from<Instance> 00618a40} appended to waitItems[id] (operator[] 004a9320,
		// push_back 004a8790)). BLOCKED on the 0049ba80 declaration (see deserializeInstanceRef above).
		void IdSerializer::deserializeRef(Reflection::Property& property, RakNet::BitStream& stream)
		{
			Guid::Data id;
			deserializeId(stream, id);

			if (Instance* instance = static_cast<Instance*>(property.getInstance()))
			{
				const Reflection::RefPropertyDescriptor& desc = static_cast<const Reflection::RefPropertyDescriptor&>(property.getDescriptor());
				Instance* target;
				if (GuidItem<Instance>::sub_0049ba80(id, target))
				{
					desc.setRefValue(instance, target);
				}
				else
				{
					WaitItem item = { &desc, shared_from(instance) };
					waitItems[id].push_back(item);
				}
			}
		}
#endif
	}
}


template class std::vector<RBX::Network::IdSerializer::WaitItem>;
template class std::map<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> >;
template class std::map<std::string, unsigned char>;
// std::map derives from std::_Tree (VS2008 <xtree>); an explicit instantiation of the map does not instantiate the
// members of its base, so the trees are instantiated as well.
template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>,
	std::less<RBX::Guid::Data>, std::allocator<std::pair<const RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;
template class std::_Tree<std::_Tmap_traits<std::string, unsigned char, std::less<std::string>,
	std::allocator<std::pair<const std::string, unsigned char> >, false> >;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Network::IdSerializer::WaitItem> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,unsigned char> > >;
template class std::_Revranit<std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::iterator<std::random_access_iterator_tag,RBX::Network::IdSerializer::WaitItem,int,RBX::Network::IdSerializer::WaitItem const *,RBX::Network::IdSerializer::WaitItem const &> >;
template class std::_Revranit<std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::iterator<std::random_access_iterator_tag,RBX::Network::IdSerializer::WaitItem,int,RBX::Network::IdSerializer::WaitItem *,RBX::Network::IdSerializer::WaitItem &> >;
template class std::_Tmap_traits<RBX::Guid::Data,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,0>;
template class std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >;
template class std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Guid::Data,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,unsigned char,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,unsigned char> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > >;
template class std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,unsigned char> >;
template class std::pair<std::_Tree<std::_Tmap_traits<RBX::Guid::Data,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,0> >::const_iterator,std::_Tree<std::_Tmap_traits<RBX::Guid::Data,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,0> >::const_iterator>;
template class std::pair<std::_Tree<std::_Tmap_traits<RBX::Guid::Data,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,0> >::iterator,std::_Tree<std::_Tmap_traits<RBX::Guid::Data,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> >,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,std::vector<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,0> >::iterator>;
template class std::pair<std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,unsigned char,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,unsigned char> >,0> >::const_iterator,std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,unsigned char,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,unsigned char> >,0> >::const_iterator>;
template class std::pair<std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,unsigned char,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,unsigned char> >,0> >::iterator,std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,unsigned char,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,unsigned char> >,0> >::iterator>;
template class std::reverse_iterator<std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > >;
template class std::reverse_iterator<std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem,std::allocator<RBX::Network::IdSerializer::WaitItem> > >;

// 2008-06 native RBX::Network streaming rows of the Network/Streaming.cpp unit inside the application range
// 0049c000..004a8000 (inactive). Declarations: native-headers/AppUnit49C_2008/Streaming2008.h. RakNet::BitStream and
// StringCompressor are the RakNet 3.x library headers (tools/rbxgs/Client/Network/raknet30/Source, read-only).
// Bodies are in address order of the original. Verified by tests/record_native_app_unit49c_2008.py.
#include <StringCompressor.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/vectorMath.h>
#include "util/Math.h"
#include "util/Quaternion.h"
#include "v8datamodel/BrickColor.h"
#include <typeinfo>

namespace RBX
{
	namespace Network
	{
		void serializeEnum(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a5a30
		{
			const Reflection::EnumPropertyDescriptor& prop = static_cast<const Reflection::EnumPropertyDescriptor&>(property.getDescriptor());
			int value = prop.getIndexValue(property.getInstance());
			bitStream.WriteBits((unsigned char*)&value, (int)prop.enumDescriptor.getEnumCountMSB() + 1);
		}

		void deserializeEnum(Reflection::Property& property, RakNet::BitStream& bitStream)       // 004a5a70
		{
			const Reflection::EnumPropertyDescriptor& prop = static_cast<const Reflection::EnumPropertyDescriptor&>(property.getDescriptor());
			int value = 0;
			if (!bitStream.ReadBits((unsigned char*)&value, (int)prop.enumDescriptor.getEnumCountMSB() + 1))
				throw std::runtime_error("deserializeEnum failed");
			// 004a5ae8: the setter is skipped for a null instance
			if (property.getInstance())
				prop.setIndexValue(property.getInstance(), value);
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, bool value)                    // 004a5b10
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, bool& value)                   // 004a5b30
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> bool failed");
			return stream;
		}

		bool brickEq(float a, float b)                                                          // 004a5bc0
		{
			return a == b || fabs(a - b) <= 0.0005f;
		}

		// Internal linkage: the original passes v in esi (writeBrickVector 004a6700 pushes only x, y, z), the custom
		// convention MSVC gives a static function of the unit.
		static bool isBrickLocation(const G3D::Vector3& v, short& x, unsigned short& y, short& z) // 004a5c00
		{
			if (v.x >= 512.0f)
				return false;

			if (v.x <= -512.0f)
				return false;

			if (v.z >= 512.0f)
				return false;

			if (v.z <= -512.0f)
				return false;

			if (v.y >= 204.8f)
				return false;

			if (v.y < 0.0f)
				return false;

			float dx = v.x * 2.0f;
			x = (short)dx;

			if ((float)x != dx)
				return false;

			float dz = v.z * 2.0f;
			z = (short)dz;

			if ((float)z != dz)
				return false;

			float dy = v.y * 10.0f;
			y = (unsigned short)dy;

			if (!brickEq((float)y, dy))
				return false;

			return true;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, int value)                     // 004a61a0
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, long& value)                   // 004a61d0
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> long failed");
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value)                    // 004a6250
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> int failed");
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned int& value)           // 004a62d0
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> size_t failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned char value)           // 004a6350
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value)          // 004a6380
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> unsigned char failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, float value)                   // 004a6400
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, float& value)                  // 004a6430
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> float failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, double value)                  // 004a64b0
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, double& value)                 // 004a64e0
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> double failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value)      // 004a6560
		{
			if (value.size() > 200000)
				throw std::runtime_error("BitStream string write: String too long");
			stream.Write((unsigned)value.size());
			stringCompressor->EncodeString(value.c_str(), (int)value.size() + 1, &stream);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value)            // 004a6610
		{
			unsigned int strSize;
			if (!stream.Read(strSize))
				throw std::runtime_error("BitStream >> std::string: failed to read length");
			if (strSize > 200000)
				throw std::runtime_error("BitStream >> std::string: Bad string length");

			char* strBuf = (char*)_alloca(strSize + 1);
			stringCompressor->DecodeString(strBuf, strSize + 1, &stream);
			value = strBuf;
			return stream;
		}

		void writeBrickVector(RakNet::BitStream& stream, const G3D::Vector3& value)             // 004a6700
		{
			short x;
			unsigned short y;
			short z;

			if (isBrickLocation(value, x, y, z))
			{
				stream.Write(true);
				stream.WriteBits((unsigned char*)&x, 11);
				stream.WriteBits((unsigned char*)&y, 11);
				stream.WriteBits((unsigned char*)&z, 11);
			}
			else
			{
				stream.Write(false);
				stream.Write(value.x);
				stream.Write(value.y);
				stream.Write(value.z);
			}
		}

		void readBrickVector(RakNet::BitStream& stream, G3D::Vector3& value)                    // 004a67c0
		{
			bool compressed;
			stream >> compressed;
			if (compressed)
			{
				unsigned int x = 0, y = 0, z = 0;
				if (!stream.ReadBits((unsigned char*)&x, 11))
					throw std::runtime_error("readBrickVector x failed");
				if (!stream.ReadBits((unsigned char*)&y, 11))
					throw std::runtime_error("readBrickVector y failed");
				if (!stream.ReadBits((unsigned char*)&z, 11))
					throw std::runtime_error("readBrickVector z failed");
				if (x & 0x400)
					x |= 0xfffffc00;
				if (z & 0x400)
					z |= 0xfffffc00;
				value.x = (short)x * 0.5f;
				value.y = (unsigned short)y * 0.1f;
				value.z = (short)z * 0.5f;
			}
			else
			{
				stream >> value.x;
				stream >> value.y;
				stream >> value.z;
			}
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value)     // 004a69a0
		{
			stream.Write(value.x);
			stream.Write(value.y);
			stream.Write(value.z);
			return stream;
		}

		void rationalize(G3D::CoordinateFrame& value)                                           // 004a6a00
		{
			if (!value.translation.isFinite())
			{
				value.translation = G3D::Vector3(0.0f, -1e+6f, 0.0f);
			}
			else
			{
				// G3D::clamp(v, low, high) is v.clamp(low, high): the first argument is the vector clamped (004a6a92 calls
				// Vector3::clamp 004a6100 on the (-1e6) temporary).
				value.translation = G3D::clamp(G3D::Vector3(-1e+6f, -1e+6f, -1e+6f), value.translation, G3D::Vector3(1e+6f, 1e+6f, 1e+6f));
			}
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::CoordinateFrame& value) // 004a6ab0
		{
			G3D::CoordinateFrame cf = value;
			rationalize(cf);
			writeBrickVector(stream, cf.translation);
			if (Math::isAxisAligned(cf.rotation))
			{
				stream.Write(true);
				int orientId = Math::getOrientId(cf.rotation);
				stream.WriteBits((unsigned char*)&orientId, 6);
			}
			else
			{
				stream.Write(false);
				Quaternion q(cf.rotation);
				stream.WriteNormQuat(q.w, q.x, q.y, q.z);
			}
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::CoordinateFrame& value)   // 004a6b80
		{
			readBrickVector(stream, value.translation);
			bool axisAligned;
			stream >> axisAligned;
			if (axisAligned)
			{
				int orientId = 0;
				if (!stream.ReadBits((unsigned char*)&orientId, 6))
					throw std::runtime_error("BitStream >> CoordinateFrame orientId failed");
				Math::idToMatrix3(orientId, value.rotation);
			}
			else
			{
				Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
				if (!stream.ReadNormQuat(q.w, q.x, q.y, q.z))
					throw std::runtime_error("BitStream >> CoordinateFrame ReadNormQuat failed");
				q.toRotationMatrix(value.rotation);
				Math::orthonormalizeIfNecessary(value.rotation);
			}
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector3& value)           // 004a6cd0
		{
			stream >> value.x;
			stream >> value.y;
			stream >> value.z;
			return stream;
		}

		template<>
		void serialize<std::string>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a6d00
		{
			bitStream << property.getStringValue();
		}

		template<>
		void deserialize<std::string>(Reflection::Property& property, RakNet::BitStream& bitStream) // 004a6d60
		{
			std::string value;
			bitStream >> value;
			if (property.getInstance())
				property.getDescriptor().setStringValue(property.getInstance(), value);
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, BrickColor& value)             // 004a7000
		{
			int index = 0;
			if (!stream.ReadBits((unsigned char*)&index, 5))
				throw std::runtime_error("BitStream >> BrickColor failed");
			value = BrickColor::colorPalette()[index];
			return stream;
		}
	}

	namespace Reflection
	{
		// Declared in the read-only native reflection/property.h and defined in no native header (same definition as
		// native-classes/LuaBridge2008Instance.cpp): checked dynamic_cast of the descriptor to TypedPropertyDescriptor<T>
		// (type descriptor 0092ff20 in both bodies), std::bad_cast on failure, then the getset slot.
		template<typename T>
		T ConstProperty::getValue() const                                                       // 004a7460
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		template<typename T>
		void Property::setValue(const T& value)                                                 // 004a74c0
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			typed->setValue(getInstance(), value);
		}
	}

	namespace Network
	{
		// INFERRED: an inline by-value BrickColor writer. 004a7570 copies the getValue<BrickColor> 004a7460 result into a
		// second local before getClosestPaletteIndex 005b5c90 and loads the stream after it, the shape of a by-value
		// parameter of an inlined helper (the out-of-line reader is operator>> 004a7000).
		inline RakNet::BitStream& operator<<(RakNet::BitStream& stream, BrickColor value)
		{
			int index = value.getClosestPaletteIndex();
			stream.WriteBits((unsigned char*)&index, 5);
			return stream;
		}

		template<>
		void serialize<BrickColor>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a7570
		{
			bitStream << property.getValue<BrickColor>();
		}

		template<>
		void deserialize<BrickColor>(Reflection::Property& property, RakNet::BitStream& bitStream) // 004a75b0
		{
			BrickColor value;
			bitStream >> value;
			if (property.getInstance())
				property.setValue(value);
		}
	}
}

// 004a7150: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8tree/Instance.h"
#include "util/Name.h"

namespace RBX {
namespace Network {

void StringReceiver::deserializeString(Reflection::Property& property, RakNet::BitStream& bitStream)
{
	std::string value;
	receive(bitStream, value);

	if (property.getInstance())
	{
		Instance* instance = static_cast<Instance*>(property.getInstance());
		const Reflection::PropertyDescriptor& desc = property.getDescriptor();
		desc.setStringValue(instance, value);
	}
}

}
}

// Inactive registry interfaces: names provisional; offsets and calls from 004b3760.
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>

namespace RBX {
extern GuidRegistry* guidRegistry;
extern boost::once_flag guidRegistryInitialized;
extern void initializeGuidRegistry();
struct GuidRegistryLock {
    GuidRegistryMutex* mutex; bool locked;
    GuidRegistryLock(GuidRegistryMutex& value) : mutex(&value), locked(false) { mutex->lock(); locked = true; }
    ~GuidRegistryLock() { if (locked) mutex->unlock(); }
};
template<class T> GuidItem<T>::~GuidItem()
{
    if (registeredGuid) {
        Guid::Data key;
        guid.extract(key);
        boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
        GuidRegistry* value = guidRegistry;
        GuidRegistryLock lock(value->mutex);
        value->tree.erase(key);
    }
    registeredGuid = false;
}
template GuidItem<Instance>::~GuidItem();
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >;
template class std::pair<std::_Tree<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >::iterator,std::_Tree<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >::iterator>;

RBX::GuidRegistry::GuidRegistry() : tree(), mutex() {}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> > >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >;
template class std::map<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> > >;

// INFERRED: sub_00449440 (placeholder name for 00449440 from the identity tier; body byte-proved against the native headers by the placeholder lane)

extern int nativeStartupMode; // defined in NativeAppStartupState.cpp (odrdiff: duplicate definition)

int __fastcall sub_00449440(const char* source)
{
    if (!nativeStartupMode)
        nativeStartupMode = *reinterpret_cast<const int*>(source + 0x130);
    return nativeStartupMode;
}

// INFERRED: sub_004a5d40 (placeholder name for 004a5d40 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "reflection/object.h"
#include "reflection/member.h"
#include "reflection/descriptor.h"

namespace RBX {

std::string __stdcall sub_004a5d40(const Reflection::MemberDescriptor* desc)
{
	return desc->owner.name.toString() + ":" + desc->name.toString();
}

}
