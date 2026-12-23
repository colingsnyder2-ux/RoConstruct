// =============================================================================
// Streaming.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Streaming.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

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
}

namespace RBX
{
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

RBX::GuidRegistry::GuidRegistry() : tree(), mutex() {}

// INFERRED: global at 0x96d358 caches a value read from this+0x130 on first call
extern "C" void* g_fn_00449440_cache;
void* g_fn_00449440_cache;

struct Fn00449440Self {
	char pad[0x130];
	void* cached;
};

extern "C" void __fastcall fn_00449440(Fn00449440Self* self, int unusedEdx)
{
	if (!g_fn_00449440_cache)
		g_fn_00449440_cache = self->cached;
}

template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>,
	std::less<RBX::Guid::Data>, std::allocator<std::pair<const RBX::Guid::Data,
	std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;

template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
	std::allocator<std::pair<const RBX::Guid::Data, RBX::Instance*> >, false> >;

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value) { stream.Read(value); return stream; }
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value) { stream.Read(value); return stream; }
		template<class T> RakNet::BitStream& operator>>(RakNet::BitStream& stream, T& value);
		template<> RakNet::BitStream& operator>><unsigned int>(RakNet::BitStream& stream, unsigned int& value) { stream.Read(value); return stream; }
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value) { stream.Write(value.x); stream.Write(value.y); stream.Write(value.z); return stream; }
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value) { stream.Write(value.r); stream.Write(value.g); stream.Write(value.b); return stream; }
	}

	namespace Network
	{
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

template class std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >;
template class std::pair<std::_Tree<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >::iterator,std::_Tree<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >::iterator>;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> > >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> >;
template class std::map<RBX::Guid::Data,RBX::Instance *,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,RBX::Instance *> > >;
