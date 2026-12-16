// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// =============================================================================
// FactoryProductCreators2008Names.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FactoryProductCreatorsNames.cpp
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

#include "Network/Player.h"
namespace RBX
{
    template const ICreator& FactoryProduct<Network::Player, Instance, Network::sPlayer>::getCreator();
}
