#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	extern Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint;

// removed: dead (OPT:REF), no original identity: Accoutrement::setAttachmentPoint
}

// 00432790: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

template<>
template<>
boost::shared_ptr<Hat> __cdecl Creatable<Instance>::create<Hat>()
{
	return boost::shared_ptr<Hat>(new Hat(), Creatable<Instance>::Deleter());
}

}

// 00432810 ?create@Creator@?$FactoryProduct@VHat@RBX@@VAccoutrement@2@$1?sHat@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@: explicit template instantiation (template_instances.py, byte-proved standalone)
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement, RBX::sHat>::Creator::create() const;

// 00568ea0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Camera.h"

template void RBX::Name::callDoDeclare<RBX::sCamera>();

// 005cd8b0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/FlagStand.h"

template void RBX::Name::callDoDeclare<RBX::sFlagStand>();

// 005cdcf0: explicit instantiation of the class the body at 005cdcf0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)() const, void (RBX::Camera::*)(RBX::Camera::CameraType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)() const, void (RBX::Camera::*)(RBX::Camera::CameraType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)(), void (RBX::Camera::*)(RBX::Camera::CameraType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)(), void (RBX::Camera::*)(RBX::Camera::CameraType const&), RBX::Reflection::PropertyDescriptor::Functionality);

// Isolated ABI trial. Requires the 2008 property descriptor candidate header;
// do not include in the live client until descriptor construction and slots agree.
#include "v8datamodel/HistoryRecord.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/Instance.h"

// removed: dead (OPT:REF), no original identity: HistoryItem::captureProperty
// removed: dead (OPT:REF), no original identity: HistoryItem::applyProperty
static __forceinline RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* instance)
{
    RBX::HistoryRecord::iterator it = record->find(instance);
    return it != record->end() ? &it->second : NULL;
}

// removed: dead (OPT:REF), no original identity: HistoryItem::unplayProperty
