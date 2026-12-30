// Streaming.h
// Binary stream read/write helpers for replication and serialization.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>

namespace RakNet
{
	class BitStream;
}

namespace G3D
{
	class Vector3;
	class CoordinateFrame;
}

namespace RBX
{
	class BrickColor;

	namespace Reflection
	{
		class ConstProperty;
		class Property;
	}

	namespace Network
	{
		// Property streaming (callers: the Replicator property serialisation 004b6890 / 004b6ab0).
		template<typename T>
		void serialize(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);   // <std::string> 004a6d00, <BrickColor> 004a7570
		template<typename T>
		void deserialize(Reflection::Property& property, RakNet::BitStream& bitStream);           // <std::string> 004a6d60, <BrickColor> 004a75b0
		void serializeEnum(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream); // 004a5a30
		void deserializeEnum(Reflection::Property& property, RakNet::BitStream& bitStream);       // 004a5a70

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, bool value);                    // 004a5b10
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, int value);                     // 004a61a0
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned char value);           // 004a6350
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, float value);                   // 004a6400
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, double value);                  // 004a64b0
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);      // 004a6560
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value);     // 004a69a0

		RakNet::BitStream& operator>>(RakNet::BitStream& stream, bool& value);                   // 004a5b30
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, long& value);                   // 004a61d0
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value);                    // 004a6250
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned int& value);           // 004a62d0
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value);          // 004a6380
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, float& value);                  // 004a6430
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, double& value);                 // 004a64e0
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value);            // 004a6610
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector3& value);           // 004a6cd0
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, BrickColor& value);             // 004a7000

		bool brickEq(float a, float b);                                                          // 004a5bc0
		// isBrickLocation 004a5c00 is static in the unit (v is passed in esi): not declared here.
		void writeBrickVector(RakNet::BitStream& stream, const G3D::Vector3& value);             // 004a6700
		void readBrickVector(RakNet::BitStream& stream, G3D::Vector3& value);                    // 004a67c0
		void rationalize(G3D::CoordinateFrame& value);                                           // 004a6a00
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::CoordinateFrame& value); // 004a6ab0
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::CoordinateFrame& value);   // 004a6b80
	}
}
