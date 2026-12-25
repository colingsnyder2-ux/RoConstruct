// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/BrickColor.h"
#include "reflection/property.h"
#include <BitStream.h>
#include <StringCompressor.h>
#include <G3D/vectorMath.h>
#include "util/Math.h"
#include "util/Quaternion.h"
#include "Network/IdSerializer.h"
#include "util/GuidRegistry.h"

namespace RBX
{
	namespace Network
	{
		void serializeEnum(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a5a30
		{
			const Reflection::EnumPropertyDescriptor& prop =
			    static_cast<const Reflection::EnumPropertyDescriptor&>(property.getDescriptor());
			int value = prop.getIndexValue(property.getInstance());
			bitStream.WriteBits((unsigned char*)&value, (int)prop.enumDescriptor.getEnumCountMSB() + 1);
		}

		void deserializeEnum(Reflection::Property& property, RakNet::BitStream& bitStream) // 004a5a70
		{
			const Reflection::EnumPropertyDescriptor& prop =
			    static_cast<const Reflection::EnumPropertyDescriptor&>(property.getDescriptor());
			int value = 0;
			if (!bitStream.ReadBits((unsigned char*)&value, (int)prop.enumDescriptor.getEnumCountMSB() + 1))
				throw std::runtime_error("deserializeEnum failed");
			if (property.getInstance())
				prop.setIndexValue(property.getInstance(), value);
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, bool value) // 004a5b10
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, bool& value) // 004a5b30
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> bool failed");
			return stream;
		}

		bool brickEq(float a, float b) // 004a5bc0
		{
			return a == b || fabs(a - b) <= 0.0005f;
		}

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

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, int value) // 004a61a0
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, long& value) // 004a61d0
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> long failed");
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value) // 004a6250
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> int failed");
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned int& value) // 004a62d0
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> size_t failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned char value) // 004a6350
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value) // 004a6380
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> unsigned char failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, float value) // 004a6400
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, float& value) // 004a6430
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> float failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, double value) // 004a64b0
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, double& value) // 004a64e0
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> double failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value) // 004a6560
		{
			if (value.size() > 200000)
				throw std::runtime_error("BitStream string write: String too long");
			stream.Write((unsigned)value.size());
			stringCompressor->EncodeString(value.c_str(), (int)value.size() + 1, &stream);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value) // 004a6610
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

		void writeBrickVector(RakNet::BitStream& stream, const G3D::Vector3& value) // 004a6700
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

		void readBrickVector(RakNet::BitStream& stream, G3D::Vector3& value) // 004a67c0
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

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value) // 004a69a0
		{
			stream.Write(value.x);
			stream.Write(value.y);
			stream.Write(value.z);
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value) // 004a69a0, folded
		{
			stream.Write(value.r);
			stream.Write(value.g);
			stream.Write(value.b);
			return stream;
		}

		void rationalize(G3D::CoordinateFrame& value) // 004a6a00
		{
			if (!value.translation.isFinite())
			{
				value.translation = G3D::Vector3(0.0f, -1e+6f, 0.0f);
			}
			else
			{
				value.translation = G3D::clamp(
				    G3D::Vector3(-1e+6f, -1e+6f, -1e+6f), value.translation, G3D::Vector3(1e+6f, 1e+6f, 1e+6f));
			}
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::CoordinateFrame& cf) // 004a6ab0
		{
			G3D::CoordinateFrame value = cf;
			rationalize(value);
			writeBrickVector(stream, value.translation);
			if (Math::isAxisAligned(value.rotation))
			{
				stream.Write(true);
				int orientId = Math::getOrientId(value.rotation);
				stream.WriteBits((unsigned char*)&orientId, 6);
			}
			else
			{
				stream.Write(false);
				Quaternion q(value.rotation);
				stream.WriteNormQuat(q.w, q.x, q.y, q.z);
			}
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::CoordinateFrame& value) // 004a6b80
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

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector3& value) // 004a6cd0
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

		void StringReceiver::receive(RakNet::BitStream& stream, std::string& value) // 004a6e20
		{
			unsigned char id;
			stream >> id; // 004a6380

			if (id == 0)
			{
				value.clear();
			}
			else if (id >> 7)
			{
				stream >> value; // 004a6610
				strings[id & 127] = value;
			}
			else
			{
				value = strings[id];
			}
		}

		void StringReceiver::receive(RakNet::BitStream& stream, const Name*& value) // 004a6f70
		{
			std::string s;
			receive(stream, s);

			value = &Name::declare(s.c_str(), -1); // 00553f90
		}
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, BrickColor& value) // 004a7000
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
		template<typename T>
		T ConstProperty::getValue() const // 004a7460
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		template<typename T>
		void Property::setValue(const T& value) // 004a74c0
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

