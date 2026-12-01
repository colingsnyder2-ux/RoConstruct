#include "v8datamodel/Accoutrement.h"

namespace RBX
{
	const char sHat[] = "Hat";

	// INFERRED: same local template member definitions as native-classes/Accoutrement.cpp (generic ones are not in shared headers).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	template<> Reflection::ClassDescriptor& Reflection::Described<Hat, sHat,
		FactoryProduct<Hat, Accoutrement, sHat> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Accoutrement::classDescriptor(), sHat);
		return descriptor;
	}

	template class FactoryProduct<Hat, Accoutrement, sHat>;
	template DescribedCreatable<Hat, Accoutrement, sHat>::DescribedCreatable();
}

// INFERRED: sub_004306c0 (placeholder name for 004306c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/DataModel.h"

namespace RBX { class DataModel; }

extern boost::shared_ptr<RBX::DataModel> activeDocDataModel;

boost::shared_ptr<RBX::DataModel> sub_004306c0()
{
    return activeDocDataModel;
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

// 005cdcf0: explicit instantiation of the class the body at 005cdcf0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)() const, void (RBX::Camera::*)(RBX::Camera::CameraType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)() const, void (RBX::Camera::*)(RBX::Camera::CameraType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)(), void (RBX::Camera::*)(RBX::Camera::CameraType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(char const*, char const*, RBX::Camera::CameraType (RBX::Camera::*)(), void (RBX::Camera::*)(RBX::Camera::CameraType const&), RBX::Reflection::PropertyDescriptor::Functionality);
