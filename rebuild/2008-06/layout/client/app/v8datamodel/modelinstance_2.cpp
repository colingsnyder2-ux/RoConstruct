// =============================================================================
// modelinstance_2.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/modelinstance_2.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Inactive native 2008-06 recovery: the RBX::ModelInstance unit (v8datamodel/ModelInstance.cpp) of the application
// range 0057c000..00588000, 005834b0..00585c56 (after Verb.cpp's VerbContainer rows, before the Script unit that starts
// with ~FactoryProduct<Script> 00585c60). Verified by tests/record_native_app_unit57c_2008.py.
// Layout: the committed native v8datamodel/ModelInstance.h (read-only here). Its constructor 00585630 and destructor
// 00584790 are already counted by model-vector-lifetime-trial.json; they are compiled here (same bodies) only because
// the unit emits the FactoryProduct / DescribedCreatable / ComputeProp instantiations they call.
//   RTTI     vtable 00830dc4 .?AVModelInstance@RBX@@: FactoryProduct<ModelInstance, PVInstance, sModel> with sModel a
//            non-const char array (mangled $1?sModel@2@3PADA); IRenderable +0x1a0; virtual bases through the vbptr
//            at +0x134 (vtables of the IPrimaryPart / ILocation / ICameraSubject subobjects at +0x28c / +0x294 /
//            +0x29c: getPrimaryPart thunk 00584b20, getLocation thunk 00584af0, ??_E vtordisp thunk 005849f0).
//   size     0x2a4: Creatable<Instance>::create<ModelInstance> 00414960 mallocs 0x2a4 and calls 00585630.
//   fields   modelInPrimary +0x1b0 (getModelInPrimary 005834b0), primaryPart +0x1e0 (updatePrimaryPart 00583a40),
//            candidatePrimaryPart +0x1e4 (onDescendentAdded 00584620), modifiers +0x1ec (00585050 / 00584fc0),
//            LocalGridExtents +0x228 (computeWorldGridExtents 00583c90); the ComputeProp dirty flags that
//            onExtentsChanged 00583a20 sets are +0x240 (LocalGridExtents), +0x270 (WorldGridExtents) and +0x20c
//            (FlagHeight).
// Unit profile: document-swap flags, /fp:fast (x87 order of updatePrimaryPart / getPrimaryPartInternal) and
// /U_RELEASEASSERT (rbx_static_cast and RBXASSERT compile to nothing, as in Feature.cpp).
// Codegen analog: bodies follow the donor tools/rbxgs v8datamodel/ModelInstance.cpp shape; the recorder proves each
// against the bytes and every call / data target.
// Prove flags: /U_RELEASEASSERT as stated above (getTypedParent's rbx_static_cast assert otherwise keeps
// isTopLevelPVInstance out of line in 00584310 / 00584360); {headers}/variants/part-embedded for the 2008 PartInstance /
// Primitive (005834f0, 00584d80); {headers}/variants/pv-parent for the iterative noinline getTypedRoot<PVInstance> (005836d0).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT /I{headers}/variants/part-embedded /I{headers}/variants/pv-parent
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/Primitive.h"
#include "tool/DragUtilities.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Clothing.h"           // IModelModifier (defined there)
#include <algorithm>

static bool physicalCharacterHacked = false;

namespace RBX
{
	char sModel[] = "Model";

