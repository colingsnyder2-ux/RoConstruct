// =============================================================================
// Vector3__NetworkSerializeTemplates2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__NetworkSerializeTemplates2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include "reflection/property.h"
#include <typeinfo>

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Color3& value);
	}

	namespace Reflection
	{
		template<typename T>
		T ConstProperty::getValue() const
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		template<typename T>
		void Property::setValue(const T& value)
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			typed->setValue(getInstance(), value);
		}
	}

	namespace Network
	{
		template<typename T>
		void serialize(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			bitStream << property.getValue<T>();
		}

		template<typename T>
		void deserialize(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			T value;
			bitStream >> value;
			if (property.getInstance())
				property.setValue<T>(value);
		}

		template void serialize<G3D::Vector3>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::Vector3>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<G3D::Color3>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::Color3>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<G3D::CoordinateFrame>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<G3D::CoordinateFrame>(Reflection::Property&, RakNet::BitStream&);
		template void deserialize<float>(Reflection::Property&, RakNet::BitStream&);
		template void serialize<double>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template void deserialize<double>(Reflection::Property&, RakNet::BitStream&);
	}
}
