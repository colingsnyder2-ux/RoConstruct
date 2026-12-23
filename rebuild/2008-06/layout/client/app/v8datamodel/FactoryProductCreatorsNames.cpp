// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/RunStateOwner.h"
#include "v8datamodel/Selection.h"
#include "AuthoringSettings.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "v8datamodel/Message.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Value.h"
#include "Network/Player.h"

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
CREATOR(RBX::RunService, RBX::Instance, RBX::sRunService)
CREATOR(RBX::Selection, RBX::Instance, RBX::sSelection)
CREATOR(AuthoringSettings, RBX::GlobalSettings::Item, sAuthoringSettings)
CREATOR(RBX::Network::Client, RBX::Network::Peer, RBX::Network::sClient)
CREATOR(RBX::Network::Server, RBX::Network::Peer, RBX::Network::sServer)
CREATOR(RBX::Hint, RBX::Message, RBX::sHint)
CREATOR(RBX::Snap, RBX::JointInstance, RBX::sSnap)
CREATOR(RBX::Weld, RBX::JointInstance, RBX::sWeld)
CREATOR(RBX::Glue, RBX::JointInstance, RBX::sGlue)
CREATOR(RBX::Rotate, RBX::JointInstance, RBX::sRotate)
CREATOR(RBX::RotateP, RBX::JointInstance, RBX::sRotateP)
CREATOR(RBX::RotateV, RBX::JointInstance, RBX::sRotateV)
CREATOR(RBX::Sparkles, RBX::Instance, RBX::sSparkles)
CREATOR(RBX::Vector3Value, RBX::Instance, RBX::sVector3Value)
CREATOR(RBX::Color3Value, RBX::Instance, RBX::sColor3Value)
template const RBX::Name& RBX::Name::declare<RBX::sHint>();   // callDoDeclare<sHint> 004a1b60 (jmp doDeclare 004a16f0)

namespace RBX
{
	template const ICreator& FactoryProduct<Network::Player, Instance, Network::sPlayer>::getCreator();
}
