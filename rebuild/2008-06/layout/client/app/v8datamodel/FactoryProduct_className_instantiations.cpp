// =============================================================================
// FactoryProduct_className_instantiations.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FactoryProduct_className_instantiations.cpp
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

#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Value.h"

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className()
	{
		return Name::declare<ClassName>();
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator()
	{
		getCreators().erase(&className());
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();
CREATOR(RBX::BodyAngularVelocity, RBX::BodyMover, RBX::sBodyAngularVelocity)
CREATOR(RBX::Rocket, RBX::BodyMover, RBX::sRocket)
CREATOR(RBX::ObjectValue, RBX::Instance, RBX::sObjectValue)
CREATOR(RBX::DebrisService, RBX::Instance, RBX::sDebrisService)
CREATOR(RBX::Seat, RBX::PartInstance, RBX::sSeat)
CREATOR(RBX::Sparkles, RBX::Instance, RBX::sSparkles)
CREATOR(RBX::IntValue, RBX::Instance, RBX::sIntValue)
CREATOR(RBX::BoolValue, RBX::Instance, RBX::sBoolValue)
CREATOR(RBX::DoubleValue, RBX::Instance, RBX::sDoubleValue)
CREATOR(RBX::StringValue, RBX::Instance, RBX::sStringValue)
CREATOR(RBX::Vector3Value, RBX::Instance, RBX::sVector3Value)
CREATOR(RBX::CFrameValue, RBX::Instance, RBX::sCFrameValue)
CREATOR(RBX::Color3Value, RBX::Instance, RBX::sColor3Value)
CREATOR(RBX::BrickColorValue, RBX::Instance, RBX::sBrickColorValue)