namespace RBX
{
	namespace Network
	{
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

	extern GuidRegistry* guidRegistry;
	extern boost::once_flag guidRegistryInitialized;
	extern void initializeGuidRegistry();

	struct GuidRegistryLock
	{
		GuidRegistryMutex* mutex;
		bool locked;

		GuidRegistryLock(GuidRegistryMutex& value) : mutex(&value), locked(false)
		{
			mutex->lock();
			locked = true;
		}

		~GuidRegistryLock()
		{
			if (locked)
				mutex->unlock();
		}
	};

	template<class T>
	GuidItem<T>::~GuidItem()
	{
		if (registeredGuid)
		{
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

RBX::GuidRegistry::GuidRegistry() : tree(), mutex() {}

// INFERRED: global at 0x96d358 caches a value read from this+0x130 on first call
extern "C" void* g_fn_00449440_cache;
void* g_fn_00449440_cache;

struct Fn00449440Self
{
	char pad[0x130];
	void* cached;
};

extern "C" void __fastcall fn_00449440(Fn00449440Self* self, int unusedEdx)
{
	if (!g_fn_00449440_cache)
		g_fn_00449440_cache = self->cached;
}

template class std::_Tree<
    std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>, std::less<RBX::Guid::Data>,
        std::allocator<std::pair<const RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;

template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
    std::allocator<std::pair<const RBX::Guid::Data, RBX::Instance*> >, false> >;

template class std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> >, 0>;
template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> >, 0> >;
template class std::pair<std::_Tree<std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
                             std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> >, 0> >::iterator,
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> >, 0> >::iterator>;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> > >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*,
    std::less<RBX::Guid::Data>, std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> >, 0> >::_Node*>;
template class std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> >;
template class std::map<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const, RBX::Instance*> > >;

namespace RBX
{
	namespace Network
	{
		bool IdSerializer::trySerializeId(RakNet::BitStream& stream, const Instance* instance)
		{
			if (instance)
			{
				// INFERRED: the 2008 getGuid() registers first (util/GuidItem.h proposal); registerGuid is non-const.
				const_cast<Instance*>(instance)->registerGuid();
				Guid::Data id;
				instance->getGuid().extract(id);

				if (!scopeNames.trySend(stream, id.scope->name))
					return false;

				stream.WriteBits((unsigned char*)&id.index, 24);
				return true;
			}
			else
			{
				scopeNames.send(stream, Name::getNullName().name);
				return true;
			}
		}

		void IdSerializer::setRefValue(WaitItem& wi, Instance* instance) // 004a6de0
		{
			wi.desc->setRefValue(wi.instance.get(), instance);
		}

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

		bool StringSender::trySend(RakNet::BitStream& stream, const std::string& value) // 004a7ba0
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

		void StringSender::send(RakNet::BitStream& stream, const std::string& value) // 004a7e20
		{
			if (value == "")
			{
				stream.Write((unsigned char)0);
				return;
			}

			std::pair<std::map<std::string, unsigned char>::iterator, bool> pair = dictionary.insert(
			    std::pair<const std::string, unsigned char>(value, (unsigned char)lastIndex)); // 004a7a30

			if (!pair.second)
			{
				stream.Write(pair.first->second);
			}
			else
			{
				dictionary.erase(strings[lastIndex]);
				strings[lastIndex] = value;

				stream.Write((unsigned char)(lastIndex | 0x80));
				stream << value; // 004a6560
				lastIndex = lastIndex % 127 + 1;
			}
		}

		void StringSender::serializeString(
		    const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a83e0
		{
			const Instance* instance = static_cast<const Instance*>(property.getInstance());
			const Reflection::PropertyDescriptor& desc = property.getDescriptor();

			std::string value = desc.getStringValue(instance);
			send(bitStream, value);
		}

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

		void IdSerializer::serializeRef(
		    const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a8b90
		{
			const Reflection::RefPropertyDescriptor& prop =
			    static_cast<const Reflection::RefPropertyDescriptor&>(property.getDescriptor());
			serializeId(bitStream, (Instance*)prop.getRefValue(property.getInstance()));
		}

		bool IdSerializer::deserializeInstanceRef(RakNet::BitStream& stream, Instance*& instance, Guid::Data& id)
		{
			deserializeId(stream, id);
			return GuidItem<Instance>::lookupByGuid(id, instance);
		}

		void IdSerializer::resolvePendingBindings(Instance* instance, Guid::Data id)
		{
			std::map<Guid::Data, std::vector<WaitItem> >::iterator iter = waitItems.find(id);
			if (iter != waitItems.end())
			{
				std::for_each(
				    iter->second.begin(), iter->second.end(), boost::bind(&IdSerializer::setRefValue, _1, instance));
				waitItems.erase(iter);
			}
		}

		void IdSerializer::deserializeRef(Reflection::Property& property, RakNet::BitStream& stream)
		{
			Guid::Data id;
			deserializeId(stream, id);

			if (Instance* instance = static_cast<Instance*>(property.getInstance()))
			{
				const Reflection::RefPropertyDescriptor& desc =
				    static_cast<const Reflection::RefPropertyDescriptor&>(property.getDescriptor());
				Instance* target;
				if (GuidItem<Instance>::lookupByGuid(id, target))
				{
					desc.setRefValue(instance, target);
				}
				else
				{
					WaitItem item = {&desc, shared_from(instance)};
					waitItems[id].push_back(item);
				}
			}
		}
	}
}

template class std::_Tree<
    std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>, std::less<RBX::Guid::Data>,
        std::allocator<std::pair<const RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;

template class std::_Tree<std::_Tmap_traits<std::string, unsigned char, std::less<std::string>,
    std::allocator<std::pair<const std::string, unsigned char> >, false> >;

template class std::vector<RBX::Network::IdSerializer::WaitItem>;

template class std::map<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> >;

template class std::map<std::string, unsigned char>;

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Network::IdSerializer::WaitItem> >;

template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Guid::Data const,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > > >;

template class std::_Container_base_aux_alloc_real<std::allocator<
    std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> > >;

template class std::_Revranit<std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,
                                  std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::iterator<std::random_access_iterator_tag, RBX::Network::IdSerializer::WaitItem, int,
        RBX::Network::IdSerializer::WaitItem const*, RBX::Network::IdSerializer::WaitItem const&> >;

template class std::_Revranit<
    std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::iterator<std::random_access_iterator_tag, RBX::Network::IdSerializer::WaitItem, int,
        RBX::Network::IdSerializer::WaitItem*, RBX::Network::IdSerializer::WaitItem&> >;

template class std::_Tmap_traits<RBX::Guid::Data,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
    0>;

template class std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> >;

template class std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> >;

template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Guid::Data,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
    0> >::_Node*>;

template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        unsigned char, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::_Node*>;

template class std::allocator<std::pair<RBX::Guid::Data const,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > >;

template class std::allocator<
    std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >;

template class std::pair<
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::const_iterator,
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::const_iterator>;

template class std::pair<
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::iterator,
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::iterator>;

template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::const_iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::const_iterator>;

template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::iterator>;

template class std::reverse_iterator<std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> > >;

template class std::reverse_iterator<std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> > >;

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
int g_value;

struct S
{
	int f();
	char padding[0x130];
	int value;
};

int S::f()
{
	if (!g_value)
		g_value = value;
	return g_value;
}

#pragma float_control(pop)
