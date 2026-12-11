// 2008-06 native RBX::Feature, RBX::Hole, RBX::MotorFeature and RBX::VelocityMotor (inactive); evidence in
// native-headers/v8datamodel/Feature.h. Verified by tests/record_native_feature.py.
// VelocityMotor::setHole 0060c400 uses the 2008 SignalDesc::connect(source, slot, int group) of reflection/signal.h;
// VelocityMotor::onAncestorChanged 0060a0f0 uses JointInstance::onAncestorChanged 005e3a80 (native JointInstance.h),
// Workspace::getWorldIfInWorkspace 005a3390 and the inline IPipelined::getWorld with the 2008 KERNEL_STAGE 7 (opt-in
// kernel-stages IStage.h on the flags line). The VelocityMotor bodies that read MotorJoint fields use the 2008
// MotorJoint of v8world/Joints2008.h (NATIVE_MOTOR_JOINT_DONOR_BASE: declared over the donor Joint that native
// JointInstance.h reaches; no polarity, so currentAngle +0x8c / maxVelocity +0x90 / desiredAngle +0x94 as 005e2900,
// 0060a240, 0060a250, 0060c580, 0060c5c0 and 0060c600 read them).
// Unit profile: document-swap flags plus /fp:fast (float setters 0060c580..0060c600), /I{headers}/kernel-stages and /U_RELEASEASSERT
// (rbx_static_cast without the debug dynamic_cast, so IPipelined::getWorld inlines in 0060a0f0), and
// /I{headers}/part-embedded (the 2008 PartInstance embeds its Primitive at +0x228: setPart 0060a020 takes
// `lea edi, [eax + 0x228]` for part->getPrimitive()).
#include "v8datamodel/Feature.h"
#include "v8datamodel/PartInstance.h"

// The 2008 MotorJoint (no polarity: currentAngle +0x8c, maxVelocity +0x90, desiredAngle +0x94, read by 0060a240 /
// 0060a250 / 0060c580 / 0060c5c0 / 0060c600) over the donor Joint that JointInstance.h reaches.
#define NATIVE_MOTOR_JOINT_DONOR_BASE
#include "v8world/Joints2008.h"
#include "reflection/enumconverter.h"
#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include <boost/bind.hpp>
#include "v8datamodel/Workspace.h"   // Workspace::getWorldIfInWorkspace 005a3390 (onAncestorChanged 0060a0f0)
#include "util/NormalId.h"           // objectToUvw / uvwToObject / intToNormalId / normalIdToMatrix3 (00609da0)
#include "util/Math.h"               // Math::vector3Abs 005de630, Math::sign (00609da0)

namespace RBX
{
	const char sFeature[] = "Feature";           // 00842998 (doDeclare<sFeature> 00609c60)
	const char sHole[] = "Hole";                 // 008429a0 (doDeclare<sHole> 0057d6e0)
	const char sMotorFeature[] = "MotorFeature"; // 008429a8 (doDeclare<sMotorFeature> 0057d670)
	const char sVelocityMotor[] = "VelocityMotor"; // 008429b8 (doDeclare<sVelocityMotor> 0057d750)

	// Template members the shared headers only declare (same definitions as Team.cpp / ServiceChangeHistory.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// DescribedCreatable(Arg0Type) (VelocityMotor instance 0060bab0) is defined inline in reflection/reflection.h.

