// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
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

		// dedup: RBX::Network::operator>> defined in dup5_client_network_Streaming.obj






		// dedup: RBX::Network::operator>> defined in dup5_client_network_Streaming.obj






		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned char value)           // 004a6350
		{
			stream.Write(value);
			return stream;
		}

		// dedup: RBX::Network::operator>> defined in dup5_client_network_Streaming.obj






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

		// dedup: RBX::Network::operator<< defined in dup5_client_network_Streaming.obj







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

		// dedup: RBX::Network::operator<< defined in dup5_client_network_Streaming.obj



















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

// 2008-06 native STL instance of the Network/Replicator.cpp unit inside the application range 004b8000..004bc000
// (inactive): std::_Tree<map<Guid::Data, std::vector<IdSerializer::WaitItem> > traits>::erase(const_iterator,
// const_iterator) at 004b8a80, on the IdSerializer::waitItems element types of the read-only
// native-headers/Network/IdSerializer.h (+0x2b54). Evidence: the original body calls the map's own
// erase(const_iterator) 004a8d50 and _Erase(_Node*) 004b7e10 (bodies bytes-equal to this build's instances of the
// Guid::Data tree), and the IdSerializer map destructor 004b93d0 (counted by network-replicator) calls it.
// The std::string -> unsigned char dictionary tree builds the same bytes, but its erase(first, last) relocations
// point at its own helpers (folded with set<ContentId> 0046af90), so 004b8a80 is the Guid::Data instance.
// Explicit instantiation of the tree class only (VS2008 applies the access checks to an explicit member-function
// instantiation, C2248 on the protected WaitItem, but not to an explicit class instantiation; std::map does not
// instantiate the members of its _Tree base, so the tree itself is named). Verified by tests/record_native_app_unit4b8.py.

template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>,
	std::less<RBX::Guid::Data>, std::allocator<std::pair<const RBX::Guid::Data,
	std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;

// 2008-06 native STL instance of the Network/Replicator.cpp unit inside the application range 004ac000..004b0000
// (inactive): the tree of std::map<Guid::Data, Instance*>, the GuidRegistry::tree of the read-only
// native-headers/util/GuidRegistry.h. Rows: erase(const key_type&) 004af4c0 (caller 004b3760) with its
// _Eqrange 004ad940 and std::_Distance2<const_iterator, unsigned int> 004ad520; erase(first, last) is 004983f0
// (outside this range). Verified by tests/record_native_app_unit4ac.py.

template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, RBX::Instance*, std::less<RBX::Guid::Data>,
	std::allocator<std::pair<const RBX::Guid::Data, RBX::Instance*> >, false> >;

// Stream operators after the rbxgs donor (Client/Network/Streaming.cpp).
namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value) { stream.Read(value); return stream; }
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value) { stream.Read(value); return stream; }
		template<class T> RakNet::BitStream& operator>>(RakNet::BitStream& stream, T& value);
		template<> RakNet::BitStream& operator>><unsigned int>(RakNet::BitStream& stream, unsigned int& value) { stream.Read(value); return stream; }
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value) { stream << value.x; stream << value.y; stream << value.z; return stream; }
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value) { stream << value.r; stream << value.g; stream << value.b; return stream; }
	}
}

namespace RBX
{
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
