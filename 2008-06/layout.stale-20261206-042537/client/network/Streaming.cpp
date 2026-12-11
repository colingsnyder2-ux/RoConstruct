// 2008-06 native RBX::Network streaming rows of the Network/Streaming.cpp unit inside the application range
// 0049c000..004a8000 (inactive). Declarations: native-headers/AppUnit49C_2008/Streaming2008.h. RakNet::BitStream and
// StringCompressor are the RakNet 3.x library headers (tools/rbxgs/Client/Network/raknet30/Source, read-only).
// Bodies are in address order of the original. Verified by tests/record_native_app_unit49c_2008.py.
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

namespace RBX
{
	namespace Network
	{
		// dup5: void __cdecl RBX::Network::serializeEnum(class RBX::Reflection::ConstProperty const &,class RakNet:: defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: void __cdecl RBX::Network::deserializeEnum(class RBX::Reflection::Property &,class RakNet::BitStream defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator<<(class RakNet::BitStream &,bool) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,bool &) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: bool __cdecl RBX::Network::brickEq(float,float) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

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

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator<<(class RakNet::BitStream &,int) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,long &) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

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

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator<<(class RakNet::BitStream &,unsigned char) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value)          // 004a6380
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> unsigned char failed");
			return stream;
		}

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator<<(class RakNet::BitStream &,float) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,float &) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator<<(class RakNet::BitStream &,double) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,double &) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator<<(class RakNet::BitStream &,class std::basi defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,class std::basi defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: void __cdecl RBX::Network::writeBrickVector(class RakNet::BitStream &,class G3D::Vector3 const &) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: void __cdecl RBX::Network::readBrickVector(class RakNet::BitStream &,class G3D::Vector3 &) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value)     // 004a69a0
		{
			stream.Write(value.x);
			stream.Write(value.y);
			stream.Write(value.z);
			return stream;
		}

		// dup5: void __cdecl RBX::Network::rationalize(class G3D::CoordinateFrame &) defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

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

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,class G3D::Coor defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,class G3D::Vect defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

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

		// dup5: class RakNet::BitStream & __cdecl RBX::Network::operator>>(class RakNet::BitStream &,class RBX::Bric defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here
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

		// dup5: void __cdecl RBX::Network::serialize<class RBX::BrickColor>(class RBX::Reflection::ConstProperty con defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here

		// dup5: void __cdecl RBX::Network::deserialize<class RBX::BrickColor>(class RBX::Reflection::Property &,clas defined in native-classes/AppUnit49C_2008Streaming.cpp (obj AppUnit49C_2008Streaming.obj); definition dropped here
	}
}

// 004a7150: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8tree/Instance.h"
#include "Network/IdSerializer.h"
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
