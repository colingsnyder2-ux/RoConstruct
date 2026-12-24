// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>
#include <StringCompressor.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/vectorMath.h>
#include "util/Math.h"
#include "util/Quaternion.h"
#include "v8datamodel/BrickColor.h"
#include "reflection/property.h"
#include <typeinfo>
#include <stdexcept>
#include "v8tree/Instance.h"
#include "Network/IdSerializer.h"
#include "util/Name.h"
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>

namespace RBX
{
	namespace Network
	{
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

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value)
		{
			stream.Read(value);
			return stream;
		}

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value)
		{
			stream.Read(value);
			return stream;
		}
		template<class T>
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, T& value);

		template<>
		RakNet::BitStream& operator>> <unsigned int>(RakNet::BitStream& stream, unsigned int& value)
		{
			stream.Read(value);
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value)
		{
			stream.Write(value.x);
			stream.Write(value.y);
			stream.Write(value.z);
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value)
		{
			stream.Write(value.r);
			stream.Write(value.g);
			stream.Write(value.b);
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::CoordinateFrame& cf)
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
	}
}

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
	}
}

namespace RBX
{
namespace Network
{
		void IdSerializer::setRefValue(WaitItem& wi, Instance* instance) // 004a6de0
		{
			wi.desc->setRefValue(wi.instance.get(), instance);
		}
}
}

namespace RBX
{
namespace Network
{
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
}
}

namespace RBX
{
namespace Network
{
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
}
}

namespace RBX
{
namespace Network
{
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
}
}

namespace RBX
{
namespace Network
{
		void StringSender::serializeString(
		    const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a83e0
		{
			const Instance* instance = static_cast<const Instance*>(property.getInstance());
			const Reflection::PropertyDescriptor& desc = property.getDescriptor();

			std::string value = desc.getStringValue(instance);
			send(bitStream, value);
		}
}
}

namespace RBX
{
namespace Network
{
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
}
}

namespace RBX
{
namespace Network
{
		void IdSerializer::serializeRef(
		    const Reflection::ConstProperty& property, RakNet::BitStream& bitStream) // 004a8b90
		{
			const Reflection::RefPropertyDescriptor& prop =
			    static_cast<const Reflection::RefPropertyDescriptor&>(property.getDescriptor());
			serializeId(bitStream, (Instance*)prop.getRefValue(property.getInstance()));
		}
}
}

namespace RBX
{
namespace Network
{
		bool IdSerializer::deserializeInstanceRef(RakNet::BitStream& stream, Instance*& instance, Guid::Data& id)
		{
			deserializeId(stream, id);
			return GuidItem<Instance>::lookupByGuid(id, instance);
		}
}
}

namespace RBX
{
namespace Network
{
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
}
}

namespace RBX
{
namespace Network
{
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
