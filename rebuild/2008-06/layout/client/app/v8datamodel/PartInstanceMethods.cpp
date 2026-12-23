// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"
#include "AppDraw/Draw.h"
#include "AppDraw/HitTest.h"
#include "tool/Dragger.h"
#include "util/Math.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/JointInstance.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/ClickDetector.h"
#include "util/Object.h"
#include "v8datamodel/Hopper.h"
#include "util/Name.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "util/boost.hpp"
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/Filters.h"
#include "v8world/ContactManager.h"
#include "v8world/Primitive.h"
#include "humanoid/Humanoid2008.h"
#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>

// INFERRED: the shared native util/SurfaceType.h currently stops at GLUE = 4 (proposal sent to its owner: add
// computeSurfacesNeedAdorn 00599640 (cmp eax, 6 / 8 / 7 for ROTATE / ROTATE_P / ROTATE_V) and WorldJointRotate 00645e40.
// Unit-local stand-ins at global scope: once RBX::ROTATE.. exist, lookup inside namespace RBX finds those first.
namespace
{
	const RBX::SurfaceType ROTATE = static_cast<RBX::SurfaceType>(6);
	const RBX::SurfaceType ROTATE_V = static_cast<RBX::SurfaceType>(7);
	const RBX::SurfaceType ROTATE_P = static_cast<RBX::SurfaceType>(8);
}

namespace RBX
{
	// 0059b970: the vtable stores, the ContentId (+0x3c8) / Primitive (+0x228) / IRenderable (+0x1cc) / Notifier member
	// teardown and the tail call of ~DescribedCreatable<PartInstance, PVInstance, sPart> (00598df0 / 00599ea0).
	PartInstance::~PartInstance()
	{
	}

	// 00598de0
	Surfaces& PartInstance::getSurfaces()
	{
		return surfaces;
	}

	// 005995f0
	bool PartInstance::nonNullInWorkspace(boost::shared_ptr<PartInstance> part)
	{
		return part.get() && part->myWorld;
	}

	// 00598c70 (BoundFuncDesc "BreakJoints" initializer 007f44be)
	void PartInstance::destroyJoints()
	{
		World* world = Workspace::getWorldIfInWorkspace(this);
		if (world)
			world->destroyJoints(&primitive);
	}

	// 00598c90 (BoundFuncDesc "MakeJoints" initializer 007f44fe)
	void PartInstance::join()
	{
		World* world = Workspace::getWorldIfInWorkspace(this);
		if (world)
			world->createJoints(&primitive);
	}

	// 00599640: SurfaceType 6 / 7 / 8 tests through Surfaces::operator[] 005ecc00 and Surface::getSurfaceType 005f1290
	bool PartInstance::computeSurfacesNeedAdorn() const
	{
		for (int i = 0; i < 6; i++)
		{
			Surface& current = surfaces[(NormalId)i];
			if (current.getSurfaceType() == ROTATE || current.getSurfaceType() == ROTATE_P || current.getSurfaceType() == ROTATE_V)
				return true;
		}
		return false;
	}

	// 00599730: parentState * *legacyOffset (scoped_ptr +0x19c), then Primitive::setGridCorner 005e8500
	void PartInstance::legacyTraverseState(const G3D::CoordinateFrame& parentState)
	{
		G3D::CoordinateFrame myState = parentState * *legacyOffset;
		primitive.setGridCorner(myState);
	}

	// 00599770: the IControllable override (this = PartInstance + 0x130)
	bool PartInstance::isControllable() const
	{
		for (int i = 0; i < 6; i++)
		{
			Surface& current = surfaces[(NormalId)i];
			if ((current.getSurfaceType() == ROTATE_P || current.getSurfaceType() == ROTATE_V) && current.isControllable())
				return true;
		}
		return false;
	}

	// 005997c0: PersistentPart +0x398, IsControllable +0x141, SurfacesNeedAdorn +0x3b1, then IRenderable 005dd540
	void PartInstance::onSurfaceChanged(RBX::NormalId surfId)
	{
		PersistentPart.setDirty();
		IsControllable.setDirty();
		SurfacesNeedAdorn.setDirty();
		shouldRenderSetDirty();
	}

	// 005997f0
	void PartInstance::setPhysics(const G3D::CoordinateFrame& value)
	{
		if (value != getCoordinateFrame())
		{
			primitive.setCoordinateFrame(value);
			PersistentPart.setDirty();
			onExtentsChanged();
		}
	}

	// 00598cb0
	const G3D::CoordinateFrame& PartInstance::getCoordinateFrame() const
	{
		return primitive.getCoordinateFrame();
	}

