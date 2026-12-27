// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Feature.h"
#include "util/Object.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/FaceInstance.h"
#include "v8datamodel/Sky.h"
#include "util/Object.inl"
#include "Network/Player.h"
#include "reflection/reflection.inl"
#include "Network/Client2008.h"
#include "v8datamodel/Lighting2008.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/FlagStandService.h"
#include "Network/ClientProxy2008.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "v8datamodel/Selection.h"
#include "ChatEnter.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "script/Script.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Message.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/GeometryService.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/TimerService.h"
#include "LocalBackpack2008/LocalBackpack2008.h"

namespace RBX
{
	const char* const sSkyRt = "SkyboxRt";
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hole, RBX::Feature, RBX::sHole>::Creator::create()
    const;
template class RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>;
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)() const, void (RBX::FaceInstance::*)(RBX::NormalId),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)() const,
    void (RBX::FaceInstance::*)(RBX::NormalId const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)(), void (RBX::FaceInstance::*)(RBX::NormalId),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance, enum RBX::NormalId>::EnumPropDescriptor(
    char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)(), void (RBX::FaceInstance::*)(RBX::NormalId const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

namespace RBX
{
	template class FactoryProduct<Network::Player, Instance, Network::sPlayer>;

	char sArrowTool[] = "Arrow";
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Client, RBX::Network::Peer,
    RBX::Network::sClient>::Creator::create(void) const;

namespace RBX
{
	template class FactoryProduct<Lighting, Instance, sLighting>;
	template class FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel>;

	template FactoryProduct<Camera, Instance, sCamera>::FactoryProduct();
	template DescribedCreatable<Camera, Instance, sCamera>::DescribedCreatable();
	template FactoryProduct<RunService, Instance, sRunService>::FactoryProduct();
	template DescribedCreatable<RunService, Instance, sRunService>::DescribedCreatable();
	template FactoryProduct<FlagStandService, Instance, sFlagStandService>::FactoryProduct();
	template DescribedCreatable<FlagStandService, Instance, sFlagStandService>::DescribedCreatable();

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// getCreator() is public, creator private: calling it for each class emits the creator object, its initializer
// and its atexit destructor.
template const RBX::ICreator& RBX::FactoryProduct<RBX::Soundscape::SoundChannel, RBX::Instance,
    RBX::Soundscape::sSoundChannel>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Soundscape::SoundService, RBX::Instance,
    RBX::Soundscape::sSoundService>::getCreator();

typedef RBX::Creatable<RBX::Instance>::Deleter CreatableInstanceDeleter;

template boost::detail::shared_count::shared_count(RBX::Network::Client*, CreatableInstanceDeleter);     // 0049a0a0
template boost::detail::shared_count::shared_count(RBX::Network::Server*, CreatableInstanceDeleter);     // 0049a310
template boost::detail::shared_count::shared_count(RBX::Network::Replicator*, CreatableInstanceDeleter); // 0049e590
template boost::detail::shared_count::shared_count(
    RBX::Network::Server::ClientProxy*, CreatableInstanceDeleter); // 004a1be0
template boost::detail::shared_count::shared_count(RBX::Network::Replicator::ReplicatorStatsItem*,
    CreatableInstanceDeleter); // 004ac3a0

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

template boost::shared_ptr<RBX::RunService> RBX::Creatable<RBX::Instance>::create<RBX::RunService>();
template boost::shared_ptr<RBX::DebugSettings> RBX::Creatable<RBX::Instance>::create<RBX::DebugSettings>();
template boost::shared_ptr<CRenderSettings> RBX::Creatable<RBX::Instance>::create<CRenderSettings>();
template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();
template boost::shared_ptr<RBX::Network::Player> RBX::Creatable<RBX::Instance>::create<RBX::Network::Player>();
template boost::shared_ptr<RBX::Selection> RBX::Creatable<RBX::Instance>::create<RBX::Selection>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RunService, RBX::Instance,
    RBX::sRunService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::DebugSettings, RBX::GlobalSettings::Item,
    RBX::sDebugSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item,
    sRenderSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Team, RBX::Instance, RBX::sTeam>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Player, RBX::Instance,
    RBX::Network::sPlayer>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Selection, RBX::Instance,
    RBX::sSelection>::Creator::create() const;

template class boost::shared_ptr<CRenderSettings>;
template class boost::shared_ptr<RBX::DebugSettings>;
template class boost::shared_ptr<RBX::Network::Player>;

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

CREATOR(RBX::Decal, RBX::FaceInstance, RBX::sDecal)
CREATOR(RBX::Texture, RBX::Decal, RBX::sTexture)
CREATOR(RBX::Message, RBX::Instance, RBX::sMessage)
CREATOR(RBX::Accoutrement, RBX::Instance, RBX::sAccoutrement)
CREATOR(RBX::Backpack, RBX::Hopper, RBX::sBackpack)
CREATOR(RBX::BodyColors, RBX::CharacterAppearance, RBX::sBodyColors)
CREATOR(RBX::BodyForce, RBX::BodyMover, RBX::sBodyForce)
CREATOR(RBX::BodyGyro, RBX::BodyMover, RBX::sBodyGyro)
CREATOR(RBX::BodyPosition, RBX::BodyMover, RBX::sBodyPosition)
CREATOR(RBX::BodyThrust, RBX::BodyMover, RBX::sBodyThrust)
CREATOR(RBX::BodyVelocity, RBX::BodyMover, RBX::sBodyVelocity)
CREATOR(RBX::Camera, RBX::Instance, RBX::sCamera)
CREATOR(RBX::ChangeHistoryService, RBX::Instance, RBX::sChangeHistoryService)
CREATOR(RBX::Reflection::Metadata::Class, RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sClass)
CREATOR(RBX::Reflection::Metadata::Classes, RBX::Instance, RBX::Reflection::Metadata::sClasses)
CREATOR(RBX::ClickDetector, RBX::Instance, RBX::sClickDetector)
CREATOR(RBX::Clothing, RBX::CharacterAppearance, RBX::sClothing)
CREATOR(RBX::ControllerService, RBX::Instance, RBX::sControllerService)
CREATOR(RBX::DebugSettings, RBX::GlobalSettings::Item, RBX::sDebugSettings)
CREATOR(RBX::Reflection::Metadata::Events, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sEvents)
CREATOR(RBX::Explosion, RBX::Instance, RBX::sExplosion)
CREATOR(RBX::FlagStandService, RBX::Instance, RBX::sFlagStandService)
CREATOR(RBX::FlagStand, RBX::PartInstance, RBX::sFlagStand)
CREATOR(RBX::Flag, RBX::Tool, RBX::sFlag)
CREATOR(RBX::ForceField, RBX::Instance, RBX::sForceField)
CREATOR(RBX::Reflection::Metadata::Functions, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sFunctions)
CREATOR(RBX::GameSettings, RBX::GlobalSettings::Item, RBX::sGameSettings)
CREATOR(RBX::GeometryService, RBX::Instance, RBX::sGeometryService)
CREATOR(RBX::Hat, RBX::Accoutrement, RBX::sHat)
CREATOR(RBX::Hole, RBX::Feature, RBX::sHole)
CREATOR(RBX::HopperBin, RBX::BackpackItem, RBX::sHopperBin)
CREATOR(RBX::Humanoid, RBX::Instance, RBX::sHumanoid)
CREATOR(RBX::LegacyHopperService, RBX::Hopper, RBX::sLegacyHopperService)
CREATOR(RBX::Lighting, RBX::Instance, RBX::sLighting)
CREATOR(RBX::LocalScript, RBX::Script, RBX::sLocalScript)
CREATOR(RBX::Reflection::Metadata::Member, RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sMember)
CREATOR(RBX::ModelInstance, RBX::PVInstance, RBX::sModel)
CREATOR(RBX::MotorFeature, RBX::Feature, RBX::sMotorFeature)
CREATOR(RBX::Motor, RBX::JointInstance, RBX::sMotor)
CREATOR(RBX::Pants, RBX::Clothing, RBX::sPants)
CREATOR(RBX::PartInstance, RBX::PVInstance, RBX::sPart)
CREATOR(RBX::Reflection::Metadata::Properties, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sProperties)
CREATOR(RBX::Script, RBX::Instance, RBX::sScript)
CREATOR(RBX::ShirtGraphic, RBX::CharacterAppearance, RBX::sShirtGraphic)
CREATOR(RBX::Shirt, RBX::Clothing, RBX::sShirt)
CREATOR(RBX::Skin, RBX::CharacterAppearance, RBX::sSkin)
CREATOR(RBX::Sky, RBX::Instance, RBX::sSky)
CREATOR(RBX::SpawnLocation, RBX::PartInstance, RBX::sSpawnLocation)
CREATOR(RBX::SpawnerService, RBX::Instance, RBX::sSpawnerService)
CREATOR(RBX::SpecialShape, RBX::Instance, RBX::sSpecialShape)
CREATOR(RBX::StarterPackService, RBX::Hopper, RBX::sStarterPackService)
CREATOR(RBX::Team, RBX::Instance, RBX::sTeam)
CREATOR(RBX::Teams, RBX::Instance, RBX::sTeams)
CREATOR(RBX::TimerService, RBX::Instance, RBX::sTimerService)
CREATOR(RBX::Tool, RBX::BackpackItem, RBX::sTool)
CREATOR(RBX::VelocityMotor, RBX::JointInstance, RBX::sVelocityMotor)
CREATOR(RBX::Visit, RBX::Instance, RBX::sVisit)
CREATOR(RBX::LocalBackpackItem, RBX::Widget, RBX::sLocalBackpackItem)
CREATOR(RBX::LocalBackpack, RBX::RelativePanel, RBX::sLocalBackpack)
