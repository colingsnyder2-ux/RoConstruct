#include "v8datamodel/Camera.h"
#include "util/Math.h"

// INFERRED: Camera::setHeadingElevationDistance(float heading, float elevation, float distance).
// Members of RBX::Camera accessed by verified offset (+0x174 cameraGoal, +0x1a4 cameraFocus.rotation,
// +0x1c8 cameraFocus.translation, +0x1e4 cameraExternallyAdjusted).
extern "C" void __fastcall fn_005cc690(char* self, int unusedEdx, float heading, float elevation, float distance)
{
    RBX::Math::setHeadingElevation(*reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174), heading, elevation);
    *reinterpret_cast<G3D::Matrix3*>(self + 0x1a4) = reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174)->rotation;

    reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174)->translation =
        *reinterpret_cast<G3D::Vector3*>(self + 0x1c8) -
        (reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174)->rotation.getColumn(2) * G3D::CoordinateFrame::zLookDirection) * distance;
    *reinterpret_cast<bool*>(self + 0x1e4) = true;
}

#include "v8datamodel/Workspace.h"
#include "v8datamodel/ICharacterSubject.h"

// INFERRED: Address denotes a Camera property descriptor (desc_cameraType).
extern char g_00979ab0;

extern "C" RBX::ICameraOwner* __fastcall fn_005cbf50(void* self);
extern "C" int __fastcall fn_005cdf70(void* self);

static inline G3D::Vector3 helper_lookVector(const G3D::CoordinateFrame& cf)
{
    return cf.rotation.getColumn(2) * G3D::CoordinateFrame::zLookDirection;
}

static inline void helper_setCameraType(RBX::Camera* self, RBX::Camera::CameraType type)
{
    int& cameraType = *reinterpret_cast<int*>(reinterpret_cast<char*>(self) + 0x1d4);
    if (cameraType != static_cast<int>(type))
    {
        cameraType = static_cast<int>(type);
        self->raisePropertyChanged(
            *reinterpret_cast<RBX::Reflection::PropertyDescriptor*>(&g_00979ab0));
        if (RBX::ICameraOwner* owner = fn_005cbf50(self))
            owner->cameraMoved();
    }
}

static inline void helper_setCameraCoordinateFrameNoLerp(RBX::Camera* self, const G3D::CoordinateFrame& value)
{
    *reinterpret_cast<G3D::CoordinateFrame*>(reinterpret_cast<char*>(self) + 0x174) = value;
    fn_005cdf70(self);
}

static inline bool helper_zoomExtents(RBX::Camera* self, const G3D::Rect2D& viewPort)
{
    if (RBX::ICameraOwner* owner = fn_005cbf50(self))
    {
        self->zoomExtents(owner->computeCameraOwnerExtents(), viewPort, RBX::Camera::ZOOM_IN_OR_OUT);
        return true;
    }
    return false;
}

// INFERRED: Camera::setImageServerViewNoLerp (005ce480), matching Camera.cpp.
// Uses static inline helper_lookVector (rotation.getColumn(2) * zLookDirection) to avoid emitting lookVector COMDAT.
extern "C" void __fastcall fn_005ce480(
    RBX::Camera* self, int unusedEdx,
    const G3D::CoordinateFrame& modelCoord, const G3D::Rect2D& viewPort)
{
    G3D::Vector3 look = helper_lookVector(modelCoord);

    bool noTilt = (fabs(look.y) > 0.95);
    if (noTilt)
    {
        look = -G3D::Vector3::unitZ();
    }
    else
    {
        look.y = 0;
        look = look.direction();
    }

    G3D::CoordinateFrame lookCoord;

    lookCoord.lookAt(look);
    lookCoord.rotation *= G3D::Matrix3::fromEulerAnglesZXY(G3D::toRadians(45), G3D::toRadians(35), 0.0f);

    look = helper_lookVector(lookCoord);
    lookCoord.translation = (look * 10.0f) + modelCoord.translation;

    lookCoord.lookAt(modelCoord.translation);

    helper_setCameraType(self, RBX::Camera::FIXED_CAMERA);
    self->setCameraFocus(modelCoord.translation);
    helper_setCameraCoordinateFrameNoLerp(self, lookCoord);
    helper_zoomExtents(self, viewPort);
    fn_005cdf70(self);
}

// 00568ea0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sCamera>();

// 005cd8b0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/FlagStand.h"

template void RBX::Name::callDoDeclare<RBX::sFlagStand>();

// 0045dbc0 ?create@Creator@?$FactoryProduct@VCamera@RBX@@VInstance@2@$1?sCamera@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost: explicit template instantiation (template_instances.py, byte-proved standalone)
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Camera, RBX::Instance, RBX::sCamera>::Creator::create() const;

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

void RBX::HistoryItem::captureProperty(const Reflection::PropertyDescriptor* property)
{
    if (property->isReadOnly()) return;
    if (property->isWriteOnly()) return;
    Reflection::Value value;
    property->getVariant(object.get(), value);
    const Reflection::PropertyDescriptor* key = property;
    properties[key] = value;
}

void RBX::HistoryItem::applyProperty(
    const std::pair<const Reflection::PropertyDescriptor*, Reflection::Value>& property)
{
    property.first->setVariant(object.get(), property.second);
}

static __forceinline RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* instance)
{
    RBX::HistoryRecord::iterator it = record->find(instance);
    return it != record->end() ? &it->second : NULL;
}

void RBX::HistoryItem::unplayProperty(
    const std::pair<const Reflection::PropertyDescriptor*, Reflection::Value>& property)
{
    bool isParent = property.first == &Instance::propParent;
    std::list<HistoryRecord*>::iterator it = service->backward;
    while (it != service->history.begin()) {
        --it;
        HistoryItem* item = findHistoryItem(*it, object.get());
        if (item) {
            std::map<const Reflection::PropertyDescriptor*, Reflection::Value>::iterator found = item->properties.find(property.first);
            if (found != item->properties.end()) {
                std::pair<const Reflection::PropertyDescriptor* const, Reflection::Value> value = *found;
                value.first->setVariant(item->object.get(), value.second);
                return;
            }
            if (isParent && item->kind == 1) {
                object->setParent(item->parent.get());
                return;
            }
        }
    }
}

#include "v8datamodel/Selection.h"
#include <boost/shared_ptr.hpp>

namespace RBX {

// INFERRED: the disassembly calls the Clothing ctor (0x5d5700) and the
// shared_ptr<Script> ctor with Creatable<Instance>::Deleter (0x48f650).
// Both are most likely identical-code-folded with the Selection equivalents,
// so this uses the vendor form that builds a Selection.
// INFERRED: Instance.h is not at v8datamodel/Instance.h, so only Selection.h
// is included and it is assumed to pull in Instance and Creatable.
template<>
template<>
boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>()
{
    return boost::shared_ptr<Selection>(new Selection(), Deleter());
}

}

#include "v8datamodel/Clothing.h"

namespace RBX
{
	// INFERRED: the DescribedCreatable<Clothing, CharacterAppearance, sClothing> base constructor (0x5d5270),
	// the vtable stores and the default construction of outfit1 / outfit2 (std::string plus Name::getNullName())
	// are all emitted implicitly by the compiler. Only the body is explicit:
	// a temporary std::string("Clothing") is passed to Instance::setName (0x55af90).
	Clothing::Clothing()
	{
		setName("Clothing");
	}
}