	// 00598cd0: Geometry grid size (Primitive geometry +0x9c, i.e. PartInstance +0x2c4)
	const G3D::Vector3& PartInstance::getPartSizeXml() const
	{
		return primitive.getGeometry()->getGridSize();
	}

	// 00598ce0
	G3D::Vector3 PartInstance::getPartSizeUi() const
	{
		return getPartSizeXml();
	}

	// 00598d10: Primitive dragging +0xa8 (+0x2d0)
	bool PartInstance::getDragging() const
	{
		return primitive.getDragging();
	}

	// 00598d40: Primitive anchored +0xa9 (+0x2d1)
	bool PartInstance::getAnchored() const
	{
		return primitive.getAnchor();
	}

	// 00598d50: Primitive friction +0xb0 (+0x2d8)
	float PartInstance::getFriction() const
	{
		return primitive.getFriction();
	}

	// 00598d60: Primitive elasticity +0xb4 (+0x2dc)
	float PartInstance::getElasticity() const
	{
		return primitive.getElasticity();
	}

	// 005993e0
	G3D::CoordinateFrame PartInstance::worldSnapLocation() const
	{
		G3D::Vector3 halfSize = getPartSizeXml() * 0.5f;

		G3D::Vector3 snapInPart;
		snapInPart.y = -halfSize.y;
		snapInPart.x = halfSize.x - G3D::iRound(floorf(halfSize.x));
		snapInPart.z = halfSize.z - G3D::iRound(floorf(halfSize.z));

		G3D::CoordinateFrame localSnapLocation(snapInPart);
		return primitive.getCoordinateFrame() * localSnapLocation;
	}

	// 005994c0: Math::snapToGrid 005def40 with Dragger::dragSnap 00640470, Math::fuzzyEq 005de2a0
	bool PartInstance::aligned() const
	{
		G3D::CoordinateFrame myCoord = worldSnapLocation();
		G3D::CoordinateFrame myCoordSnapped = Math::snapToGrid(myCoord, Dragger::dragSnap());

		return Math::fuzzyEq(myCoord, myCoordSnapped, 0.00001, 0.00001);
	}

	// 00599220
	Vector6<SurfaceType> Surfaces::surf6() const
	{
		Vector6<SurfaceType> answer;
		for (int i = 0; i < 6; i++)
			answer[i] = (*const_cast<Surfaces*>(this))[(NormalId)i].getSurfaceType();
		return answer;
	}

	// 00599690: Part(type, size, Color4, surf6, cframe) 00598ad0
	Part PartInstance::computePersistentPart() const
	{
		const G3D::CoordinateFrame& cframe = primitive.getCoordinateFrame();
		float transparency = 1.0f - alpha();

		return Part(partType, getPartSizeXml(), G3D::Color4(getColor3(), transparency), surfaces.surf6(), cframe);
	}

	// 00599eb0: Math::iRoundVector3 005de090, BRICK * 1.2f (00832a18) / PLATE * 0.4f (00827278)
	G3D::Vector3 PartInstance::uiToXmlSize(const G3D::Vector3& uiSize) const
	{
		G3D::Vector3 gridUiSize = Math::iRoundVector3(uiSize.max(G3D::Vector3(1.0f, 1.0f, 1.0f)));
		G3D::Vector3 xmlSize = gridUiSize;

		switch (formFactor)
		{
		case BRICK:
			xmlSize.y *= 1.2f;
			break;
		case PLATE:
			xmlSize.y *= 0.4f;
			break;
		}

		return xmlSize;
	}

	// 0059aa90: ComputeProp<Part, PartInstance>::getValue 00599b70
	const Part& PartInstance::getPart() const
	{
		const Part& part = PersistentPart.getValueRef();
		part.coordinateFrame = primitive.getCoordinateFrame();
		return part;
	}

	// 00599f80: Primitive myOwner +0xa4 is the IMoving base at PartInstance +0x1c0
	const RBX::PartInstance* PartInstance::fromPrimitiveConst(const Primitive* p)
	{
		if (p)
			return static_cast<const PartInstance*>(p->getOwner());
		else
			return NULL;
	}

	// 0059a040: __RTDynamicCast, then the recursion over Instance::numChildren 0048ae20
	bool PartInstance::getLocked(Instance* instance)
	{
		PartInstance* thisPart = dynamic_cast<PartInstance*>(instance);

		if (thisPart)
		{
			return thisPart->locked;
		}
		else
		{
			for (size_t i = 0; i < instance->numChildren(); i++)
			{
				if (getLocked(instance->getChild(i)))
					return true;
			}
			return false;
		}
	}