	// Dynamic initializers 007f7ac0, 007f7b00, 007f7b40, 007f7b80 (before the Feature ones; Functionality 5).
	static Reflection::RefPropDescriptor<VelocityMotor, Hole> prop_Hole("Hole", "Data", &VelocityMotor::getHole, &VelocityMotor::setHole, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_MaxVelocity("MaxVelocity", "Data", &VelocityMotor::getMaxVelocity, &VelocityMotor::setMaxVelocity, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_DesiredAngle("DesiredAngle", "Data", &VelocityMotor::getDesiredAngle, &VelocityMotor::setDesiredAngle, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<VelocityMotor, float> prop_CurrentAngle("CurrentAngle", "Data", &VelocityMotor::getCurrentAngle, &VelocityMotor::setCurrentAngle, Reflection::PropertyDescriptor::STANDARD);

	Reflection::EnumDesc<Feature::TopBottom>::EnumDesc()   // 0060b1d0
		: EnumDescriptor("TopBottom", typeid(Feature::TopBottom))
	{
		addPair(Feature::TOP, "Top");
		addPair(Feature::CENTER_TB, "Center");
		addPair(Feature::BOTTOM, "Bottom");
	}

	Reflection::EnumDesc<Feature::LeftRight>::EnumDesc()   // 0060b350
		: EnumDescriptor("LeftRight", typeid(Feature::LeftRight))
	{
		addPair(Feature::LEFT, "Left");
		addPair(Feature::CENTER_LR, "Center");
		addPair(Feature::RIGHT, "Right");
	}

	Reflection::EnumDesc<Feature::InOut>::EnumDesc()       // 0060b4d0
		: EnumDescriptor("InOut", typeid(Feature::InOut))
	{
		addPair(Feature::EDGE, "Edge");
		addPair(Feature::INSET, "Inset");
		addPair(Feature::CENTER_IO, "Center");
	}

	// Dynamic initializers 007f7bc0, 007f7c00, 007f7c40, 007f7c80 (in this order; Functionality 5 = STANDARD).
	// The EnumPropDescriptor constructors they call (0060bd80, 0060c040, 0060c180, 0060c260) follow the 2008
	// reflection.h shape (call_once singleton, EnumDesc member at +0x20), not the shared native header.
	static Reflection::EnumPropDescriptor<Feature, NormalId> prop_FaceId("FaceId", "Data", &Feature::getFaceId, &Feature::setFaceId, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::TopBottom> prop_TopBottom("TopBottom", "Data", &Feature::getTopBottom, &Feature::setTopBottom, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::LeftRight> prop_LeftRight("LeftRight", "Data", &Feature::getLeftRight, &Feature::setLeftRight, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<Feature, Feature::InOut> prop_InOut("InOut", "Data", &Feature::getInOut, &Feature::setInOut, Reflection::PropertyDescriptor::STANDARD);

	Feature::Feature()
		: faceId(NORM_X),
		  topBottom(CENTER_TB),
		  leftRight(CENTER_LR),
		  inOut(CENTER_IO)
	{
		setName("Feature");
	}

	Feature::~Feature()
	{
	}

	// 0060a490: not exact (same instructions, the original allocates ecx/edx/eax for the temporaries).
	// Parked (hard-leftover batch 8, 2026-11-13). Rejected variants, each recompiled and diffed against 0060a490:
	//   1. c = part->getCoordinateFrame() * computeLocalCoordinateFrame(); -- worse: eax reused for the call
	//      result as the operator* argument (no re-lea of the temporary).
	//   2. const G3D::CoordinateFrame& local = computeLocalCoordinateFrame(); -- identical to this body
	//      (lea eax / lea ecx / lea edx; the original uses lea ecx / lea edx / lea eax).
	//   3. if (PartInstance* part = dynamic_cast<PartInstance*>(getParent())) -- identical to this body.
	//   Remaining difference is register naming only; no further source-shape evidence.
	// Batch 36 rejected: 4. const PartInstance* part = dynamic_cast<const PartInstance*>(getParent()) -- identical to
	//   this body (lea eax first). 5. early `if (!part) return false;` -- worse (the je becomes jne, first divergence
	//   moves up to 0060a4b8).
	bool Feature::getRenderCoord(G3D::CoordinateFrame& c) const
	{
		PartInstance* part = dynamic_cast<PartInstance*>(getParent());
		if (part)
		{
			G3D::CoordinateFrame local = computeLocalCoordinateFrame();
			c = part->getCoordinateFrame() * local;
			return true;
		}
		return false;
	}

	// 00609da0: __RTDynamicCast of the parent (+0x104) to PartInstance, else the default CoordinateFrame 004782d0; the
	// embedded Primitive's geometry (PartInstance +0x2c4 = Primitive +0x228 + geometry +0x9c) grid size * 0.5f (inline
	// Primitive::getExtentsLocal), objectToUvw 005ec450, Math::vector3Abs 005de630, the leftRight +0x148 / topBottom
	// +0x144 / inOut +0x14c switches, uvwToObject 005ec330, Extents::faceCenter 0060f7b0, the virtual
	// getCoordOrientation (slot 16, +0x40), intToNormalId 005ec170 ((faceId + 3) % 6), normalIdToMatrix3 005ec800 and
	// Matrix3::operator= 00513220 into the return slot. Donor tools/rbxgs v8datamodel/Feature.cpp.
	// NEAR MISS: 627 B against 625; only the x87 scheduling of the INSET case (00609f11..00609f5e: the sign * max
	// products and the order of the two std::max temporaries in the uv.y line) differs. Batch 27 rejected: an explicit
	// native-flags line without /fp:fast (631 B, and loses 004766a0 / 00476700 / 00485360 / 0060a020 / 0060a0f0 /
	// 0060c600 elsewhere in the unit). Batch 28 rejected: the openrbx spelling std::max(fabs(uv.x) - 1.0f, 0.0f) (633 B,
	// worse: the max operands swap and the uv.x spills move). Batch 36 rejected: the products written
	// std::max(...) * Math::sign(uv) (641 B, worse). PARKED. FeatureRecovery.cpp holds a 630 B donor-header copy (not this unit's owner).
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
				uv.x = Math::sign(uv.x) * std::max(0.0f, std::abs(uv.x) - 1.0f);
				uv.y = Math::sign(uv.y) * std::max(0.0f, std::abs(uv.y) - 1.0f);
				break;

			case CENTER_IO:
				uv.x = 0.0f;
				uv.y = 0.0f;
				break;
		}

		G3D::Vector3 uvInObject = RBX::uvwToObject(uv, faceId);
		G3D::Vector3 ptInObject = extents.faceCenter(faceId) + uvInObject;

		NormalId face = getCoordOrientation() == Z_OUT
			? faceId
			: intToNormalId((faceId + NORM_X_NEG) % NORM_UNDEFINED);

		return G3D::CoordinateFrame(normalIdToMatrix3(face), ptInObject);
	}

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
		return (dynamic_cast<Hole*>(a) && dynamic_cast<MotorFeature*>(b))
			|| (dynamic_cast<Hole*>(b) && dynamic_cast<MotorFeature*>(a));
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

	// 0060bbb0: new MotorJoint (0x98 bytes, MotorJoint() 005e5bf0), DescribedCreatable(Joint*) 0060bab0, setName.
	VelocityMotor::VelocityMotor()
		: DescribedCreatable(new MotorJoint())
	{
		setName("VelocityMotor");
	}

	VelocityMotor::~VelocityMotor()
	{
	}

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

	// 0060a020: part->getPrimitive() is the embedded Primitive (+0x228, part-embedded profile).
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

	// 0060a0f0: JointInstance::onAncestorChanged 005e3a80, Workspace::getWorldIfInWorkspace 005a3390.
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

	// 0060c400: the 2008 SignalDesc::connect(source, slot, int group) (004a3340, group 10) of reflection/signal.h.
	void VelocityMotor::setHole(Hole* value)
	{
		if (value != getHole())
		{
			hole = shared_from(value);
			raisePropertyChanged(prop_Hole);

			setPart(1, getHole());

			if (getHole())
				holeAncestorChanged = event_ancestryChanged.connect(hole.get(), boost::bind(&VelocityMotor::onEvent_HoleAncestorChanged, this), 10);
			else
				holeAncestorChanged.disconnect();
		}
	}

	// 0060a240: maxVelocity +0x90.
	float VelocityMotor::getMaxVelocity() const
	{
		return motorJoint()->maxVelocity;
	}

	// 0060c580 (prop_MaxVelocity 0097be1c, paired with 0060a240 in its initializer 007f7b00). Same bytes as
	// Motor::setMaxVelocity 005e4fe0 apart from the property.
	void VelocityMotor::setMaxVelocity(float value)
	{
		if (value != motorJoint()->maxVelocity)
		{
			motorJoint()->maxVelocity = value;
			raisePropertyChanged(prop_MaxVelocity);
		}
	}

	// 0060a250: desiredAngle +0x94.
	float VelocityMotor::getDesiredAngle() const
	{
		return motorJoint()->desiredAngle;
	}

	// 0060c5c0 (prop_DesiredAngle 0097be9c, paired with getDesiredAngle 0060a250 in its initializer 007f7b40). The identity
	// registry still names 0060c5c0 setMaxVelocity and 0097be9c _prop_MaxVelocity: a closure from the donor layout, whose
	// maxVelocity sits at +0x94 behind `polarity`.
	void VelocityMotor::setDesiredAngle(float value)
	{
		if (value != motorJoint()->desiredAngle)
		{
			motorJoint()->desiredAngle = value;
			raisePropertyChanged(prop_DesiredAngle);
		}
	}

	// 005e2900 (currentAngle +0x8c; folded with an identical getter of the RotatePJoint unit).
	float VelocityMotor::getCurrentAngle() const
	{
		return motorJoint()->getCurrentAngle();
	}

	// 0060c600: compares currentAngle +0x8c, calls MotorJoint::setCurrentAngle 005e5da0.
	void VelocityMotor::setCurrentAngle(float value)
	{
		if (value != motorJoint()->getCurrentAngle())
		{
			motorJoint()->setCurrentAngle(value);
			raisePropertyChanged(prop_CurrentAngle);
		}
	}
}

// The slot VelocityMotor::setHole 0060c400 builds from boost::bind(&VelocityMotor::onEvent_HoleAncestorChanged, this)
// (0060b650) is also instantiated here explicitly, so this unit emits its boost::function manager / invoker rows
// (0060a300, 0060aac0, 0060abe0).
// 0060b650 slot ctor and its out-of-line function<void(shared_ptr<Instance>)>(F, int) 0060ac60 (functor stored at +8,
// `ret 0x14`) match only with the boost-function-pod-vtable profile on the flags line (batch 32; no other row changes).
typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::VelocityMotor>, boost::_bi::list1<boost::_bi::value<RBX::VelocityMotor*> > > VelocityMotorHoleBinder;
template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>)> >::slot(const VelocityMotorHoleBinder&);

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::TypedPropertyDescriptor<RBX::Hole *>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Feature::InOut>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Feature::LeftRight>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Feature::TopBottom>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::NormalId>;
template class boost::_bi::list1<boost::_bi::value<RBX::VelocityMotor *> >;
template class boost::_bi::storage1<boost::_bi::value<RBX::VelocityMotor *> >;
template class boost::_bi::value<RBX::VelocityMotor *>;
template class boost::_mfi::mf0<void,RBX::VelocityMotor>;
template class boost::shared_ptr<RBX::Hole>;
template class boost::shared_ptr<RBX::VelocityMotor>;
template class boost::shared_ptr<boost::signals::detail::slot_base::data_t>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Feature::InOut> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Feature::LeftRight> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Feature::TopBottom> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::NormalId> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::InOut> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::LeftRight> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::TopBottom> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::NormalId> > >;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::InOut,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::InOut> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::LeftRight,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::LeftRight> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::TopBottom,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::TopBottom> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::NormalId,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::NormalId> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::InOut,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::InOut> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::LeftRight,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::LeftRight> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::TopBottom,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::TopBottom> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::NormalId,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::NormalId> >,0> >;
template class std::_Vector_const_iterator<enum RBX::Feature::InOut,std::allocator<enum RBX::Feature::InOut> >;
template class std::_Vector_const_iterator<enum RBX::Feature::LeftRight,std::allocator<enum RBX::Feature::LeftRight> >;
template class std::_Vector_const_iterator<enum RBX::Feature::TopBottom,std::allocator<enum RBX::Feature::TopBottom> >;
template class std::_Vector_iterator<enum RBX::Feature::InOut,std::allocator<enum RBX::Feature::InOut> >;
template class std::_Vector_iterator<enum RBX::Feature::LeftRight,std::allocator<enum RBX::Feature::LeftRight> >;
template class std::_Vector_iterator<enum RBX::Feature::TopBottom,std::allocator<enum RBX::Feature::TopBottom> >;
template class std::_Vector_val<enum RBX::NormalId,std::allocator<enum RBX::NormalId> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::InOut,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::InOut> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::LeftRight,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::LeftRight> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::Feature::TopBottom,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::TopBottom> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::NormalId,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::NormalId> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::InOut> >;
template class std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::LeftRight> >;
template class std::allocator<std::pair<RBX::Name const * const,enum RBX::Feature::TopBottom> >;
template class std::map<RBX::Name const *,enum RBX::NormalId,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::NormalId> > >;
template class std::vector<enum RBX::Feature::InOut,std::allocator<enum RBX::Feature::InOut> >;
template class std::vector<enum RBX::Feature::LeftRight,std::allocator<enum RBX::Feature::LeftRight> >;
template class std::vector<enum RBX::Feature::TopBottom,std::allocator<enum RBX::Feature::TopBottom> >;
template class std::vector<enum RBX::NormalId,std::allocator<enum RBX::NormalId> >;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sVelocityMotor>();
template void RBX::Name::callDoDeclare<RBX::sFeature>();

namespace RBX
{
	// The base constructor call (0060c740), the vtable stores and the temporary
	// std::string("Hole") are all emitted by the compiler. Only setName is
	// written explicitly (0055af90).
	Hole::Hole()
	{
		setName("Hole");
	}
}

// 2008-06 native rows of the RBX template instances the CRobloxDoc translation unit (RobloxDoc.cpp, 0044f1a0..
// 00454000+ of the application range 00448000..00454000) emits, inactive. CRobloxDoc's own members are excluded
// (maintainer exclusion); only the RBX ServiceProvider / Creatable / FactoryProduct / Name instances are built here.
// Verified by tests/record_native_app_unit448_2008.py. Every header is a committed native header, read-only here.
//
//   * ServiceProvider::doGetClassIndex<C>() (91 B: `static size_t index = newIndex()`, newIndex 00572690) for
//     ChangeHistoryService 0044f360, RunService 0044f3c0, Soundscape::SoundService 0044f420 and Visit 0044f4a0, and
//     callDoGetClassIndex<C>() (5 B tail jumps) 00450850 / 00450860 / 00450870 / 00450880;
//   * Name::doDeclare<sVisit>() 0044f2f0 (`static const Name& n = declare("Visit", -1)`, literal 0094f6cc) and
//     callDoDeclare<sVisit>() 00450840;
//   * ServiceProvider::find<C>() const (320 B) 00452a00 / 00452b40 / 00452c80 / 00452dc0: getClassIndex<C>()
//     (call_once 00557330 on callDoGetClassIndex<C>), serviceArray (+0x190) resize 004124c0 / lookup, else
//     findServiceByClassName(C::className()) 00572a90 and the serviceArray store;
//   * ServiceProvider::create<C>() const (228 B) 00453000 / 004530f0 / 004531e0: find<C>(), else
//     Creatable<Instance>::create<C>() (004150d0 / 00405fa0 / 00440980), the serviceArray store and setParent(this)
//     0055a8f0;
//   * Creatable<Instance>::create<Visit>() 004528d0 (new 0x150 = sizeof(Visit) of v8datamodel/Visit.h, Visit()
//     005c5220, shared_ptr<Visit>(p, Deleter())), shared_ptr<Visit>(Visit*, Creatable<Instance>::Deleter) 00452820
//     (calls the shared_count instance 00452790 counted by creatable-shared-count) and
//     FactoryProduct<Visit, Instance, sVisit>::Creator::create() const 00452950 (slot 0 of the Creator vtable whose
//     RTTI is .?AVCreator@?$FactoryProduct@VVisit@RBX@@VInstance@2@$1?sVisit@2@3PADA@RBX@@).
// v8tree/Service.h, util/Object.h and util/Name.h declare these templates; the definitions below are the same ones
// native-classes/AppUnit48C_2008Services.cpp and AppUnit48C_2008Creators.cpp use.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "util/Object.h"

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className() { return RBX::Name::declare<Name>(); }

	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
	template Visit* ServiceProvider::find<Visit>() const;
	template RunService* ServiceProvider::find<RunService>() const;
	template Soundscape::SoundService* ServiceProvider::find<Soundscape::SoundService>() const;
	template ChangeHistoryService* ServiceProvider::create<ChangeHistoryService>() const;
	template RunService* ServiceProvider::create<RunService>() const;
	template Soundscape::SoundService* ServiceProvider::create<Soundscape::SoundService>() const;
}

template boost::shared_ptr<RBX::Visit> RBX::Creatable<RBX::Instance>::create<RBX::Visit>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::Creator::create() const;

// The CRobloxApp unit (RobloxApp.cpp, 00449460..0044ddcf) emits two more instances of the same families for
// GameSettings: boost::detail::shared_count(GameSettings*, Creatable<Instance>::Deleter) 0044a8c0 (131 B; stores the
// sp_counted_impl_pd<GameSettings*, Deleter> vtable 00816914; the shared_ptr<GameSettings> constructor 0044b850 that
// settings-items counts calls it) and FactoryProduct<GameSettings, GlobalSettings::Item, sGameSettings>::Creator::
// create() const 0044d560 (slot 0 of the Creator vtable 00816db4; calls create<GameSettings>() 0044bdc0, counted by
// settings-items).
template boost::detail::shared_count::shared_count(RBX::GameSettings*, RBX::Creatable<RBX::Instance>::Deleter);
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::GameSettings, RBX::GlobalSettings::Item, RBX::sGameSettings>::Creator::create() const;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::ChangeHistoryService>;
template class boost::shared_ptr<RBX::GameSettings>;
template class boost::shared_ptr<RBX::Soundscape::SoundService>;
template class boost::shared_ptr<RBX::Visit>;

// INFERRED: sub_00580040 (placeholder name for 00580040 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Instance.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00580040()
{
	return Creatable<Instance>::create<Hole>();
}

}

// 00580040 ?create@Creator@?$FactoryProduct@VMotorFeature@RBX@@VFeature@2@$1?sMotorFeature@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@: explicit template instantiation (template_instances.py, byte-proved standalone)

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature, RBX::sMotorFeature>::Creator::create() const;

#include "v8datamodel/Selection.h"
#include "v8datamodel/PVInstance.h"

namespace RBX {
template<> FilteredSelection<PVInstance>* ServiceProvider::create<FilteredSelection<PVInstance> >(const Instance* context) {
    while (context) {
        if (const ServiceProvider* service = dynamic_cast<const ServiceProvider*>(context))
            return service->create<FilteredSelection<PVInstance> >();
        context = context->getParent();
    }
    return NULL;
}
}

// 00580520 ?create@Creator@?$FactoryProduct@VVelocityMotor@RBX@@VJointInstance@2@$1?sVelocityMotor@2@3QBDB@RBX@@UBE?AV?$shared_ptr@: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::VelocityMotor, RBX::JointInstance, RBX::sVelocityMotor>::Creator::create() const;
