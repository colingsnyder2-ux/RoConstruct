// STOPGAP: FactoryProduct<C, D, N>::creator dynamic initializers for family 2 (14 classes), not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// Same pattern as FactoryProductCreators2008Names.cpp: Creator() registers creators[&className()] = this and sets
// isConstructed = 666 (0x29a); one explicit getCreator() instantiation per class emits the creator object and its
// .CRT$XCU initializer. Original initializers (73 B each), in ascending address order:
//   007f59c0 BodyAngularVelocity, 007f5a10 Rocket, 007f5a60 ObjectValue (doDeclare 005bfdb0), 007f5ab0 DebrisService,
//   007f5b00 Seat (doDeclare 005bfe90), 007f5b50 Sparkles, 007f88e0 IntValue, 007f8930 BoolValue, 007f8980 DoubleValue,
//   007f89d0 StringValue, 007f8a20 Vector3Value (006332d0), 007f8a70 CFrameValue, 007f8ac0 Color3Value (006333b0),
//   007f8b10 BrickColorValue.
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
