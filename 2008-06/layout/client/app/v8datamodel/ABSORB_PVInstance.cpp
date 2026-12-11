// 2008-06 native RBX::PVInstance unit rows (inactive): the original PVInstance unit 00608950..006099f2 follows the
// Contact unit (00606b00..00608945) and precedes the Feature unit (00609a30..). Declarations come from the shared
// native-headers/v8datamodel/PVInstance.h (read-only here). Layout read from the constructor 006098d0 and the bodies:
//   IsControllable +0x140 (dirty +0x141, object +0x144, getFunc +0x148), IsTopFlag +0x158 (dirty +0x159),
//   TopPVController +0x170 (dirty +0x174, object +0x178, getFunc +0x180), controllerType +0x194,
//   showControllerFlag +0x198, legacyOffset +0x19c; IPrimaryPart / ILocation virtual bases through the vbptr +0x134;
//   Instance parent +0x104, children (copy_on_write_ptr) +0x108.
// Verified by tests/record_native_contact_unit2008.py.
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/XmlElement.h"
#include "v8datamodel/UserController.h"

namespace RBX
{
	// The unit's three descriptors, in donor order (dynamic initializers not recorded here).
	// 0097b9b8: initializer 007f79c0 passes "CoordinateFrame" 00832b2c, "Data" 00822490, no getter, setter 00609150,
	// functionality 0 (LEGACY) to the PropDescriptor constructor 00609410.
	Reflection::PropDescriptor<PVInstance, G3D::CoordinateFrame> desc_CoordFrame("CoordinateFrame", "Data", NULL, &PVInstance::setPVGridOffsetLegacy, Reflection::PropertyDescriptor::LEGACY);
	// 0097b9d4: the descriptor setShowControllerFlag 00609a00 raises; its getter 00608950 is emitted for it. Initializer
	// 007f7a00 passes "ControllerFlagShown" 0084296c, "Appearance" 008329ac, getter 00608950, setter 00609a00, 5 (STANDARD).
	Reflection::PropDescriptor<PVInstance, bool> prop_ControllerFlagShown("ControllerFlagShown", "Appearance", &PVInstance::getShowControllerFlag, &PVInstance::setShowControllerFlag, Reflection::PropertyDescriptor::STANDARD);

	// 0097b994 (setControllerType 006099e5)
	const Reflection::EnumPropDescriptor<PVInstance, Controller::ControllerType> PVInstance::prop_ControllerType("Controller", "Behavior", &PVInstance::getControllerType, &PVInstance::setControllerType, Reflection::PropertyDescriptor::STANDARD);

#pragma warning (push)
#pragma warning (disable : 4355) // 'this' : used in base member initializer list
	// 006098d0: vbptr +0x134 (0x830fac) when constructing the most-derived object, Instance(name) 0055b960, the
	// Described<PVInstance> descriptor at +0x1c (classDescriptor 00585090), then the members in declaration order.
	PVInstance::PVInstance(const char* name)
		: Base(name),
		  IsControllable(this, &PVInstance::computeIsControllable),
		  IsTopFlag(this, &PVInstance::computeIsTopFlag),
		  TopPVController(this, &PVInstance::computeTopPVController),
		  controllerType(Controller::NO_CONTROLLER),
		  showControllerFlag(true),
		  legacyOffset(NULL)
	{
	}
#pragma warning (pop)

	// 006090c0: isTopLevelPVInstance 005840a0 out of line, the raw parent (+0x104, no getTypedParent assert call) passed
	// to getTopPVController 0059a9e0.
	bool PVInstance::computeIsTopFlag() const
	{
		if (!IsControllable.getValue() || controllerType == Controller::NO_CONTROLLER)
			return false;

		if (isTopLevelPVInstance())
			return true;

		return static_cast<const PVInstance*>(getParent())->getTopPVController()->getControllerType() == Controller::NO_CONTROLLER;
	}

	// 00609150: new CoordinateFrame (0x30, ctor 004782d0) only while no legacy offset is stored; no RBXASSERT.
	void PVInstance::setPVGridOffsetLegacy(const G3D::CoordinateFrame& _offset)
	{
		if (!legacyOffset)
		{
			legacyOffset.reset(new G3D::CoordinateFrame());
			*legacyOffset = _offset;
		}
	}

