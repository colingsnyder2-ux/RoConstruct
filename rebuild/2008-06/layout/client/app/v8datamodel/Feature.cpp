// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Feature.h"
#include "v8datamodel/PartInstance.h"

#define NATIVE_MOTOR_JOINT_DONOR_BASE
#include "v8world/Joints2008.h"
#include "reflection/enumconverter.h"
#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include <boost/bind.hpp>
#include "v8datamodel/Workspace.h" // Workspace::getWorldIfInWorkspace 005a3390 (onAncestorChanged 0060a0f0)
#include "util/NormalId.h"         // objectToUvw / uvwToObject / intToNormalId / normalIdToMatrix3 (00609da0)
#include "util/Math.h"             // Math::vector3Abs 005de630, Math::sign (00609da0)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "util/Object.h"
#include "reflection/reflection.inl"
#include "v8tree/Service.inl"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "AuthoringSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"
#include "v8datamodel/JointInstance.h"

namespace RBX
{
	const char sFeature[] = "Feature";             // 00842998 (doDeclare<sFeature> 00609c60)
	const char sHole[] = "Hole";                   // 008429a0 (doDeclare<sHole> 0057d6e0)
	const char sMotorFeature[] = "MotorFeature";   // 008429a8 (doDeclare<sMotorFeature> 0057d670)
	const char sVelocityMotor[] = "VelocityMotor"; // 008429b8 (doDeclare<sVelocityMotor> 0057d750)

	static Reflection::RefPropDescriptor<VelocityMotor, Hole> prop_Hole(
	    "Hole", "Data", &VelocityMotor::getHole, &VelocityMotor::setHole, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_MaxVelocity("MaxVelocity", "Data",
	    &VelocityMotor::getMaxVelocity, &VelocityMotor::setMaxVelocity, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_DesiredAngle("DesiredAngle", "Data",
	    &VelocityMotor::getDesiredAngle, &VelocityMotor::setDesiredAngle, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_CurrentAngle("CurrentAngle", "Data",
	    &VelocityMotor::getCurrentAngle, &VelocityMotor::setCurrentAngle, Reflection::PropertyDescriptor::STANDARD);

	Reflection::EnumDesc<Feature::TopBottom>::EnumDesc() // 0060b1d0
	    : EnumDescriptor("TopBottom", typeid(Feature::TopBottom))
	{
		addPair(Feature::TOP, "Top");
		addPair(Feature::CENTER_TB, "Center");
		addPair(Feature::BOTTOM, "Bottom");
	}

	Reflection::EnumDesc<Feature::LeftRight>::EnumDesc() // 0060b350
	    : EnumDescriptor("LeftRight", typeid(Feature::LeftRight))
	{
		addPair(Feature::LEFT, "Left");
		addPair(Feature::CENTER_LR, "Center");
		addPair(Feature::RIGHT, "Right");
	}

	Reflection::EnumDesc<Feature::InOut>::EnumDesc() // 0060b4d0
	    : EnumDescriptor("InOut", typeid(Feature::InOut))
	{
		addPair(Feature::EDGE, "Edge");
		addPair(Feature::INSET, "Inset");
		addPair(Feature::CENTER_IO, "Center");
	}

	static Reflection::EnumPropDescriptor<Feature, NormalId> prop_FaceId(
	    "FaceId", "Data", &Feature::getFaceId, &Feature::setFaceId, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::TopBottom> prop_TopBottom(
	    "TopBottom", "Data", &Feature::getTopBottom, &Feature::setTopBottom, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::LeftRight> prop_LeftRight(
	    "LeftRight", "Data", &Feature::getLeftRight, &Feature::setLeftRight, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::InOut> prop_InOut(
	    "InOut", "Data", &Feature::getInOut, &Feature::setInOut, Reflection::PropertyDescriptor::STANDARD);

	Feature::Feature() : faceId(NORM_X), topBottom(CENTER_TB), leftRight(CENTER_LR), inOut(CENTER_IO)
	{
		setName("Feature");
	}

	Feature::~Feature() {}

	void Feature::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		G3D::CoordinateFrame worldCoord;
		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 0.3f, 0.6f, Draw::selectColor());
	}

	void Feature::setFaceId(NormalId value)
	{
		if (faceId != value)
		{
			faceId = value;
			raisePropertyChanged(prop_FaceId);
		}
	}

	void Feature::setTopBottom(TopBottom value)
	{
		if (topBottom != value)
		{
			topBottom = value;
			raisePropertyChanged(prop_TopBottom);
		}
	}

	void Feature::setLeftRight(LeftRight value)
	{
		if (leftRight != value)
		{
			leftRight = value;
			raisePropertyChanged(prop_LeftRight);
		}
	}

	void Feature::setInOut(InOut value)
	{
		if (inOut != value)
		{
			inOut = value;
			raisePropertyChanged(prop_InOut);
		}
	}

	Hole::Hole()
	{
		setName("Hole");
	}

	void Hole::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;
		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 0.2f, 0.3f, G3D::Color3::black());
	}

	MotorFeature::MotorFeature()
	{
		setName("MotorFeature");
	}

	void MotorFeature::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;
		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 1.0f, 0.3f, G3D::Color3::yellow());
	}

