// =============================================================================
// ModelInstance__AppUnit57C_2008ModelInstance.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ModelInstance__AppUnit57C_2008ModelInstance.cpp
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

	static const Name& partName = Name::declare(sModel, 2000);

	Reflection::PropDescriptor<ModelInstance, G3D::CoordinateFrame> desc_ModelInPrimary(
		"ModelInPrimary",
		"Data",
		&ModelInstance::getModelInPrimary,
		&ModelInstance::setModelInPrimary,
		Reflection::PropertyDescriptor::STREAMING);
	Reflection::RefPropDescriptor<ModelInstance, PartInstance> primaryPartProp(
		"PrimaryPart",
		"Data",
		&ModelInstance::getPrimaryPartInternal,
		&ModelInstance::setPrimaryPart,
		Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_breakJoints(
		&ModelInstance::breakJoints,
		"BreakJoints",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(), 0> desc_makeJoints(
		&ModelInstance::makeJoints,
		"MakeJoints",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunctionOld(
		&PVInstance::moveToPoint,
		"move",
		"location",
		Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3), 1> model_moveFunction(
		&PVInstance::moveToPoint,
		"MoveTo",
		"location",
		Reflection::FunctionDescriptor::AnyCaller);

	bool ModelInstance::showModelCoord = false;

#pragma warning (push)
#pragma warning (disable : 4355) // 'this' : used in base member initializer list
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

	const Primitive* ModelInstance::getBiggestPrimitive() const
	{
		const PartInstance* primaryPart = getPrimaryPartConst();
		if (primaryPart)
			return primaryPart->getPrimitive();

		return NULL;
	}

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

	// INFERRED: file-local copy of the donor's inline Instance::isDescendentOf shape (parent == ancestor, NULL parent,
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
	inline float Extents::areaXZ() const
	{
		// Rejected: (high.x - low.x) * (high.z - low.z) and the swapped product (both load the z extent first).
		G3D::Vector3 size = high - low;
		return size.x * size.z;
	}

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

	void ModelInstance::render3dSelect(Adorn* adorn, SelectState selectState)   // 00583da0 (Part ctor 00583980)
	{
		Extents localExtents = getExtentsLocal();
		G3D::CoordinateFrame location = getLocation();
		location.translation = location.pointToWorldSpace(localExtents.center());

		Part part(Part::BLOCK_PART, localExtents.size(), G3D::Color3::white(), location);
		Draw::selectionBox(part, adorn, selectState);
	}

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

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::TypedPropertyDescriptor<RBX::PartInstance *>;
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
