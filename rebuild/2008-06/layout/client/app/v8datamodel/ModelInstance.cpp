// ModelInstance.cpp
// The Model class: primary part, extents, location, hit testing and join or break operations.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/ModelInstance.h"
#include "util/Sound.h"
#include "AppDraw/Draw.h"
#include "util/Object.inl"
#include "tool/SurfaceTools.h"
#include "v8datamodel/ChangeHistoryService.h"

namespace RBX
{
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output); // 0060f340

	bool ModelInstance::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const ModelInstance*>(instance) != NULL;
	}

	// Collects the model's primitives, plus the character's, for the camera to ignore.
	void ModelInstance::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		collectPrimitives(this, reinterpret_cast<std::vector<Primitive*>&>(primitives));
		if (Humanoid* humanoid = Humanoid::modelIsCharacter(this))
			static_cast<ICharacterSubject*>(humanoid)->getIgnorePrims(primitives);
	}

	// 00598cc0
	void ModelInstance::getMass()
	{
		volatile float mass = *(const float*)(*(const char* const*)((const char*)this + 0x2c8) + 0x8c);
		(void)mass;
	}

	// Returns how high above the primary part a flag should float.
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

	// Reorients the model so its front faces the given direction.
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

	// 16-byte adjustor thunk to the deleting destructor, emitted by defining the virtual destructor.

	namespace Stats
	{
		// Creates a named integer stats item under this one.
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
}

static bool physicalCharacterHacked = false;

namespace RBX
{
	char sModel[] = "Model";

	// Template members the shared headers only declare.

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

	// Constructs a Model and registers PhysicalCharacter as an alias class name.
	ModelInstance::ModelInstance() // 00585630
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

	ModelInstance::~ModelInstance() // 00584790
	{
	}

	// Marks cached extents and flag height stale.
	void ModelInstance::dirtyAll() const
	{
		LocalGridExtents.setDirty();
		WorldGridExtents.setDirty();
		FlagHeight.setDirty();
	}

	void ModelInstance::onExtentsChanged() const // 00583a20
	{
		dirtyAll();
		PVInstance::onExtentsChanged();
	}

	// Updates extents and adopts a pending primary part when it arrives.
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

	// Forgets a removed primary part and marks caches stale.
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

	// Returns the primary part's primitive, or null.
	const Primitive* ModelInstance::getBiggestPrimitive() const
	{
		const PartInstance* primaryPart = getPrimaryPartConst();
		if (primaryPart)
			return primaryPart->getPrimitive();

		return NULL;
	}

	// Changes the primary part while keeping the model's orientation.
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

	// Inlined, tail-recursive Instance::isDescendentOf.
	static inline bool isDescendentOfInline(const Instance* instance, const Instance* ancestor)
	{
		const Instance* thisParent = instance->getParent();
		if (ancestor == thisParent)
			return true;
		if (thisParent == NULL)
			return false;
		return thisParent->isDescendentOf(ancestor);
	}

	// Sets the primary part now, or remembers it until it becomes a descendant.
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

	// Joins a part to its neighbours, or does so for each child of a model.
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

	// Destroys the joints of a part, or of every child of a model.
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

	// Returns the footprint area of the extents on the XZ plane.
	// INFERRED: Extents::areaXZ is inline (00584192..0058419d), x extent then z extent.
	inline float Extents::areaXZ() const
	{
		// Rejected: (high.x - low.x) * (high.z - low.z) and the swapped product (both load the z extent first).
		G3D::Vector3 size = high - low;
		return size.x * size.z;
	}

	// Returns the chosen primary part, or else the child part with the largest footprint.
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

	// Unions all part extents in the model's own frame.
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

	// Applies an old style stored offset down the child hierarchy.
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

	// Returns the model's frame from its primary part, or identity.
	const G3D::CoordinateFrame ModelInstance::getLocation() const // 00583cf0
	{
		if (getPrimaryPartConst())
		{
			G3D::CoordinateFrame cf = primaryPart->getCoordinateFrame();
			return G3D::CoordinateFrame(cf.rotation * modelInPrimary.rotation, cf.translation);
		}

		return G3D::CoordinateFrame();
	}

	// Returns true if the ray hits any child.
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

	// 00584310 / 00584360: isTopLevelPVInstance (005840a0, getTypedRoot<PVInstance> 005836d0) is inlined here.
	bool ModelInstance::shouldRender3dAdorn() const
	{
		return isTopLevelPVInstance() && showModelCoord;
	}

	// Draws the model's axes if enabled on a top level model.
	void ModelInstance::render3dAdorn(Adorn* adorn)
	{
		if (isTopLevelPVInstance())
		{
			if (showModelCoord)
				renderCoordinateFrame(adorn);
		}
	}

	// Draws a selection box around the model.
	void ModelInstance::render3dSelect(Adorn* adorn, SelectState selectState) // 00583da0 (Part ctor 00583980)
	{
		Extents localExtents = getExtentsLocal();
		G3D::CoordinateFrame location = getLocation();
		location.translation = location.pointToWorldSpace(localExtents.center());

		Part part(Part::BLOCK_PART, localExtents.size(), G3D::Color3::white(), location);
		Draw::selectionBox(part, adorn, selectState);
	}

	// Passes camera closeness on to child camera subjects.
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

	char sModelSetFrontTool[] = "ModelSetFront";

	const std::string ModelSetFrontTool::getCursorName() const
	{
		return "DirectionCursor";
	}

	MouseCommand* ModelSetFrontTool::isSticky() const
	{
		return NULL;
	}

	// Turns the clicked surface's normal into the model's front direction.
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
