// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_onrecv /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 DescriptorDictionary<T>::send(BitStream&) 004addb0 (class) / 004adec0 (prop) and
// DescriptorDictionary<T>::Receiver::receive(BitStream&) 004b1710 / 004b17f0, as declared by the scratch header
// _scratch_onrecv/Network/Replicator2008.h that Replicator::OnReceive 004b8c20 (ID_DICTIONARIES, 0x4d) is built with.
// Bodies: the ones native-classes/DescriptorDictionarySendRecv2008.cpp gives its stand-in Class/PropDictionarySender
// and -Receiver (same member layout +0x00 map / +0x20 bits / +0x24 vector / +0x3c receiveBits), bound here to the
// real member names. 004addb0 read from the target: operator<<(BitStream&, int) 004a61a0 of the entry count, then
// per entry the index (004a61a0) and the descriptor name string (004a6560).
// INFERRED (not byte-verified): the property entry text "Class.Property" and the receiver's name lookup loop.
#include "Network/Replicator2008.h"
#include "reflection/object.h"
#include "reflection/property.h"
#include <boost/thread/once.hpp>
#include <string>
#include <cstdio>
#include <vector>

namespace RBX
{
	namespace Network
	{
		// AppUnit49C_2008Streaming.cpp: 004a61a0 / 004a6250 / 004a6560 / 004a6610
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, int value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value);
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value);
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
			while (n > 0) { n >>= 1; ++b; }
			return b + 1;
		}
		static std::string entryName(const Reflection::ClassDescriptor* d) { return d->name.toString(); }
		static std::string entryName(const Reflection::PropertyDescriptor* d) { return d->owner.name.toString() + "." + d->name.toString(); }
		static std::vector<Reflection::ClassDescriptor*>& all(const Reflection::ClassDescriptor*) { return Reflection::allClassDescriptors(); }
		static std::vector<Reflection::PropertyDescriptor*>& all(const Reflection::PropertyDescriptor*)
		{
			boost::call_once(&Reflection::initPropertyRegistry, Reflection::propertyRegistryOnce);
			return Reflection::allPropertyDescriptors();
		}

		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& out)
		{
			out << (int)dictionary.size();
			for (typename std::map<const Descriptor*, int>::const_iterator it = dictionary.begin(); it != dictionary.end(); ++it)
			{
				out << it->second;
				std::string text = entryName(it->first);
				out << text;
			}
		}

		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::Receiver::receive(RakNet::BitStream& in)
		{
			int count = 0;
			in >> count;
			// Browser: DescriptorDictionaryBase's `dictionary[key] = (int)dictionary.size()` is sequenced right-to-left by MSVC (indices 0..N-1)
			// but left-to-right by clang (1..N), so the senders here use indices 1..N; keep slot N and size the bit count by count.
			descriptors.assign(count + 1, NULL);
			std::vector<Descriptor*>& known = all((const Descriptor*)0);
			for (int i = 0; i < count; ++i)
			{
				int key = 0;
				std::string text;
				in >> key;
				in >> text;
				if (key >= 0 && (size_t)key < descriptors.size())
				{
					for (size_t j = 0; j < known.size(); ++j)
						if (entryName(known[j]) == text)
						{
							descriptors[key] = known[j];
							break;
						}
					if (!descriptors[key])
						fprintf(stderr, "[dictionary] peer descriptor '%s' unknown here\n", text.c_str());
				}
			}
			receiveBits = calcBits((unsigned int)count);
		}

		// 004aeba0 DescriptorDictionary<T>::send(BitStream&, const T&): the body of native-classes/NetworkReplicator2008Items.cpp
		// (index = dictionary.find(descriptor)->second; WriteBits(&index, bits, true)). That template is never instantiated
		// there, but NewInstanceItem::write 004ae9a0 and ChangePropertyItem::write 004b6d10 call it; instantiate it here.
		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& bitStream, const Descriptor& descriptor)
		{
			int index = dictionary.find(&descriptor)->second;
			bitStream.WriteBits((const unsigned char*)&index, bits, true);
		}
		template void DescriptorDictionary<Reflection::ClassDescriptor>::send(RakNet::BitStream&, const Reflection::ClassDescriptor&);
		template void DescriptorDictionary<Reflection::PropertyDescriptor>::send(RakNet::BitStream&, const Reflection::PropertyDescriptor&);
		template void DescriptorDictionary<Reflection::ClassDescriptor>::send(RakNet::BitStream&);
		template void DescriptorDictionary<Reflection::PropertyDescriptor>::send(RakNet::BitStream&);
		template void DescriptorDictionary<Reflection::ClassDescriptor>::Receiver::receive(RakNet::BitStream&);
		template void DescriptorDictionary<Reflection::PropertyDescriptor>::Receiver::receive(RakNet::BitStream&);
	}
}
