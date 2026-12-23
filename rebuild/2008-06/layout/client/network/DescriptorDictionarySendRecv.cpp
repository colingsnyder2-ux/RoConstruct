// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Replicator2008.h"
#include "reflection/object.h"
#include "reflection/property.h"
#include <boost/thread/once.hpp>
#include <map>
#include <vector>
#include <string>

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned int value);
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value);
		template<typename T>
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, T& value);
	}

	namespace Reflection
	{
		std::vector<ClassDescriptor*>& allClassDescriptors();
		void initPropertyRegistry();
		std::vector<PropertyDescriptor*>& allPropertyDescriptors();
		extern boost::once_flag propertyRegistryOnce;
	}

	namespace Network
	{
		static int calcBits(unsigned int n)
		{
			int b = -1;
			while (n > 0)
			{
				n >>= 1;
				++b;
			}
			return b + 1;
		}

		// 12-13: bodies are the real DescriptorDictionary<T> members (header Network/Replicator2008.h), no longer
		// ClassDictionarySender/... stand-ins reached through link-line /alternatename (wasm has no such alias).

		template<>
		void DescriptorDictionary<Reflection::ClassDescriptor>::send(RakNet::BitStream& out)
		{
			out << (unsigned int)dictionary.size();
			for (std::map<const Reflection::ClassDescriptor*, int>::const_iterator it = dictionary.begin();
			    it != dictionary.end(); ++it)
			{
				out << (unsigned int)it->second;
				std::string text = it->first->name.toString();
				out << text;
			}
		}

		template<>
		void DescriptorDictionary<Reflection::PropertyDescriptor>::send(RakNet::BitStream& out)
		{
			out << (unsigned int)dictionary.size();
			for (std::map<const Reflection::PropertyDescriptor*, int>::const_iterator it = dictionary.begin();
			    it != dictionary.end(); ++it)
			{
				out << (unsigned int)it->second;
				std::string text = it->first->owner.name.toString() + "." + it->first->name.toString();
				out << text;
			}
		}

		template<>
		void DescriptorDictionary<Reflection::ClassDescriptor>::Receiver::receive(RakNet::BitStream& in)
		{
			unsigned int count = 0;
			in >> count;
			descriptors.assign(count, NULL);
			std::vector<Reflection::ClassDescriptor*>& all = Reflection::allClassDescriptors();
			for (unsigned int i = 0; i < count; ++i)
			{
				unsigned int key = 0;
				std::string text;
				in >> key;
				in >> text;
				if (key < descriptors.size())
				{
					for (size_t j = 0; j < all.size(); ++j)
					{
						if (all[j]->name.toString() == text)
						{
							descriptors[key] = all[j];
							break;
						}
					}
				}
			}
			receiveBits = calcBits((unsigned int)descriptors.size());
		}

		template<>
		void DescriptorDictionary<Reflection::PropertyDescriptor>::Receiver::receive(RakNet::BitStream& in)
		{
			unsigned int count = 0;
			in >> count;
			descriptors.assign(count, NULL);
			boost::call_once(&Reflection::initPropertyRegistry, Reflection::propertyRegistryOnce);
			std::vector<Reflection::PropertyDescriptor*>& all = Reflection::allPropertyDescriptors();
			for (unsigned int i = 0; i < count; ++i)
			{
				unsigned int key = 0;
				std::string text;
				in >> key;
				in >> text;
				if (key < descriptors.size())
				{
					for (size_t j = 0; j < all.size(); ++j)
					{
						if ((all[j]->owner.name.toString() + "." + all[j]->name.toString()) == text)
						{
							descriptors[key] = all[j];
							break;
						}
					}
				}
			}
			receiveBits = calcBits((unsigned int)descriptors.size());
		}

		class Item
		{
		public:
			virtual ~Item() {}
		};

		struct ItemPtr
		{
			boost::shared_ptr<Item> ptr;
			ItemPtr(Item* p);
		};

		ItemPtr::ItemPtr(Item* p) : ptr(p) {}
	}

	struct InstanceIterator
	{
		void* cont;
		void* ptr;
		bool operator!=(const InstanceIterator& other) const;
	};

	bool InstanceIterator::operator!=(const InstanceIterator& other) const
	{
		return ptr != other.ptr;
	}
}
