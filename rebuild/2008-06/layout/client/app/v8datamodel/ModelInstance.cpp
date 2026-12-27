// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/ModelInstance.h"
#include "util/Sound.h"
#include "AppDraw/Draw.h"
#include "util/Object.inl"
#include "reflection/type.inl"
#include "tool/SurfaceTools.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ChangeHistoryService.h"

// 005a4af0
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int> > RBX::Creatable<RBX::Instance>::create<
    RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> > >(
    boost::function0<int, std::allocator<boost::function_base> >);

// 005a4bd0
template boost::shared_ptr<RBX::Stats::TypedStatsItem<unsigned int> > RBX::Creatable<RBX::Instance>::create<
    RBX::Stats::TypedStatsItem<unsigned int>, boost::function0<unsigned int, std::allocator<boost::function_base> > >(
    boost::function0<unsigned int, std::allocator<boost::function_base> >);

// 005a4cb0
template boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> > RBX::Creatable<RBX::Instance>::create<
    RBX::Stats::TypedStatsItem<G3D::Stopwatch>,
    boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> > >(
    boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> >);

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.

// INFERRED: scalar deleting destructor of a class derived from HUMAN::HumanoidState
// with two vtable pointers (offsets 0 and 4); operator delete is ??3@YAXPAX@Z.
// The base destructor takes only ecx (this), so it is declared with a single
// __fastcall parameter. This keeps the compiler from zeroing edx before the call.

template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalBackpackItem, RBX::Widget,
    RBX::sLocalBackpackItem>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalBackpack, RBX::RelativePanel,
    RBX::sLocalBackpack>::getCreator();

namespace RBX
{
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output); // 0060f340

	void ModelInstance::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		collectPrimitives(this, reinterpret_cast<std::vector<Primitive*>&>(primitives));
		if (Humanoid* humanoid = Humanoid::modelIsCharacter(this))
			static_cast<ICharacterSubject*>(humanoid)->getIgnorePrims(primitives);
	}

	// INFERRED: 00598cc0 is `mov eax,[ecx+2c8h]; fld [eax+8Ch]; ret` (reads a float through the pointer at this+0x2c8).
	void ModelInstance::getMass()
	{
		volatile float mass = *(const float*)(*(const char* const*)((const char*)this + 0x2c8) + 0x8c);
		(void)mass;
	}

	float ModelInstance::computeFlagHeight() const
	{
		float answer = 6.0f;

		if (primaryPart)
		{
			float primaryPartY = primaryPart->getExtentsWorld().max().y;
			answer = (getExtentsWorld().max().y - primaryPartY) + 6.0f;
		}

		return answer;
	}

	void ModelInstance::setFrontAndTop(const G3D::Vector3& lookVector)
	{
		if (primaryPart)
		{
			G3D::CoordinateFrame lookFrame;
			lookFrame.lookAt(lookVector);
			modelInPrimary = G3D::CoordinateFrame(
			    primaryPart->getCoordinateFrame().rotation.transpose() * lookFrame.rotation, G3D::Vector3::zero());
			LocalGridExtents.setDirty();
			WorldGridExtents.setDirty();
			FlagHeight.setDirty();
		}
	}

	// INFERRED: no class header excerpt was provided, so the include path above is a guess.
	// The target is the compiler-generated adjustor{16} thunk (this -= 16; jmp to the
	// vector deleting destructor) for the secondary-base vtable slot of
	// ModelInstance. The compiler emits it when ModelInstance's virtual destructor
	// is defined, so the destructor definition below is what produces the thunk.

	namespace Stats
	{
		template<>
		Item* Item::createChildItem<int>(const char* name, boost::function0<int> f)
		{
			boost::shared_ptr<Instance> item =
			    Creatable<Instance>::create<TypedStatsItem<int>, boost::function0<int> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}
	}

	namespace Soundscape
	{
		Reflection::PropDescriptor<SoundChannel, bool> loopedProperty("Looped", "Behavior", &SoundChannel::getLooped,
		    &SoundChannel::setLooped, Reflection::PropertyDescriptor::STANDARD);
	}

// ConvexHull2<float>::SortedVertex::operator!=
// stdext::unchecked_copy<Vertex*,Vertex*>

// INFERRED: no headers were provided, so Wml::MTVertex and Wml::UnorderedSet are
// declared locally. The mangled name of GetQuantity should match the callee name
// given in the disassembly.

	extern char sModel[];
}

