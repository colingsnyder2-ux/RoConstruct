// 004b1690: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Backpack.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sBackpack>();

// Name::callDoDeclare<sX>() tail-jump thunks (5 B) for names registered by their owner class; native util/Name.h.
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Camera.h"
#include "reflection/Metadata.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/JointInstance.h"

template void RBX::Name::callDoDeclare<RBX::sBackpack>();
template void RBX::Name::callDoDeclare<RBX::sBackpackItem>();
template void RBX::Name::callDoDeclare<RBX::sCamera>();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClasses>();
template void RBX::Name::callDoDeclare<RBX::sDebugSettings>();
template void RBX::Name::callDoDeclare<RBX::sFeature>();
template void RBX::Name::callDoDeclare<RBX::sFlag>();
template void RBX::Name::callDoDeclare<RBX::sFlagStand>();
template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();
template void RBX::Name::callDoDeclare<RBX::sGameSettings>();
template void RBX::Name::callDoDeclare<RBX::sGlobalSettings>();
template void RBX::Name::callDoDeclare<RBX::sHat>();
template void RBX::Name::callDoDeclare<RBX::sHole>();
template void RBX::Name::callDoDeclare<RBX::sHopperBin>();
template void RBX::Name::callDoDeclare<RBX::sIntValue>();
template void RBX::Name::callDoDeclare<RBX::sJointInstance>();

// 004b2430 ?create@Creator@?$FactoryProduct@VSnap@RBX@@VJointInstance@2@$1?sSnap@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boos: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Snap, RBX::JointInstance, RBX::sSnap>::Creator::create() const;

#include "v8datamodel/Sky.h"

// INFERRED: Instructions match with relocations masked; relocation targets remain unverified.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt", "Appearance", &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD);

// INFERRED: sub_004d6fb0 (placeholder name for 004d6fb0 from the identity tier): returns the translation of the camera focus frame; body byte-proved
namespace RBX {
G3D::Vector3 Camera::sub_004d6fb0() const
{
	return G3D::Vector3(cameraFocus.translation.x, cameraFocus.translation.y, cameraFocus.translation.z);
}
}

// 005e1560: explicit instantiation of the class the body at 005e1560 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/reflection.h"
#include "v8datamodel/Lighting2008.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,float __cdecl(void),0>;

// 005e1690: explicit instantiation of the class the body at 005e1690 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/Vector3.h>

template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,class G3D::Vector3 __cdecl(void),0>;

// 005e1780: explicit instantiation of the class the body at 005e1780 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,double __cdecl(void),0>;

// 00432520 ??$create@VAccoutrement@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VAccoutrement@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::Accoutrement> RBX::Creatable<RBX::Instance>::create<RBX::Accoutrement>();