	// 0059ab80: PVInstance::onParentControllerChanged 00608d10, Primitive::setController 005e85e0
	void PartInstance::onParentControllerChanged()
	{
		PVInstance::onParentControllerChanged();
		PersistentPart.setDirty();
		primitive.setController(getTopPVController());
	}

	// 0059b4d0: Notifier<PartInstance, CanAggregateChanged>::raise 0059b220, IRenderable::shouldRenderSetDirty 005dd540
	void PartInstance::onCanAggregateChanged(bool canAggregate)
	{
		Notifier<PartInstance, CanAggregateChanged>::raise(canAggregate);
		shouldRenderSetDirty();
	}

	// 0059aae0
	void PartInstance::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		World* world = Workspace::getWorldIfInWorkspace(this);
		if (world != myWorld)
		{
			if (myWorld)
			{
				setMovingManager(NULL);
				myWorld->removePrimitive(&primitive);
			}

			myWorld = world;

			if (world)
			{
				world->insertPrimitive(&primitive);
				setMovingManager(Workspace::getMyWorkspaceFast(this));
				primitive.setController(getTopPVController());
			}
		}
	}

	// 00598c60: `jmp PVInstance::onChildAdded` 00608a60
	void PartInstance::onChildAdded(Instance* child)
	{
		PVInstance::onChildAdded(child);
	}

	// 0059abb0: Draw::selectionBox 00677030
	void PartInstance::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		Draw::selectionBox(getPart(), adorn, selectState);
	}

	// 0059abe0: HitTest::hitTest 00677380
	bool PartInstance::hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint)
	{
		const G3D::CoordinateFrame& cframe = primitive.getCoordinateFrame();
		G3D::Ray rayInPartCoords = cframe.toObjectSpace(worldRay);
		G3D::Vector3 hitPointInPartCoords;

		if (HitTest::hitTest(getPart(), rayInPartCoords, hitPointInPartCoords, 1.0f))
		{
			const G3D::CoordinateFrame& cframe = primitive.getCoordinateFrame();
			worldHitPoint = cframe.pointToWorldSpace(hitPointInPartCoords);
			return true;
		}
		else
		{
			return false;
		}
	}

	// 0059aa40: SignalDesc::findSignalInstance 0056b620 on event_Touched 00976164
	bool PartInstance::reportTouches() const
	{
		return !event_Touched.empty(this);
	}

	double Workspace::getUnknown0x410() const
	{
		return unknown0x410;
	}
	// 005a0100
	double Workspace::getUnknown0x418() const
	{
		return unknown0x418;
	}
	// 005a0110
	double Workspace::getUnknown0x420() const
	{
		return unknown0x420;
	}
	// 005a0120
	double Workspace::getUnknownSum() const
	{
		return unknown0x420 + unknown0x418 + unknown0x410;
	}
}

// 0048ad70: ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>, a 5-byte jump to 0048a4c0. The functions that pass this thunk to call_once then declare the class name "SpawnerService", the name of RBX::SpawnerService

// 004ac320: forwarding thunk generated from its proven jump target

// INFERRED: sSnap is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX { const char sSnap[] = "Snap"; }

// 005c0be0 ?create@Creator@?$FactoryProduct@VClickDetector@RBX@@VInstance@2@$1?sClickDetector@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObje: explicit template instantiation

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>();
template void RBX::Name::callDoDeclare<RBX::sSnap>();
template class RBX::Reflection::BoundFuncDesc<class RBX::ChangeHistoryService,struct RBX::Reflection::Tuple __cdecl(void),0>;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ClickDetector, RBX::Instance, RBX::sClickDetector>::Creator::create() const;