	bool MotorFeature::canJoin(Instance* a, Instance* b)
	{
		return (dynamic_cast<Hole*>(a) && dynamic_cast<MotorFeature*>(b)) ||
		       (dynamic_cast<Hole*>(b) && dynamic_cast<MotorFeature*>(a));
	}

	void MotorFeature::join(Instance* a, Instance* b)
	{
		if (canJoin(a, b))
		{
			Instance* hole = dynamic_cast<Hole*>(a) ? a : b;
			Instance* other = (hole == a) ? b : a;
			boost::shared_ptr<VelocityMotor> motor = Creatable<Instance>::create<VelocityMotor>();
			motor->setHole(static_cast<Hole*>(hole));
			motor->setParent(other);
		}
	}

	inline const MotorJoint* VelocityMotor::motorJoint() const
	{
		return static_cast<MotorJoint*>(joint);
	}

	inline MotorJoint* VelocityMotor::motorJoint()
	{
		return static_cast<MotorJoint*>(joint);
	}

	VelocityMotor::VelocityMotor() : DescribedCreatable(new MotorJoint())
	{
		setName("VelocityMotor");
	}

	VelocityMotor::~VelocityMotor() {}

	static Primitive* getParentPrimitive(Instance* instance)
	{
		if (instance)
		{
			PartInstance* part = dynamic_cast<PartInstance*>(instance->getParent());
			if (part)
				return part->getPrimitive();
		}
		return NULL;
	}

	void VelocityMotor::setPart(int i, Feature* feature)
	{
		Primitive* prim = getParentPrimitive(feature);

		G3D::CoordinateFrame c = feature ? feature->computeLocalCoordinateFrame() : G3D::CoordinateFrame();

		if (motorJoint()->getPrimitive(i) != prim)
		{
			motorJoint()->setPrimitive(i, prim);
			if (prim)
				motorJoint()->setJointCoord(i, c);
		}
	}

	void VelocityMotor::onAncestorChanged(const AncestorChanged& event)
	{
		JointInstance::onAncestorChanged(event);

		setPart(0, dynamic_cast<Feature*>(getParent()));

		World* oldWorld = motorJoint()->getWorld();
		World* wsWorld = Workspace::getWorldIfInWorkspace(this);

		if (oldWorld != wsWorld)
		{
			if (oldWorld)
			{
				oldWorld->removeJoint(motorJoint());
				setPart(0, NULL);
				setPart(1, NULL);
			}

			if (wsWorld)
				wsWorld->insertJoint(motorJoint());
		}
	}

	void VelocityMotor::onEvent_HoleAncestorChanged()
	{
		setPart(1, hole.get());
	}

	void VelocityMotor::setHole(Hole* value)
	{
		if (value != getHole())
		{
			hole = shared_from(value);
			raisePropertyChanged(prop_Hole);

			setPart(1, getHole());

			if (getHole())
				holeAncestorChanged = event_ancestryChanged.connect(
				    hole.get(), boost::bind(&VelocityMotor::onEvent_HoleAncestorChanged, this), 10);
			else
				holeAncestorChanged.disconnect();
		}
	}

