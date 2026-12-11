// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native FactoryProduct<C, D, N>::creator dynamic initializers (??__E?creator@...) and atexit destructors
// (??__F?creator@...) of 15 classes whose original rows lie in the 007ee760..00800ce0 initializer runs (inactive).
// Same pattern as FactoryProductCreators2008Sound.cpp: the creator body is defined here, one explicit getCreator()
// instantiation per class emits its creator object, initializer and atexit destructor.
// Each initializer: call_once(Name::callDoDeclare<N>), creators[&Name::doDeclare<N>()] = &creator, isConstructed = 0x29a.
//   RunService 007ee760/007fa0b0, Selection 007ee8f0/007fa0f0, Authoring 007eebe0/007fa310,
//   NetworkClient 007f1a50/007fb990, NetworkServer 007f1aa0/007fb950, Hint 007f1da0/007fbc40,
//   Snap 007f2310/007fc260, Weld 007f2360/007fc220, Glue 007f23b0/007fc1e0, Rotate 007f2400/007fc1a0,
//   RotateP 007f2450/007fc160, RotateV 007f24a0/007fc120, Sparkles 007f5b50/007fe8b0,
//   Vector3Value 007f8a20/00800ce0, Color3Value 007f8ac0/00800c60.
#include "util/RunStateOwner.h"
#include "v8datamodel/Selection.h"
#include "AuthoringSettings.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "v8datamodel/Message.h"
#include "v8datamodel/JointInstance.h"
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