	// 00609690 (573 B, exact batch 39): the 2007 openrbx statement shape (FUNCTION ROBLOX 0x005f8170): an inline
	// top-level test (dynamic_cast parent 006a17c6, out-of-line getTypedRoot<PVInstance> 005836d0 compared with the raw
	// parent +0x104), copy of the ComputeProp<RCP<Controller>>::operator RCP 00608e70 temporary, and the return built
	// from getPointer() (inline RCP(T*) ctor around setPointer 00598fa0). ControllerService::getController 005cbd10,
	// ServiceProvider::create<ControllerService> 005a3330. Earlier near misses (571 B / 567 B / 653 B, batch 24) wrote
	// the test out in the function body or through getTypedParent.
	G3D::ReferenceCountedPointer<Controller> PVInstance::computeTopPVController() const
	{
		if (!isTopLevelPVInstance())
		{
			G3D::ReferenceCountedPointer<Controller> parentController =
				static_cast<const PVInstance*>(getParent())->TopPVController;

			if (parentController.notNull() && parentController->getControllerType() != Controller::NO_CONTROLLER)
			{
				if (!parentController->isUserController())
					return parentController.getPointer();
			}
		}

		ControllerService* service = ServiceProvider::create<ControllerService>(this);
		return service ? service->getController(getControllerType(), this) : G3D::ReferenceCountedPointer<Controller>();
	}

	// 00609a00
	void PVInstance::setShowControllerFlag(bool _showControllerFlag)
	{
		if (showControllerFlag != _showControllerFlag)
		{
			showControllerFlag = _showControllerFlag;
			raisePropertyChanged(prop_ControllerFlagShown);
		}
	}
	// 00608960: Workspace::findWorkspace 005a3380, RootInstance::moveToPoint 005909e0.
	void PVInstance::moveToPoint(G3D::Vector3 point)
	{
		Workspace* workspace = Workspace::findWorkspace(this);
		if (workspace)
			workspace->moveToPoint(this, point);
	}

	// 00608fa0: scoped_ptr reset (operator delete 006a067a), then the PVInstance children recursively.
	void PVInstance::clearLegacyOffset()
	{
		legacyOffset.reset();

		for (size_t i = 0; i < numChildren(); ++i)
		{
			PVInstance* pvChild = dynamic_cast<PVInstance*>(getChild(i));
			if (pvChild)
				pvChild->clearLegacyOffset();
		}
	}

#ifdef NATIVE_CONTACTUNIT_PENDING
	// 006089a0: "Feature" (00830598) element whose name attribute is "Part" (008329ec) or "Item" (00830584).
	void PVInstance::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		if (propertyElement->getTag() == "Feature")
		{
			const Name* name = NULL;
			propertyElement->findAttributeValue(name_name, name);

			if (*name == "Part")
			{
				readProperties(propertyElement, binder);
				return;
			}
			if (*name == "Item")
			{
				readProperties(propertyElement, binder);
				return;
			}
		}

