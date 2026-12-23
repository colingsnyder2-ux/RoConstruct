// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: the registrar class name and that the three trailing registration functions are plain free functions.
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8datamodel/Message.h"
#include "humanoid/Humanoid2008.h"
#include "v8tree/Instance.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/Hopper.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "script/Script.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Stats.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "util/ContentProvider.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Feature.h"
#include "util/Sound.h"

namespace RBX
{
	void registerBodyMovers();     // 00630860
	void registerValueClasses();   // 00637ae0
}

class NativeClassRegistration
{
public:
	NativeClassRegistration();
};

NativeClassRegistration::NativeClassRegistration()
{
	using namespace RBX;
	Accoutrement::classDescriptor();
	Backpack::classDescriptor();
	BodyColors::classDescriptor();
	ClickDetector::classDescriptor();
	ControllerService::classDescriptor();
	Explosion::classDescriptor();
	Flag::classDescriptor();
	FlagStand::classDescriptor();
	FlagStandService::classDescriptor();
	ForceField::classDescriptor();
	GameSettings::classDescriptor();
	GeometryService::classDescriptor();
	GlobalSettings::classDescriptor();
	Hat::classDescriptor();
	Hint::classDescriptor();
	Humanoid::classDescriptor();
	Instance::classDescriptor();
	RunService::classDescriptor();
	Hopper::classDescriptor();
	LocalBackpack::classDescriptor();
	LocalBackpackItem::classDescriptor();
	LocalScript::classDescriptor();
	Message::classDescriptor();
	Selection::classDescriptor();
	ShirtGraphic::classDescriptor();
	Shirt::classDescriptor();
	Pants::classDescriptor();
	Seat::classDescriptor();
	Sparkles::classDescriptor();
	StarterPackService::classDescriptor();
	Stats::StatsService::classDescriptor();
	Visit::classDescriptor();
	DebrisService::classDescriptor();
	TimerService::classDescriptor();
	SpawnerService::classDescriptor();
	ContentProvider::classDescriptor();
	ChangeHistoryService::classDescriptor();
	Glue::classDescriptor();
	Motor::classDescriptor();
	Rotate::classDescriptor();
	RotateP::classDescriptor();
	RotateV::classDescriptor();
	Snap::classDescriptor();
	Weld::classDescriptor();
	MotorFeature::classDescriptor();
	Hole::classDescriptor();
	registerSound();               // 005bbeb0 (call at 005c3d89; AppUnit5B4SoundReflection.cpp)
	registerBodyMovers();
	registerValueClasses();
}
