// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_adorn /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// Real 2008-06 ClassDictionarySender/Receiver and PropDictionarySender/Receiver send/receive
// (replaces 0x0 and "bad allocation" aliases in Replicator::OnReceive 004b8c20.obj).
#include "Network/Replicator2008.h"
#include "reflection/object.h"
#include "reflection/property.h"
#include <boost/thread/once.hpp>
#include <map>
#include <vector>
#include <string>

namespace RBX {
namespace Network {
	RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned int value);
	RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);
	RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value);
	template<typename T> RakNet::BitStream& operator>>(RakNet::BitStream& stream, T& value);
}
}

namespace RBX
{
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
			while (n > 0) { n >>= 1; ++b; }
			return b + 1;
		}

		// Layout matches DescriptorDictionaryBase<T> at +0x00 (edi+0x3c / edi+0x80)
		class ClassDictionarySender
		{
		public:
			std::map<const Reflection::ClassDescriptor*, int> dictionary;
			int bits;
			void send(RakNet::BitStream& out);
		};

		class PropDictionarySender
		{
		public:
			std::map<const Reflection::PropertyDescriptor*, int> dictionary;
			int bits;
			void send(RakNet::BitStream& out);
		};

		// Layout matches DescriptorDictionary<T> suffix at +0x24 (edi+0x60 / edi+0xa4)
		class ClassDictionaryReceiver
		{
		public:
			std::vector<const Reflection::ClassDescriptor*> descriptors;
			int receiveBits;
			void receive(RakNet::BitStream& in);
		};

		class PropDictionaryReceiver
		{
		public:
			std::vector<const Reflection::PropertyDescriptor*> descriptors;
			int receiveBits;
			void receive(RakNet::BitStream& in);
		};

		void ClassDictionarySender::send(RakNet::BitStream& out)
		{
			out << (unsigned int)dictionary.size();
			for (std::map<const Reflection::ClassDescriptor*, int>::const_iterator it = dictionary.begin(); it != dictionary.end(); ++it)
			{
				out << (unsigned int)it->second;
				std::string text = it->first->name.toString();
				out << text;
			}
		}

		void PropDictionarySender::send(RakNet::BitStream& out)
		{
			out << (unsigned int)dictionary.size();
			for (std::map<const Reflection::PropertyDescriptor*, int>::const_iterator it = dictionary.begin(); it != dictionary.end(); ++it)
			{
				out << (unsigned int)it->second;
				std::string text = it->first->owner.name.toString() + "." + it->first->name.toString();
				out << text;
			}
		}

		void ClassDictionaryReceiver::receive(RakNet::BitStream& in)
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

		void PropDictionaryReceiver::receive(RakNet::BitStream& in)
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

		// Used by 004b8c20.obj (Replicator::OnReceive) when wrapping a newly allocated Replicator::Item
		class Item { public: virtual ~Item() {} };
		struct ItemPtr
		{
			boost::shared_ptr<Item> ptr;
			ItemPtr(Item* p);
		};
		ItemPtr::ItemPtr(Item* p) : ptr(p) {}
	}

	// Used by 004b8c20.obj (Replicator::OnReceive) when iterating replicationContainers (MSVC9 checked vector iterator)
	struct InstanceIterator
	{
		void* cont;
		void* ptr;
		bool operator!=(const InstanceIterator& other) const;
	};
	bool InstanceIterator::operator!=(const InstanceIterator& other) const { return ptr != other.ptr; }
}