template class RBX::ComputeProp<RBX::Extents, RBX::ModelInstance>;

static bool physicalCharacterHacked = false;

namespace RBX
{
	char sModel[] = "Model";

	// Template members the shared headers only declare (same definitions as Feature.cpp / Hopper.cpp).

	// DescribedCreatable(Arg0Type) 00585520 is defined inline by reflection/reflection.h (an out-of-line copy here is C2995).

	// PropDescriptor ctor 00585170 (getModelInPrimary 005834b0 / setModelInPrimary 005834c0 out of line),
	// RefPropDescriptor ctor 00585240 (primaryPartProp is the raisePropertyChanged argument of setPrimaryPart).
	Reflection::PropDescriptor<ModelInstance, G3D::CoordinateFrame> desc_ModelInPrimary("ModelInPrimary", "Data",
	    &ModelInstance::getModelInPrimary, &ModelInstance::setModelInPrimary,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::RefPropDescriptor<ModelInstance, PartInstance> primaryPartProp("PrimaryPart", "Data",
	    &ModelInstance::getPrimaryPartInternal, &ModelInstance::setPrimaryPart,
	    Reflection::PropertyDescriptor::STANDARD);
	// BoundFuncDesc<void()> ctor 00585890 / execute 00585910; BoundFuncDesc<void(Vector3)> ctor 00585980 / execute 00585a30.
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_breakJoints(
	    &ModelInstance::breakJoints, "BreakJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_makeJoints(
	    &ModelInstance::makeJoints, "MakeJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunctionOld(
	    &PVInstance::moveToPoint, "move", "location", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunction(
	    &PVInstance::moveToPoint, "MoveTo", "location", Reflection::FunctionDescriptor::AnyCaller);

	bool ModelInstance::showModelCoord = false;

#pragma warning(push)
#pragma warning(disable : 4355) // 'this' : used in base member initializer list

	ModelInstance::ModelInstance() // 00585630 (counted by model-vector-lifetime-trial.json)
	    : Base("Model"),
	      modelInPrimary(),
	      primaryPart(NULL),
	      FlagHeight(this, &ModelInstance::computeFlagHeight),
	      LocalGridExtents(this, &ModelInstance::computeLocalGridExtents),
	      WorldGridExtents(this, &ModelInstance::computeWorldGridExtents)
	{
		if (!physicalCharacterHacked)
		{
			const Name& name = Name::declare("PhysicalCharacter", -1);
			AbstractFactoryProduct<Instance>::getCreators()[&name] = &getCreator();
			physicalCharacterHacked = true;
		}
	}

#pragma warning(pop)

	ModelInstance::~ModelInstance() // 00584790 (counted by model-vector-lifetime-trial.json)
	{
	}

	void ModelInstance::dirtyAll() const
	{
		LocalGridExtents.setDirty();
		WorldGridExtents.setDirty();
		FlagHeight.setDirty();
	}

	// 00583860
	const Extents& Extents::zero()
	{
		static Extents e(G3D::Vector3::zero(), G3D::Vector3::zero());
		return e;
	}

	const Extents& Extents::negativeInfiniteExtents()
	{
		static Extents e;
		return e;
	}

	void ModelInstance::onExtentsChanged() const // 00583a20
	{
		dirtyAll();
		PVInstance::onExtentsChanged();
	}

	void ModelInstance::onDescendentAdded(Instance* instance) // 00584620
	{
		PVInstance::onDescendentAdded(instance);
		dirtyAll();

		if (instance == candidatePrimaryPart.get())
		{
			candidatePrimaryPart.reset();
			updatePrimaryPart(static_cast<PartInstance*>(instance));
		}

		shouldRenderSetDirty();
	}

	void ModelInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance) // 00584670
	{
		if (primaryPart == instance.get())
			primaryPart = NULL;

		if (candidatePrimaryPart == instance)
			candidatePrimaryPart.reset();

		dirtyAll();
		shouldRenderSetDirty();
		PVInstance::onDescendentRemoving(instance);
	}

	// 00585050 / 00584fc0: vtable slots 7 / 8 of 00830dc4 (dynamic_cast to IModelModifier 00936908, modifiers +0x1ec,
	// push_back 004213a0 / erase 00459830).
	void ModelInstance::onChildAdded(Instance* child) // 00585050
	{
		if (IModelModifier* modifier = dynamic_cast<IModelModifier*>(child))
			modifiers.push_back(modifier);
	}

	void ModelInstance::onChildRemoving(Instance* child) // 00584fc0
	{
		if (IModelModifier* modifier = dynamic_cast<IModelModifier*>(child))
			modifiers.erase(std::find(modifiers.begin(), modifiers.end(), modifier));
	}

	const Primitive* ModelInstance::getBiggestPrimitive() const
	{
		const PartInstance* primaryPart = getPrimaryPartConst();
		if (primaryPart)
			return primaryPart->getPrimitive();

		return NULL;
	}

	void ModelInstance::updatePrimaryPart(PartInstance* set) const // 00583a40
	{
		if (primaryPart == set)
		{
		}
		else if (set)
		{
			if (primaryPart)
			{
				G3D::Matrix3 oldMe = getLocation().rotation;
				modelInPrimary = G3D::CoordinateFrame(
				    primaryPart->getCoordinateFrame().rotation.transpose() * oldMe, G3D::Vector3::zero());
				primaryPart = set;
			}
			else
			{
				modelInPrimary = G3D::CoordinateFrame();
				primaryPart = set;
			}
		}
		else
		{
			modelInPrimary = G3D::CoordinateFrame();
			primaryPart = NULL;
		}
	}

	// inline (tail-recursive) Instance::isDescendentOf (set->parent compared with this as `cmp ebp, ecx`, parent NULL
	// test, then the out-of-line 00422ae0), reproduced by the file-local helper below.
	// then the out-of-line recursion 00422ae0); core v8tree/Instance.h declares it out of line only.
	static inline bool isDescendentOfInline(const Instance* instance, const Instance* ancestor)
	{
		const Instance* thisParent = instance->getParent();
		if (ancestor == thisParent)
			return true;
		if (thisParent == NULL)
			return false;
		return thisParent->isDescendentOf(ancestor);
	}

	void ModelInstance::setPrimaryPart(PartInstance* set)
	{
		if (!set || isDescendentOfInline(set, this))
		{
			candidatePrimaryPart.reset();
			updatePrimaryPart(set);
		}
		else
		{
			candidatePrimaryPart = shared_from(set);

			if (primaryPart)
			{
				modelInPrimary = G3D::CoordinateFrame();
				primaryPart = NULL;
			}
		}

		raisePropertyChanged(primaryPartProp);
	}

	static void makeJ(Instance* instance) // 00584b30
	{
		PartInstance* partInstance = dynamic_cast<PartInstance*>(instance);
		if (partInstance)
		{
			partInstance->join();
		}
		else
		{
			ModelInstance* modelInstance = dynamic_cast<ModelInstance*>(instance);
			if (modelInstance)
				modelInstance->for_eachChild(makeJ);
		}
	}

	void ModelInstance::makeJoints() // 00584b90
	{
		for_eachChild(makeJ);
	}

	static void breakJ(Instance* instance) // 00584ba0
	{
		PartInstance* partInstance = dynamic_cast<PartInstance*>(instance);
		if (partInstance)
		{
			partInstance->destroyJoints();
		}
		else
		{
			ModelInstance* modelInstance = dynamic_cast<ModelInstance*>(instance);
			if (modelInstance)
				modelInstance->for_eachChild(breakJ);
		}
	}

	void ModelInstance::breakJoints() // 00584c00
	{
		for_eachChild(breakJ);
	}

	// INFERRED: Extents::areaXZ is inline in the 2008 header (no out-of-line copy; 00584192..0058419d computes
	// the x extent then the z extent in place). The read-only util/Extents.h only declares it, so this unit gives the
	// declared member that inline body (same pattern as the unit-local Property copy constructor of
	// AppUnit460_2008MarshaledEventData.cpp); proposal: make it inline in util/Extents.h.
	inline float Extents::areaXZ() const
	{
		// Rejected: (high.x - low.x) * (high.z - low.z) and the swapped product (both load the z extent first).
		G3D::Vector3 size = high - low;
		return size.x * size.z;
	}

	// 00584100
	PartInstance* ModelInstance::getPrimaryPartInternal() const
	{
		if (primaryPart)
			return primaryPart;

		float biggest = -1.0f;
		PartInstance* biggestPart = NULL;
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const Instance* child = getChild(i);
			const PVInstance* pvChild = dynamic_cast<const PVInstance*>(child);
			if (pvChild)
			{
				const Primitive* primitive = pvChild->getBiggestPrimitive();
				if (primitive)
				{
					PartInstance* part = PartInstance::fromPrimitive(const_cast<Primitive*>(primitive));
					float area = part->getExtentsWorld().areaXZ();
					if (area > biggest)
					{
						biggest = area;
						biggestPart = part;
					}
				}
			}
		}

		updatePrimaryPart(biggestPart);
		return biggestPart;
	}