	float VelocityMotor::getMaxVelocity() const
	{
		return motorJoint()->maxVelocity;
	}

	void VelocityMotor::setMaxVelocity(float value)
	{
		if (value != motorJoint()->maxVelocity)
		{
			motorJoint()->maxVelocity = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}

	float VelocityMotor::getDesiredAngle() const
	{
		return motorJoint()->desiredAngle;
	}

	void VelocityMotor::setDesiredAngle(float value)
	{
		if (value != motorJoint()->desiredAngle)
		{
			motorJoint()->desiredAngle = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}

	float VelocityMotor::getCurrentAngle() const
	{
		return motorJoint()->getCurrentAngle();
	}

	void VelocityMotor::setCurrentAngle(float value)
	{
		if (value != motorJoint()->getCurrentAngle())
		{
			motorJoint()->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}
}

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::VelocityMotor>,
    boost::_bi::list1<boost::_bi::value<RBX::VelocityMotor*> > >
    VelocityMotorHoleBinder;

namespace RBX
{
	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
	template Visit* ServiceProvider::find<Visit>() const;
	template RunService* ServiceProvider::find<RunService>() const;
	template Soundscape::SoundService* ServiceProvider::find<Soundscape::SoundService>() const;
	template ChangeHistoryService* ServiceProvider::create<ChangeHistoryService>() const;
	template RunService* ServiceProvider::create<RunService>() const;
	template Soundscape::SoundService* ServiceProvider::create<Soundscape::SoundService>() const;
}

template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>)> >::slot(const VelocityMotorHoleBinder&);
template class RBX::Reflection::TypedPropertyDescriptor<RBX::Hole*>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Feature::InOut>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Feature::LeftRight>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Feature::TopBottom>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::NormalId>;
template class boost::_bi::list1<boost::_bi::value<RBX::VelocityMotor*> >;
template class boost::_bi::storage1<boost::_bi::value<RBX::VelocityMotor*> >;
template class boost::_bi::value<RBX::VelocityMotor*>;
template class boost::_mfi::mf0<void, RBX::VelocityMotor>;
template class boost::shared_ptr<RBX::Hole>;
template class boost::shared_ptr<RBX::VelocityMotor>;
template class boost::shared_ptr<boost::signals::detail::slot_base::data_t>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Feature::InOut> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Feature::LeftRight> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Feature::TopBottom> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::NormalId> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::InOut> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::LeftRight> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::TopBottom> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::NormalId> > >;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::InOut, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::InOut> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::LeftRight, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::LeftRight> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::TopBottom, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::TopBottom> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::NormalId, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::NormalId> >, 0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::InOut, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::InOut> >, 0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::LeftRight, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::LeftRight> >, 0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::TopBottom, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::TopBottom> >, 0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const*, enum RBX::NormalId, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::NormalId> >, 0> >;
template class std::_Vector_const_iterator<enum RBX::Feature::InOut, std::allocator<enum RBX::Feature::InOut> >;
template class std::_Vector_const_iterator<enum RBX::Feature::LeftRight, std::allocator<enum RBX::Feature::LeftRight> >;
template class std::_Vector_const_iterator<enum RBX::Feature::TopBottom, std::allocator<enum RBX::Feature::TopBottom> >;
template class std::_Vector_iterator<enum RBX::Feature::InOut, std::allocator<enum RBX::Feature::InOut> >;
template class std::_Vector_iterator<enum RBX::Feature::LeftRight, std::allocator<enum RBX::Feature::LeftRight> >;
template class std::_Vector_iterator<enum RBX::Feature::TopBottom, std::allocator<enum RBX::Feature::TopBottom> >;
template class std::_Vector_val<enum RBX::NormalId, std::allocator<enum RBX::NormalId> >;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::InOut, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::InOut> >, 0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::LeftRight, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::LeftRight> >, 0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum RBX::Feature::TopBottom, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::TopBottom> >, 0> >::_Node*>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum RBX::NormalId,
    std::less<RBX::Name const*>, std::allocator<std::pair<RBX::Name const* const, enum RBX::NormalId> >, 0> >::_Node*>;
template class std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::InOut> >;
template class std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::LeftRight> >;
template class std::allocator<std::pair<RBX::Name const* const, enum RBX::Feature::TopBottom> >;
template class std::map<RBX::Name const*, enum RBX::NormalId, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::NormalId> > >;
template class std::vector<enum RBX::Feature::InOut, std::allocator<enum RBX::Feature::InOut> >;
template class std::vector<enum RBX::Feature::LeftRight, std::allocator<enum RBX::Feature::LeftRight> >;
template class std::vector<enum RBX::Feature::TopBottom, std::allocator<enum RBX::Feature::TopBottom> >;
template class std::vector<enum RBX::NormalId, std::allocator<enum RBX::NormalId> >;
template void RBX::Name::callDoDeclare<RBX::sVelocityMotor>();
template void RBX::Name::callDoDeclare<RBX::sFeature>();
template boost::shared_ptr<RBX::Visit> RBX::Creatable<RBX::Instance>::create<RBX::Visit>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::Creator::create()
    const;
template boost::detail::shared_count::shared_count(RBX::GameSettings*, RBX::Creatable<RBX::Instance>::Deleter);
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::GameSettings, RBX::GlobalSettings::Item,
    RBX::sGameSettings>::Creator::create() const;
template class boost::shared_ptr<RBX::ChangeHistoryService>;
template class boost::shared_ptr<RBX::GameSettings>;
template class boost::shared_ptr<RBX::Soundscape::SoundService>;
template class boost::shared_ptr<RBX::Visit>;

namespace
{
	inline float sign2016(float value)
	{
		return (value > 0.0f) ? 1.0f : (value < 0.0f ? -1.0f : 0.0f);
	}
}

namespace RBX
{
	G3D::CoordinateFrame Feature::computeLocalCoordinateFrame() const
	{
		PartInstance* part = dynamic_cast<PartInstance*>(getParent());

		if (!part)
			return G3D::CoordinateFrame();

		Extents extents = part->getPrimitive()->getExtentsLocal();

		G3D::Vector3 corner = extents.max();
		G3D::Vector3 uv = Math::vector3Abs(RBX::objectToUvw(corner, faceId));

		uv.z = 0.0f;

		switch (leftRight)
		{
		case LEFT:
			uv.x = -uv.x;
			break;

		case CENTER_LR:
			uv.x = 0.0f;
			break;
		}

		switch (topBottom)
		{
		case CENTER_TB:
			uv.y = 0.0f;
			break;

		case BOTTOM:
			uv.y = -uv.y;
			break;
		}

		switch (inOut)
		{
		case INSET:
			for (int i = 0; i < 2; ++i)
			{
				uv[i] = sign2016(uv[i]) * std::max(0.0f, static_cast<float>(fabs(uv[i]) - 1.0f));
			}
			break;

		case CENTER_IO:
			uv.x = 0.0f;
			uv.y = 0.0f;
			break;
		}

		G3D::Vector3 uvInObject = RBX::uvwToObject(uv, faceId);
		G3D::Vector3 ptInObject = extents.faceCenter(faceId) + uvInObject;

		RBX::NormalId face =
		    getCoordOrientation() == Z_OUT ? faceId : RBX::intToNormalId((faceId + NORM_X_NEG) % NORM_UNDEFINED);

		return G3D::CoordinateFrame(RBX::normalIdToMatrix3(face), ptInObject);
	}
}

extern "C" char g_00845f30[]; // INFERRED: unnamed global at 0x00845f30 in the original
extern "C" char g_00845f4c[]; // INFERRED: unnamed global at 0x00845f4c in the original
extern "C" char g_00845f54[]; // INFERRED: unnamed global at 0x00845f54 in the original
extern "C" char g_00845f60[]; // INFERRED: unnamed global at 0x00845f60 in the original
extern "C" char g_00845f78[]; // INFERRED: unnamed global at 0x00845f78 in the original
extern "C" char g_00845f84[]; // INFERRED: unnamed global at 0x00845f84 in the original
extern "C" char g_00845f94[]; // INFERRED: unnamed global at 0x00845f94 in the original
extern "C" char g_00845fa0[]; // INFERRED: unnamed global at 0x00845fa0 in the original
extern "C" char g_00845fb0[]; // INFERRED: unnamed global at 0x00845fb0 in the original
extern "C" char g_00845fc0[]; // INFERRED: unnamed global at 0x00845fc0 in the original
extern "C" char g_00845fd0[]; // INFERRED: unnamed global at 0x00845fd0 in the original
extern "C" char g_00845fe0[]; // INFERRED: unnamed global at 0x00845fe0 in the original
extern "C" char g_00845ff0[]; // INFERRED: unnamed global at 0x00845ff0 in the original
extern "C" char g_00846000[]; // INFERRED: unnamed global at 0x00846000 in the original
extern "C" char g_00846008[]; // INFERRED: unnamed global at 0x00846008 in the original
extern "C" char g_00846010[]; // INFERRED: unnamed global at 0x00846010 in the original
extern "C" char g_0084601c[]; // INFERRED: unnamed global at 0x0084601c in the original

extern "C" void __fastcall fn_0062b970(void* self, int unusedEdx)
{
	int* words = (int*)self;
	int* table = *(int**)&words[77];

	words[0] = ((int)&g_0084601c);
	words[4] = ((int)&g_00846010);
	words[5] = ((int)&g_00846008);
	words[8] = ((int)&g_00846000);
	words[9] = ((int)&g_00845ff0);
	words[17] = ((int)&g_00845fe0);
	words[25] = ((int)&g_00845fd0);
	words[33] = ((int)&g_00845fc0);
	words[41] = ((int)&g_00845fb0);
	words[49] = ((int)&g_00845fa0);
	words[76] = ((int)&g_00845f94);
	words[104] = ((int)&g_00845f84);
	words[112] = ((int)&g_00845f78);
	words[115] = ((int)&g_00845f60);

	*(int*)((char*)self + 0x134 + table[1]) = ((int)&g_00845f54);
	table = *(int**)&words[77];
	*(int*)((char*)self + 0x134 + table[2]) = ((int)&g_00845f4c);
	table = *(int**)&words[77];
	*(int*)((char*)self + 0x134 + table[3]) = ((int)&g_00845f30);

	table = *(int**)&words[77];
	int offset = table[1];
	*(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;

	table = *(int**)&words[77];
	offset = table[2];
	*(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;

	table = *(int**)&words[77];
	offset = table[3];
	*(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

	((RBX::PartInstance*)self)->RBX::PartInstance::~PartInstance();
}

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::NormalId>::EnumPropDescriptor(char const*,
    char const*, RBX::NormalId (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::NormalId),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::NormalId>::EnumPropDescriptor(char const*,
    char const*, RBX::NormalId (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::NormalId const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::NormalId>::EnumPropDescriptor(char const*,
    char const*, RBX::NormalId (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::NormalId),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::NormalId>::EnumPropDescriptor(char const*,
    char const*, RBX::NormalId (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::NormalId const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::TopBottom>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)() const,
    void (RBX::Feature::*)(RBX::Feature::TopBottom), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::TopBottom>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)() const,
    void (RBX::Feature::*)(RBX::Feature::TopBottom const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::TopBottom>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)(),
    void (RBX::Feature::*)(RBX::Feature::TopBottom), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::TopBottom>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)(),
    void (RBX::Feature::*)(RBX::Feature::TopBottom const&), RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::LeftRight>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)() const,
    void (RBX::Feature::*)(RBX::Feature::LeftRight), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::LeftRight>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)() const,
    void (RBX::Feature::*)(RBX::Feature::LeftRight const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::LeftRight>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)(),
    void (RBX::Feature::*)(RBX::Feature::LeftRight), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::LeftRight>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)(),
    void (RBX::Feature::*)(RBX::Feature::LeftRight const&), RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::InOut>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)() const,
    void (RBX::Feature::*)(RBX::Feature::InOut), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::InOut>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)() const,
    void (RBX::Feature::*)(RBX::Feature::InOut const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::InOut>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::Feature::InOut),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::InOut>::EnumPropDescriptor(
    char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)(),
    void (RBX::Feature::*)(RBX::Feature::InOut const&), RBX::Reflection::PropertyDescriptor::Functionality);

namespace M = RBX::Reflection::Metadata;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Classes, RBX::Instance, M::sClasses>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Properties, M::Members,
    M::sProperties>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Functions, M::Members, M::sFunctions>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Events, M::Members, M::sEvents>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item,
    sAuthoringSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Class, M::Item, M::sClass>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Member, M::Item, M::sMember>::Creator::create() const;

template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::NormalId>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::TopBottom>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::LeftRight>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature, enum RBX::Feature::InOut>;
template RBX::FactoryProduct<M::Events, M::Members, M::sEvents>::FactoryProduct();
template RBX::FactoryProduct<M::Class, M::Item, M::sClass>::FactoryProduct();
template RBX::FactoryProduct<M::Member, M::Item, M::sMember>::FactoryProduct();
template RBX::DescribedCreatable<M::Classes, RBX::Instance, M::sClasses>::DescribedCreatable();
template RBX::DescribedCreatable<M::Properties, M::Members, M::sProperties>::DescribedCreatable();
template RBX::DescribedCreatable<M::Functions, M::Members, M::sFunctions>::DescribedCreatable();
template RBX::DescribedCreatable<M::Events, M::Members, M::sEvents>::DescribedCreatable();
template RBX::DescribedCreatable<M::Class, M::Item, M::sClass>::DescribedCreatable();
template RBX::DescribedCreatable<M::Member, M::Item, M::sMember>::DescribedCreatable();
template const RBX::Name& RBX::FactoryProduct<M::Functions, M::Members, M::sFunctions>::getClassName() const;
template const RBX::Name& RBX::FactoryProduct<M::Events, M::Members, M::sEvents>::getClassName() const;
template const RBX::Name& RBX::FactoryProduct<M::Member, M::Item, M::sMember>::getClassName() const;
template boost::shared_ptr<M::Classes> RBX::Creatable<RBX::Instance>::create<M::Classes>();
template boost::shared_ptr<M::Properties> RBX::Creatable<RBX::Instance>::create<M::Properties>();
template boost::shared_ptr<M::Functions> RBX::Creatable<RBX::Instance>::create<M::Functions>();
template boost::shared_ptr<M::Events> RBX::Creatable<RBX::Instance>::create<M::Events>();
template boost::shared_ptr<M::Member> RBX::Creatable<RBX::Instance>::create<M::Member>();
template class boost::shared_ptr<AuthoringSettings>;
template class boost::shared_ptr<RBX::Object>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Class>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Classes>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Events>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Functions>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Member>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Properties>;
template void RBX::Name::callDoDeclare<RBX::sGlobalSettings>();
template void RBX::Name::callDoDeclare<RBX::sGlue>();

#pragma float_control(precise, on, push)
// ---- merged from FeatureGetRenderCoord.cpp ----
struct Matrix3
{
	float m[9];
};

struct Transform
{
	Matrix3 rotation;
	float x, y, z;

	const Transform& get() const;
};

struct Part
{
	Transform convert(const Transform& value);
};

extern char instanceType;
extern char partType;

extern "C" void* __cdecl runtimeCast(
    void* object, long displacement, void* sourceType, void* destinationType, int isReference);

struct Feature
{
	char padding[0x104];
	void* object;

	Transform localTransform();
};


bool RBX::Feature::getRenderCoord(G3D::CoordinateFrame& out) const
{
	Transform& result = reinterpret_cast<Transform&>(out);
	::Feature* self = (::Feature*)this;
	::Part* part = static_cast< ::Part*>(runtimeCast(self->object, 0, &instanceType, &partType, 0));

	if (part)
	{
		Transform local = self->localTransform();
		const Transform& value = part->convert(local).get();

		result.rotation = value.rotation;
		result.x = value.x;
		result.y = value.y;
		result.z = value.z;
		return true;
	}

	return false;
}

#pragma float_control(pop)