namespace RBX
{
static inline const G3D::Vector3& partSizeXml(const Primitive& primitive) { return primitive.getGeometry()->getGridSize(); } // dnr: internal-linkage helpers = the inline getters; a referenced inline member is emitted select-any and dups V8datamodelMiscN
static inline const G3D::CoordinateFrame& partCoordinateFrame(const Primitive& primitive) { return primitive.getCoordinateFrame(); }
bool PartInstance::resize(NormalId normal,int amount) {
 if(amount==0)return false;
 G3D::Vector3 oldSize=partSizeXml(primitive);
 const G3D::CoordinateFrame& current=partCoordinateFrame(primitive);
 G3D::CoordinateFrame oldFrame=current;
 G3D::Vector3 ui;
 G3D::Vector3 delta;
 float sign=normal<3?1.0f:-1.0f;
 if(partType==Part::BLOCK_PART)delta[normal%3]=static_cast<float>(amount);
 else delta=G3D::Vector3(static_cast<float>(amount),static_cast<float>(amount),static_cast<float>(amount));
 ui=oldSize; switch(formFactor) {case BRICK:ui.y*=5.0f/6.0f;break;case PLATE:ui.y*=2.5f;break;}
 G3D::Vector3 newUiSize=ui+delta;
 G3D::Vector3 convertedSize=uiToXmlSize(newUiSize);
 G3D::Vector3 t;
 {G3D::Vector3 xmlDelta=convertedSize-oldSize; t=oldFrame.vectorToWorldSpace(xmlDelta)*0.5f*sign; t+=oldFrame.translation;}
 G3D::CoordinateFrame desired(oldFrame.rotation,t);
 setCoordinateFrame(desired);
 {G3D::Vector3 finalSize=uiToXmlSize(newUiSize); setPartSizeXml(finalSize);}
 safeMove(); // 0059e33e calls 0059b4f0 ?safeMove@PartInstance@RBX@@AAEXXZ (not join 00598c90)
 if(Math::fuzzyEq(partCoordinateFrame(primitive),desired,0.00001f,0.00001f))return true;
 setCoordinateFrame(oldFrame); setPartSizeXml(oldSize); return false;
}
}

template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)(),
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)(),
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,RBX::worker_thread::work_result (*)(std::string),boost::_bi::list1<boost::_bi::value<std::string > > > F;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
	F,
	boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,RBX::worker_thread::work_result (*)(std::string,int),boost::_bi::list2<boost::_bi::value<std::string >,boost::_bi::value<int> > > PingF;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
	PingF,
	boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<PingF>::value)>::value), int>::type);

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>;
template void RBX::Name::callDoDeclare<RBX::sLegacyHopperService>();

#pragma float_control(precise, off)

#undef _RELEASEASSERT

namespace RBX {
Surface* PartInstance::getSurface(const G3D::Ray& source, int& faceIndex)
{
    const G3D::CoordinateFrame& frame = primitive.getCoordinateFrame();
    G3D::Ray ray = frame.toObjectSpace(source);
    const G3D::Vector3& size = primitive.getGridSize();
    float x = size.x * 0.5f;
    float y = size.y * 0.5f;
    float z = size.z * 0.5f;
    Extents bounds(G3D::Vector3(-x, -y, -z), G3D::Vector3(x, y, z));
    const G3D::Vector3& low = bounds.min();
    const G3D::Vector3& high = bounds.max();
    G3D::Vector3 point(0.0f, 0.0f, 0.0f);
    G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
        ray.origin, ray.direction, G3D::AABox(low, high), point);
    for (int i = 0; i < 3; ++i) {
        if (point[i] == high[i]) {
            faceIndex = i;
            return &surfaces[static_cast<NormalId>(i)];
        }
        if (point[i] == low[i]) {
            faceIndex = i + 3;
            return &surfaces[static_cast<NormalId>(i + 3)];
        }
    }
    return NULL;
}
}

#undef _RELEASEASSERT

namespace RBX {
bool PartInstance::lockedInPlace() const
{
    bool above = false, below = false;
    const Primitive* p = &primitive;
    Joint* joint = p->getFirstJoint();
    while (joint) {
        Edge* edge = joint;
        int type;
        if ((edge->getEdgeType() == Edge::JOINT &&
             ((type = joint->getJointType()) == Joint::WELD_JOINT || type == Joint::SNAP_JOINT)) ||
            (edge->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT)) {
            NormalId normal = p == edge->getPrimitive(0)
                ? Matrix3ToNormalId(joint->getJointCoord(0).rotation)
                : normalIdOpposite(Matrix3ToNormalId(joint->getJointCoord(1).rotation));
            if (normal == NORM_Y) above = true;
            else if (normal == NORM_Y_NEG) below = true;
        }
        joint = p->getNextJoint(joint);
    }
    return above && below;
}
}

// PartInstance::setName 00598c20 split out of AppUnit598PartInstance.cpp: its Primitive::setUnknown0x14 declaration comes from the scratch header
#undef _RELEASEASSERT

// INFERRED: the shared native util/SurfaceType.h currently stops at GLUE = 4 (proposal sent to its owner: add
// computeSurfacesNeedAdorn 00599640 (cmp eax, 6 / 8 / 7 for ROTATE / ROTATE_P / ROTATE_V) and WorldJointRotate 00645e40.
// Unit-local stand-ins at global scope: once RBX::ROTATE.. exist, lookup inside namespace RBX

namespace RBX
{
	// 00598c20
	void PartInstance::setName(const std::string& name)
	{
		Instance::setName(name);
		if (name == "Torso")
			primitive.setUnknown0x14(5);
		else
			primitive.setUnknown0x14(1);
	}
}
