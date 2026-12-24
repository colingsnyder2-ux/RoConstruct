// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ChatEnter.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "script/Script.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Feature.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Visit.h"
#include "util/Object.h"
#include "util/Object.inl"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Message.h"

template boost::shared_ptr<ChatEnter> RBX::Creatable<RBX::Instance>::create<ChatEnter>();
template boost::shared_ptr<RBX::Network::Players> RBX::Creatable<RBX::Instance>::create<RBX::Network::Players>();
template boost::shared_ptr<RBX::ModelInstance> RBX::Creatable<RBX::Instance>::create<RBX::ModelInstance>();
template boost::shared_ptr<RBX::Script> RBX::Creatable<RBX::Instance>::create<RBX::Script>();
template boost::shared_ptr<RBX::LocalScript> RBX::Creatable<RBX::Instance>::create<RBX::LocalScript>();
template boost::shared_ptr<RBX::ChangeHistoryService> RBX::Creatable<RBX::Instance>::create<
    RBX::ChangeHistoryService>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance,
    RBX::sModel>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Script, RBX::Instance, RBX::sScript>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalScript, RBX::Script,
    RBX::sLocalScript>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ChangeHistoryService, RBX::Instance,
    RBX::sChangeHistoryService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyAngularVelocity, RBX::BodyMover,
    RBX::sBodyAngularVelocity>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyColors, RBX::CharacterAppearance,
    RBX::sBodyColors>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyForce, RBX::BodyMover,
    RBX::sBodyForce>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyThrust, RBX::BodyMover,
    RBX::sBodyThrust>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyVelocity, RBX::BodyMover,
    RBX::sBodyVelocity>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature,
    RBX::sMotorFeature>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RunService, RBX::Instance,
    RBX::sRunService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ShirtGraphic, RBX::CharacterAppearance,
    RBX::sShirtGraphic>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Skin, RBX::CharacterAppearance,
    RBX::sSkin>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnerService, RBX::Instance,
    RBX::sSpawnerService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::VelocityMotor, RBX::JointInstance,
    RBX::sVelocityMotor>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::Creator::create()
    const;

template class boost::shared_ptr<ChatEnter>;
template class boost::shared_ptr<RBX::LocalScript>;
template class boost::shared_ptr<RBX::Network::Players>;
template class boost::shared_ptr<RBX::Script>;

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();
CREATOR(RBX::Decal, RBX::FaceInstance, RBX::sDecal)
CREATOR(RBX::Texture, RBX::Decal, RBX::sTexture)
CREATOR(RBX::Message, RBX::Instance, RBX::sMessage)