	// tool/DragUtilities.h has no 2008 declaration of it.
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output); // 0060f340

	Extents ModelInstance::computeLocalGridExtents() const
	{
		std::vector<Primitive*> primitives;
		collectPrimitives(this, primitives);

		Extents answer = Extents::negativeInfiniteExtents();

		for (size_t i = 0; i < primitives.size(); i++)
		{
			Primitive* primitive = primitives[i];
			Extents localExtents = primitive->getExtentsLocal();
			Extents childExtentsInMe = localExtents.express(primitive->getCoordinateFrame(), getLocation());
			answer.unionWith(childExtentsInMe);
		}

		return primitives.size() > 0 ? answer : Extents::zero();
	}

	Extents ModelInstance::computeWorldGridExtents() const // 00583c90
	{
		return LocalGridExtents.getValue().express(getLocation(), G3D::CoordinateFrame());
	}

	void ModelInstance::legacyTraverseState(const G3D::CoordinateFrame& parentState) // 005841e0
	{
		if (children)
		{
			int count = (int)children->size();
			if (count > 0)
			{
				G3D::CoordinateFrame myState = parentState * (*legacyOffset);
				for (int i = 0; i < count; ++i)
				{
					Instance* child = getChild(i);
					PVInstance* pvChild = dynamic_cast<PVInstance*>(child);
					if (pvChild)
						pvChild->legacyTraverseState(myState);
				}
			}
		}
	}

	const G3D::CoordinateFrame ModelInstance::getLocation() const // 00583cf0
	{
		if (getPrimaryPartConst())
		{
			G3D::CoordinateFrame cf = primaryPart->getCoordinateFrame();
			return G3D::CoordinateFrame(cf.rotation * modelInPrimary.rotation, cf.translation);
		}

		return G3D::CoordinateFrame();
	}

	bool ModelInstance::hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint) // 00584280
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			Instance* child = getChild(i);
			PVInstance* pvChild = dynamic_cast<PVInstance*>(child);
			if (pvChild)
			{
				if (pvChild->hitTest(worldRay, worldHitPoint))
					return true;
			}
		}

		return false;
	}

	// 00584310 / 00584360: exact only with the 2008 isTopLevelPVInstance inlined (an iterative getTypedRoot<PVInstance>,
	// out of line at 005836d0; isTopLevelPVInstance itself out of line at 005840a0): generated v8tree/Instance.h copy.
	bool ModelInstance::shouldRender3dAdorn() const
	{
		return isTopLevelPVInstance() && showModelCoord;
	}

	void ModelInstance::render3dAdorn(Adorn* adorn)
	{
		if (isTopLevelPVInstance())
		{
			if (showModelCoord)
				renderCoordinateFrame(adorn);
		}
	}

	void ModelInstance::render3dSelect(Adorn* adorn, SelectState selectState) // 00583da0 (Part ctor 00583980)
	{
		Extents localExtents = getExtentsLocal();
		G3D::CoordinateFrame location = getLocation();
		location.translation = location.pointToWorldSpace(localExtents.center());

		Part part(Part::BLOCK_PART, localExtents.size(), G3D::Color3::white(), location);
		Draw::selectionBox(part, adorn, selectState);
	}

	void ModelInstance::onCameraNear(float distance) // 005843c0
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			Instance* child = getChild(i);
			ICameraSubject* cameraSubject = dynamic_cast<ICameraSubject*>(child);
			if (cameraSubject)
				cameraSubject->onCameraNear(distance);
		}
	}

