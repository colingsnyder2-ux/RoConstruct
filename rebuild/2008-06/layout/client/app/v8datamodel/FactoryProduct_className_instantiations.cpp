// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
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