	// Template members the shared headers only declare (same definitions as Feature.cpp / Hopper.cpp).
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }   // 00584c10

	// DescribedCreatable(Arg0Type) 00585520 is defined inline by reflection/reflection.h (an out-of-line copy here is C2995).

	static const Name& partName = Name::declare(sModel, 2000);

	// PropDescriptor ctor 00585170 (getModelInPrimary 005834b0 / setModelInPrimary 005834c0 out of line),
	// RefPropDescriptor ctor 00585240 (primaryPartProp is the raisePropertyChanged argument of setPrimaryPart).
	Reflection::PropDescriptor<ModelInstance, G3D::CoordinateFrame> desc_ModelInPrimary("ModelInPrimary", "Data", &ModelInstance::getModelInPrimary, &ModelInstance::setModelInPrimary, Reflection::PropertyDescriptor::STREAMING);
	Reflection::RefPropDescriptor<ModelInstance, PartInstance> primaryPartProp("PrimaryPart", "Data", &ModelInstance::getPrimaryPartInternal, &ModelInstance::setPrimaryPart, Reflection::PropertyDescriptor::STANDARD);
	// BoundFuncDesc<void()> ctor 00585890 / execute 00585910; BoundFuncDesc<void(Vector3)> ctor 00585980 / execute 00585a30.
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_breakJoints(&ModelInstance::breakJoints, "BreakJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_makeJoints(&ModelInstance::makeJoints, "MakeJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunctionOld(&PVInstance::moveToPoint, "move", "location", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunction(&PVInstance::moveToPoint, "MoveTo", "location", Reflection::FunctionDescriptor::AnyCaller);

	bool ModelInstance::showModelCoord = false;

#pragma warning (push)
#pragma warning (disable : 4355) // 'this' : used in base member initializer list
#ifndef NATIVE_MODELINSTANCE_SPLIT_DEFS // tl: ModelInstance::ModelInstance() defined in its per-function obj / modelinstance_2.cpp (LNK4006 dup cut)
	ModelInstance::ModelInstance()   // 00585630 (counted by model-vector-lifetime-trial.json)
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
#endif
#pragma warning (pop)

	ModelInstance::~ModelInstance()   // 00584790 (counted by model-vector-lifetime-trial.json)
	{
	}

	void ModelInstance::dirtyAll() const
	{
		LocalGridExtents.setDirty();
		WorldGridExtents.setDirty();
		FlagHeight.setDirty();
	}

	// 00583860 (placeholder func_00583860) ?zero@Extents@RBX@@SAABV12@XZ and 00583920
	// ?negativeInfiniteExtents@Extents@RBX@@SAABV12@XZ: function-local statics (guards 00975568 / 00975584) emitted in
	// this unit; util/Extents.h declares both without a body and no native file defines them. zero() inlines
	// G3D::Vector3::zero (guard 0096f050); negativeInfiniteExtents() calls Vector3::inf 00510960 twice (the default
	// Extents ctor: low = inf, high = -inf).
	const Extents& Extents::zero()
	{
		static Extents e(G3D::Vector3::zero(), G3D::Vector3::zero());
		return e;
	}

#ifndef NATIVE_MODELINSTANCE_SPLIT_DEFS // tl: Extents::negativeInfiniteExtents defined in its per-function obj / modelinstance_2.cpp (LNK4006 dup cut)
	const Extents& Extents::negativeInfiniteExtents()
	{
		static Extents e;
		return e;
	}
#endif

	void ModelInstance::onExtentsChanged() const   // 00583a20
	{
		dirtyAll();
		PVInstance::onExtentsChanged();
	}

	void ModelInstance::onDescendentAdded(Instance* instance)   // 00584620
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

	void ModelInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)   // 00584670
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
	void ModelInstance::onChildAdded(Instance* child)   // 00585050
	{
		if (IModelModifier* modifier = dynamic_cast<IModelModifier*>(child))
			modifiers.push_back(modifier);
	}

	void ModelInstance::onChildRemoving(Instance* child)   // 00584fc0
	{
		if (IModelModifier* modifier = dynamic_cast<IModelModifier*>(child))
			modifiers.erase(std::find(modifiers.begin(), modifiers.end(), modifier));
	}

	// 005834f0: exact only with the 2008 PartInstance (embedded Primitive at +0x228, native-headers/variants/part-embedded).
	const Primitive* ModelInstance::getBiggestPrimitive() const
	{
		const PartInstance* primaryPart = getPrimaryPartConst();
		if (primaryPart)
			return primaryPart->getPrimitive();

		return NULL;
	}

#ifndef NATIVE_MODELINSTANCE_SPLIT_DEFS // tl: ModelInstance::updatePrimaryPart defined in its per-function obj / modelinstance_2.cpp (LNK4006 dup cut)
	void ModelInstance::updatePrimaryPart(PartInstance* set) const   // 00583a40
	{
		if (primaryPart == set)
		{
		}
		else if (set)
		{
			if (primaryPart)
			{
				G3D::Matrix3 oldMe = getLocation().rotation;
				modelInPrimary = G3D::CoordinateFrame(primaryPart->getCoordinateFrame().rotation.transpose() * oldMe, G3D::Vector3::zero());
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
#endif

	// 00585b30 ?setPrimaryPart@ModelInstance@RBX@@QAEXPAVPartInstance@2@@Z: the original inlines one level of the donor's
	// inline (tail-recursive) Instance::isDescendentOf (set->parent compared with this as `cmp ebp, ecx`, parent NULL
	// test, then the out-of-line 00422ae0), reproduced by the file-local helper below.
	// INFERRED: file-local copy of the donor's inline Instance::isDescendentOf shape (parent == ancestor, NULL parent,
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

	static void makeJ(Instance* instance)   // 00584b30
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

	void ModelInstance::makeJoints()   // 00584b90
	{
		for_eachChild(makeJ);
	}

	static void breakJ(Instance* instance)   // 00584ba0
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

	void ModelInstance::breakJoints()   // 00584c00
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

	// 00584100 (placeholder func_00584100; primaryPartProp getter of the initializer 007f3dd0, IPrimaryPart thunk
	// 00584b10 jumps here).
#ifndef NATIVE_MODELINSTANCE_SPLIT_DEFS // tl: ModelInstance::getPrimaryPartInternal defined in its per-function obj / modelinstance_2.cpp (LNK4006 dup cut)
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
#endif

	// Free function of the drag-utilities unit (defined in native-classes/DragPrimitiveBounds.cpp; identity registry
	// ?collectPrimitives@RBX@@YAXPBVInstance@1@AAV?$vector@PAVPrimitive@RBX@@...@Z). Local declaration: the donor
	// tool/DragUtilities.h has no 2008 declaration of it.
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output); // 0060f340

	// 00584d80: exact only with the 2008 Primitive (geometry +0x9c, native-headers/variants/part-embedded) and inline
	// Extents::zero / negativeInfiniteExtents (00583860 / 00583920 are their COMDAT bodies; proposal).
	// The original fills a vector<Primitive*> through collectPrimitives 0060f340 (cdecl, add esp 8), not the donor
	// DragUtilities::getPrimitivesConst.
#ifndef NATIVE_MODELINSTANCE_SPLIT_DEFS // tl: ModelInstance::computeLocalGridExtents defined in its per-function obj / modelinstance_2.cpp (LNK4006 dup cut)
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
#endif

	Extents ModelInstance::computeWorldGridExtents() const   // 00583c90
	{
		return LocalGridExtents.getValue().express(getLocation(), G3D::CoordinateFrame());
	}

	void ModelInstance::legacyTraverseState(const G3D::CoordinateFrame& parentState)   // 005841e0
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

	const G3D::CoordinateFrame ModelInstance::getLocation() const   // 00583cf0
	{
		if (getPrimaryPartConst())
		{
			G3D::CoordinateFrame cf = primaryPart->getCoordinateFrame();
			return G3D::CoordinateFrame(cf.rotation * modelInPrimary.rotation, cf.translation);
		}

		return G3D::CoordinateFrame();
	}

	bool ModelInstance::hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint)   // 00584280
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

#ifndef NATIVE_MODELINSTANCE_SPLIT_DEFS // tl: ModelInstance::render3dSelect defined in its per-function obj / modelinstance_2.cpp (LNK4006 dup cut)
	void ModelInstance::render3dSelect(Adorn* adorn, SelectState selectState)   // 00583da0 (Part ctor 00583980)
	{
		Extents localExtents = getExtentsLocal();
		G3D::CoordinateFrame location = getLocation();
		location.translation = location.pointToWorldSpace(localExtents.center());

		Part part(Part::BLOCK_PART, localExtents.size(), G3D::Color3::white(), location);
		Draw::selectionBox(part, adorn, selectState);
	}
#endif

	void ModelInstance::onCameraNear(float distance)   // 005843c0
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			Instance* child = getChild(i);
			ICameraSubject* cameraSubject = dynamic_cast<ICameraSubject*>(child);
			if (cameraSubject)
				cameraSubject->onCameraNear(distance);
		}
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
// 12-07: no `template class TypedPropertyDescriptor<PartInstance *>`: the original has only its GetSet RTTI (pointer props are RefPropDescriptor), no vtable or members.
template class Vector6<enum RBX::SurfaceType>;
template class boost::scoped_ptr<G3D::CoordinateFrame>;
template class boost::scoped_ptr<RBX::Primitive>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::IModelModifier *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Primitive const *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Reflection::SignatureDescriptor::Item> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,RBX::ICreator const *> > >;
template class std::_List_ptr<RBX::Reflection::SignatureDescriptor::Item,std::allocator<RBX::Reflection::SignatureDescriptor::Item> >;
template class std::_List_val<RBX::Reflection::SignatureDescriptor::Item,std::allocator<RBX::Reflection::SignatureDescriptor::Item> >;
template class std::_Tmap_traits<RBX::Name const *,RBX::ICreator const *,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,RBX::ICreator const *> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,RBX::ICreator const *,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,RBX::ICreator const *> >,0> >;
template class std::allocator<std::_List_nod<RBX::Reflection::SignatureDescriptor::Item,std::allocator<RBX::Reflection::SignatureDescriptor::Item> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,RBX::ICreator const *,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,RBX::ICreator const *> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::Name const * const,RBX::ICreator const *> >;
template class std::vector<RBX::IModelModifier *,std::allocator<RBX::IModelModifier *> >;
template class std::vector<RBX::Primitive const *,std::allocator<RBX::Primitive const *> >;

// 00584c90 (placeholder func_00584c90, 236 B, `ret 4`): Reflection::Value::get<G3D::CoordinateFrame>() const, the only
// callee of TypedPropertyDescriptor<CoordinateFrame>::setVariant 00584f70 in this unit's range. The stored value when
// the type matches (typeid 00946380, any_cast<const CoordinateFrame&> 00584590), else convert<CoordinateFrame>
// 0056efb0 on a copy; reflection/type.h declares get<T>() only. Same template body as Inferred_0056f0b0.cpp.
namespace RBX { namespace Reflection {
	template<class T> T Value::get() const
	{
		if (isType<T>())
			return boost::any_cast<const T&>(value);
		Value copy(*this);
		return copy.convert<T>();
	}
	template G3D::CoordinateFrame Value::get<G3D::CoordinateFrame>() const;
} }