// 00584c90 (236 B, `ret 4`): Reflection::Value::get<G3D::CoordinateFrame>() const, the only
// callee of TypedPropertyDescriptor<CoordinateFrame>::setVariant 00584f70 in this unit's range. The stored value when
// the type matches (typeid 00946380, any_cast<const CoordinateFrame&> 00584590), else convert<CoordinateFrame>
// 0056efb0 on a copy; reflection/type.h declares get<T>() only. Same template body as Inferred_0056f0b0.cpp.

	namespace Reflection
	{
		template G3D::CoordinateFrame Value::get<G3D::CoordinateFrame>() const;
	}
}

template class Vector6<enum RBX::SurfaceType>;
template class boost::scoped_ptr<G3D::CoordinateFrame>;
template class boost::scoped_ptr<RBX::Primitive>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::IModelModifier*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Primitive const*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Reflection::SignatureDescriptor::Item> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, RBX::ICreator const*> > >;
template class std::_List_ptr<RBX::Reflection::SignatureDescriptor::Item,
    std::allocator<RBX::Reflection::SignatureDescriptor::Item> >;
template class std::_List_val<RBX::Reflection::SignatureDescriptor::Item,
    std::allocator<RBX::Reflection::SignatureDescriptor::Item> >;
template class std::_Tmap_traits<RBX::Name const*, RBX::ICreator const*, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, RBX::ICreator const*> >, 0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const*, RBX::ICreator const*, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, RBX::ICreator const*> >, 0> >;
template class std::allocator<std::_List_nod<RBX::Reflection::SignatureDescriptor::Item,
    std::allocator<RBX::Reflection::SignatureDescriptor::Item> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, RBX::ICreator const*, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, RBX::ICreator const*> >, 0> >::_Node*>;