		Instance::readProperty(propertyElement, binder);
	}

	// 00608b60: dirtyAll (+0x174, +0x141, +0x159) then the PVInstance parent (vtable slot 0x48 / 4).
	void PVInstance::onChildControllerChanged()
	{
		dirtyAll();

		PVInstance* pvParent = queryTypedParent<PVInstance>();
		if (pvParent)
			pvParent->onChildControllerChanged();
	}

	// 00608d10
	void PVInstance::onParentControllerChanged()
	{
		dirtyAll();

		for (size_t i = 0; i < numChildren(); ++i)
		{
			PVInstance* pvChild = dynamic_cast<PVInstance*>(getChild(i));
			if (pvChild)
				pvChild->onParentControllerChanged();
		}
	}

	// inline in every caller (TopPVController first: 00608b64 / 00608bad / 00608d13)
	void PVInstance::dirtyAll()
	{
		TopPVController.setDirty();
		IsControllable.setDirty();
		IsTopFlag.setDirty();
	}

	// 00608ba0
	void PVInstance::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);

		dirtyAll();
	}

	// 00608bd0
	void PVInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		dirtyAll();

		Instance::onDescendentRemoving(instance);
	}

	// 00608da0: dynamic_cast<const IControllable*> (RTTI 009482a8) of each child, vtable slot 1.
	bool PVInstance::computeIsControllable() const
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const IControllable* controllableChild = dynamic_cast<const IControllable*>(getChild(i));
			if (controllableChild)
			{
				if (controllableChild->isControllable())
					return true;
			}
		}

		return false;
	}

	// 00608a60 (onChildAdded and onChildRemoving share the body: ICF)
	void PVInstance::onChildAdded(Instance* instance)
	{
		PVInstance* pvInstance = dynamic_cast<PVInstance*>(instance);
		if (pvInstance)
		{
			pvInstance->onChildControllerChanged();
			pvInstance->onParentControllerChanged();
		}
	}

	void PVInstance::onChildRemoving(Instance* instance)
	{
		PVInstance* pvInstance = dynamic_cast<PVInstance*>(instance);
		if (pvInstance)
		{
			pvInstance->onChildControllerChanged();
			pvInstance->onParentControllerChanged();
		}
	}

	// 00608aa0
	void PVInstance::renderCoordinateFrame(Adorn* adorn)
	{
		adorn->setObjectToWorldMatrix(getLocation());
		adorn->axes(G3D::Color3::red(), G3D::Color3::green(), G3D::Color3::blue(), 10.0f);
	}

	// 00608bf0
	void PVInstance::onExtentsChanged() const
	{
		const PVInstance* pvParent = queryTypedParent<PVInstance>();
		if (pvParent)
			pvParent->onExtentsChanged();
	}

	// 006099c0: prop_ControllerType 0097b994.
	void PVInstance::setControllerType(Controller::ControllerType _control)
	{
		if (controllerType != _control)
		{
			controllerType = _control;
			onChildControllerChanged();
			onParentControllerChanged();
			raisePropertyChanged(prop_ControllerType);
		}
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class G3D::ReferenceCountedPointer<RBX::Controller>;
template class RBX::Reflection::EnumDesc<enum RBX::Controller::ControllerType>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Controller::ControllerType>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Controller::ControllerType> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::Controller::ControllerType> > >;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::Controller::ControllerType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Controller::ControllerType> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::Controller::ControllerType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Controller::ControllerType> >,0> >;
template class std::_Vector_val<enum RBX::Controller::ControllerType,std::allocator<enum RBX::Controller::ControllerType> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::Controller::ControllerType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Controller::ControllerType> >,0> >::_Node *>;
template class std::map<RBX::Name const *,enum RBX::Controller::ControllerType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Controller::ControllerType> > >;
template class std::vector<enum RBX::Controller::ControllerType,std::allocator<enum RBX::Controller::ControllerType> >;

namespace RBX
{
	// 00609020: the body is empty. The compiler-generated member teardown gives the disassembly:
	//   legacyOffset (boost::scoped_ptr<CoordinateFrame>, +0x19c) -> operator delete,
	//   TopPVController (ComputeProp holding a G3D::ReferenceCountedPointer<Controller>, +0x170) ->
	//     InterlockedDecrement, zeroWeakPointers, virtual deleting dtor,
	//   then Instance::~Instance (0055a540).
	// INFERRED: no explicit statements are needed in the body; the members' destructors do the work.
	PVInstance::~PVInstance()
	{
	}
}

namespace RBX
{
	void PVInstance::setControllerType(Controller::ControllerType _control)
	{
		if (controllerType != _control) {
			controllerType = _control;

			onChildControllerChanged();
			onParentControllerChanged();

			raisePropertyChanged(prop_ControllerType);
		}
	}
}

// INFERRED: the vendor g3d-6.09 code was built with /fp:fast; the pragma below approximates it.
#pragma float_control(precise, off, push)

namespace {

struct Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    // INFERRED: float-wise copy (the original copies via the FPU, not integer moves).
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
    Vector3& operator=(const Vector3& v) { x = v.x; y = v.y; z = v.z; return *this; }

    // INFERRED: Vector3::zero() is inlined with its own static guard bit.
    static const Vector3& zero() {
        static const Vector3 v(0.0f, 0.0f, 0.0f);
        return v;
    }
};

struct AABB {
    Vector3 lo;
    Vector3 hi;
    AABB(const Vector3& l, const Vector3& h) : lo(l), hi(h) {}
};

}

// INFERRED: a static AABB built from two Vector3::zero() corners (24 bytes at 0x975550).
extern "C" const AABB* fn_00583860()
{
    static const AABB b(Vector3::zero(), Vector3::zero());
    return &b;
}

#pragma float_control(pop)

// 00609590: explicit instantiation of the class the body at 00609590 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)() const, void (RBX::PVInstance::*)(RBX::Controller::ControllerType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)() const, void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)(), void (RBX::PVInstance::*)(RBX::Controller::ControllerType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)(), void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&), RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: minimal local types; layout from disassembly (member pointer at +0x1c deleted, then base vtable restored).
namespace RBX {
class TextureId {};
namespace Reflection {
struct PropDescriptor {
    virtual ~PropDescriptor() {}
    int pad[6]; // INFERRED: fields up to +0x1c
};
template <class T, int B>
struct BoundProp : PropDescriptor {
    void* p; // INFERRED: owned pointer at +0x1c
    BoundProp() : p(0) {}
    ~BoundProp() { delete (char*)p; }
};
}
struct Sky {
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

#undef _RELEASEASSERT

namespace RBX {
PVInstance* PVInstance::getTopLevelPVParent()
{
    PVInstance* part = this;
    while (!part->isTopLevelPVInstance())
        part = static_cast<PVInstance*>(part->getParent());
    return part;
}
}