template class std::allocator<std::pair<RBX::Name const* const, RBX::ICreator const*> >;
template class std::vector<RBX::IModelModifier*, std::allocator<RBX::IModelModifier*> >;
template class std::vector<RBX::Primitive const*, std::allocator<RBX::Primitive const*> >;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance,
    RBX::sModel>::Creator::create() const;

namespace RBX
{
	char sModelSetFrontTool[] = "ModelSetFront";

	const std::string ModelSetFrontTool::getCursorName() const
	{
		return "DirectionCursor";
	}

	MouseCommand* ModelSetFrontTool::isSticky() const
	{
		return NULL;
	}

	void ModelSetFrontTool::applyToSurface(Surface* surface)
	{
		PartInstance* part = surface->getPartInstance();
		if (ModelInstance* model = dynamic_cast<ModelInstance*>(part->getTopLevelPVParent()))
			model->setFrontAndTop(Math::getWorldNormal(surface->getNormalId(), part->getCoordinateFrame()));
	}
}

// INFERRED: 007f25e0 builds G3D Vector3::inf (three inlined G3D::inf() calls share one function-local static, guard 0096f020).
static inline const double& g3dInf()
{
	static double i = std::numeric_limits<double>::infinity();
	return i;
}

// INFERRED: 007f2640 builds Vector3::nan the same way (guard 009735b0).
static inline const double& g3dNan()
{
	static double n = std::numeric_limits<double>::quiet_NaN();
	return n;
}

struct InitVec3
{
	float x, y, z;

	InitVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

static InitVec3 g_vec3Inf((float)g3dInf(), (float)g3dInf(), (float)g3dInf()); // 007f25e0 -> 00973834
static InitVec3 g_vec3Nan((float)g3dNan(), (float)g3dNan(), (float)g3dNan()); // 007f2640 -> 00973828

namespace RBX
{
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> desc_move(
	    &ModelInstance::moveToPoint, "move", "location", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> desc_MoveTo(
	    &ModelInstance::moveToPoint, "MoveTo", "location", Reflection::FunctionDescriptor::AnyCaller);

	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_getCanRedo(
	    &ChangeHistoryService::getCanRedo, "GetCanRedo", Reflection::FunctionDescriptor::AnyCaller);

	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_GetMass(
	    &ModelInstance::getMass, "GetMass", Reflection::FunctionDescriptor::AnyCaller);

	static const Name& name_Part = Name::declare("Part", 1000);
	static const Name& name_CFrame = Name::declare("CFrame", 1001);
	static const Name& name_Position = Name::declare("Position", 1002);

	static Reflection::BoundFuncDesc<Stats::Item, std::string(), 0> desc_getValueString(
	    &Stats::Item::getStringValue2, "GetValueString", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Stats::Item, double(), 0> desc_getValue(
	    &Stats::Item::getValue, "GetValue", Reflection::FunctionDescriptor::AnyCaller);

	static const Name& name_utterance = Name::declare("utterance", -1);
}
