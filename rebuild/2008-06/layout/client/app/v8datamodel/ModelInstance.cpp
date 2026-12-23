// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/HumanoidState.h"
#include <stdlib.h>
#include <memory>
#include "v8tree/Instance.h"
#include "v8datamodel/Stats.h"
#include "G3D/Stopwatch.h"
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "gui/Widget.h"
#include "gui/Gui.h"
#include "Network/NetworkSettings.h"
#include "reflection/enumconverter.h"
#include <new>
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "util/Name.h"
#include "util/Sound.h"
#include "v8world/Primitive.h"
#include "tool/DragUtilities.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Clothing.h"           // IModelModifier (defined there)
#include <algorithm>
#include "v8datamodel/PVInstance.h"
#include "util/Object.h"

// 005a4af0
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int> >
RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> > >(boost::function0<int, std::allocator<boost::function_base> >);

// 005a4bd0
template boost::shared_ptr<RBX::Stats::TypedStatsItem<unsigned int> >
RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<unsigned int>, boost::function0<unsigned int, std::allocator<boost::function_base> > >(boost::function0<unsigned int, std::allocator<boost::function_base> >);

// 005a4cb0
template boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> >
RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<G3D::Stopwatch>, boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> > >(boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> >);

// INFERRED: checked-iterator style increment (+4 stride, _SCL_SECURE validate pattern); layout guessed.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct Iter {
    int unk0;
    unsigned int pos; // +4
};

// INFERRED: disassembly pushes no args for either callee, so declared with 0 stack args.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" unsigned int* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" Iter* __fastcall fn_00542710(Iter* self, int unusedEdx)
{
    if (!fn_00402410(self, 0))
        _invalid_parameter_noinfo();
    if (!(self->pos < fn_00402400(self, 0)[4]))
        _invalid_parameter_noinfo();
    self->pos += 4;
    return self;
}

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className()
	{
		return Name::declare<ClassName>();
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator()
	{
		getCreators().erase(&className());
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.

// INFERRED: __RTDynamicCast(value, 0, srcTypeDescriptor 0x92907c, targetTypeDescriptor 0x92ac78, isReference 0); result != 0
extern "C" char g_0092907c[];
extern "C" char g_0092ac4c[];

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

extern "C" int __stdcall fn_00442fc0(void* value)
{
    return __RTDynamicCast(value, 0, g_0092907c, g_0092ac4c, 0) != 0;
}

// INFERRED: __RTDynamicCast(value, 0, srcTypeDescriptor 0x92907c, targetTypeDescriptor 0x92ac78, isReference 0); result != 0
extern "C" char g_0092907c[];
extern "C" char g_0092ac78[];

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

extern "C" int __stdcall fn_00443020(void* value)
{
    return __RTDynamicCast(value, 0, g_0092907c, g_0092ac78, 0) != 0;
}

// INFERRED: the callee is called with four pushed stack args and the caller pops (add esp,0x10),
// so it is declared __cdecl here even though it was listed as a thiscall-style helper.
extern "C" int __cdecl fn_004ca360(int a1, int a2, int a3, int a4);

// INFERRED: unknown global (likely a vtable or static table) whose address is stored into *b.
extern "C" char g_0093cd10[];

// INFERRED: the target name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_004cb170(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_004ca360(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0093cd10;
}

namespace RBX {
// INFERRED: base type owning a heap buffer at +0x18
struct PropBase {
    char pad[0x14];
    char* owned;
    virtual void f() {}
    virtual ~PropBase() {
        delete owned;
    }
};

// INFERRED: derived type; its vptr is reset to the base vtable after the base body
struct PropTest3 : public PropBase {
    virtual ~PropTest3() {}
};

extern PropTest3 prop_Test3;

}

// INFERRED: unknown globals declared as externs
extern "C" void* g_00971350;
extern "C" void* g_00971338;
// INFERRED: base vtable symbol stored at 0x80b730
extern "C" char g_0080b730;

extern "C" void fn_007fbed0(void)
{
    if (g_00971350)
        operator delete(g_00971350);
    g_00971338 = &g_0080b730;
}

// INFERRED: scalar deleting destructor of a class derived from HUMAN::HumanoidState
// with two vtable pointers (offsets 0 and 4); operator delete is ??3@YAXPAX@Z.
// The base destructor takes only ecx (this), so it is declared with a single
// __fastcall parameter. This keeps the compiler from zeroing edx before the call.

// INFERRED: unknown vtable globals, referenced by address only
extern "C" char g_0084cc38[];
extern "C" char g_0084cc30[];

struct Obj666da0
{
    const void* table0;
    const void* table1;
};

extern "C" Obj666da0* __fastcall fn_00666520(Obj666da0* self, int unusedEdx, unsigned int flags)
{
    self->table0 = g_0084cc38;
    self->table1 = g_0084cc30;
    ((RBX::HUMAN::HumanoidState*)self)->RBX::HUMAN::HumanoidState::~HumanoidState();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalBackpackItem, RBX::Widget, RBX::sLocalBackpackItem>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalBackpack, RBX::RelativePanel, RBX::sLocalBackpack>::getCreator();

namespace RBX
{
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output); // 0060f340

	void ModelInstance::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		collectPrimitives(this, reinterpret_cast<std::vector<Primitive*>&>(primitives));
		if (Humanoid* humanoid = Humanoid::modelIsCharacter(this))
			static_cast<ICharacterSubject*>(humanoid)->getIgnorePrims(primitives);
	}
}

namespace RBX
{
	// INFERRED: 00598cc0 is `mov eax,[ecx+2c8h]; fld [eax+8Ch]; ret` (reads a float through the pointer at this+0x2c8).
	void ModelInstance::getMass()
	{
		volatile float mass = *(const float*)(*(const char* const*)((const char*)this + 0x2c8) + 0x8c);
		(void)mass;
	}
}

namespace RBX
{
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
				primaryPart->getCoordinateFrame().rotation.transpose() * lookFrame.rotation,
				G3D::Vector3::zero());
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

}

namespace RBX
{
	namespace Stats
	{
		template<>
		Item* Item::createChildItem<int>(const char* name, boost::function0<int> f)
		{
			boost::shared_ptr<Instance> item = Creatable<Instance>::create<TypedStatsItem<int>, boost::function0<int> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

	}
}

namespace RBX
{
	namespace Soundscape
	{
		Reflection::PropDescriptor<SoundChannel, bool> loopedProperty(
			"Looped",
			"Behavior",
			&SoundChannel::getLooped,
			&SoundChannel::setLooped,
			Reflection::PropertyDescriptor::STANDARD);
	}
}

extern "C" void __fastcall fn_005446b0(void* self);
extern "C" int __fastcall fn_004023f0(void* self, int unusedEdx, int a1);
extern "C" void (__stdcall *__imp__invalid_parameter_noinfo)(void);

// INFERRED: checked-iterator ctor (_SECURE_SCL): range [begin+0xc, +0x10] validates position
struct CheckedIter {
	int field0;
	unsigned pos;
	int pad8;
	unsigned lo;
	unsigned hi;
};

struct CheckedIterOwner {
	int field0;
	unsigned pos;
};

extern "C" void* __fastcall fn_005444a0(CheckedIterOwner* self, int unusedEdx, unsigned pos, CheckedIter* cont)
{
	fn_005446b0(self);
	if (!cont || cont->lo > pos || pos > cont->hi)
		__imp__invalid_parameter_noinfo();
	while (0) {}
	fn_004023f0(self, 0, (int)cont);
	self->pos = pos;
	return self;
}

// INFERRED: layout of the clipper object and the 8-byte sort pair; only the field at +0x10 is used here.
struct ClipperSelf {
	int pad0;
	int pad1;
	int pad2;
	int pad3;
	int endPtr; // +0x10: end of vertex array
};

struct SortedPair {
	int a;
	int b;
};

extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
// ConvexHull2<float>::SortedVertex::operator!=
extern "C" bool __fastcall fn_00540f20(SortedPair* self, int unusedEdx, SortedPair* other);
// stdext::unchecked_copy<Vertex*,Vertex*>
extern "C" int __cdecl fn_00545e60(int first, int last, int dest);

extern "C" SortedPair* __fastcall fn_00541400(ClipperSelf* self, int unusedEdx, SortedPair* ret,
	int a1, int a2, int a3, int a4)
{
	SortedPair first;
	SortedPair second;

	fn_00541360(self, 0, (int)&first, a1, a2);
	fn_00541360(self, 0, (int)&second, a3, a4);

	if (fn_00540f20(&first, 0, &second)) {
		int newEnd = fn_00545e60(second.b, self->endPtr, first.b);
		fn_005414a0(self, 0, newEnd, self->endPtr);
		self->endPtr = newEnd;
	}

	ret->a = first.a;
	ret->b = first.b;
	return ret;
}

// INFERRED: no headers were provided, so Wml::MTVertex and Wml::UnorderedSet are
// declared locally. The mangled name of GetQuantity should match the callee name
// given in the disassembly.
namespace Wml
{
	class MTVertex;

	template <class T>
	class UnorderedSet {
	public:
		int GetQuantity() const;  // defined elsewhere
	};
}

extern "C" int __fastcall fn_005412b0(void* self, int unusedEdx, int a1);

// INFERRED: this looks like a constructor-style function. It takes a pointer to an
// UnorderedSet<MTVertex>, passes its quantity to fn_005412b0, and returns `this`.
extern "C" void* __fastcall fn_00540530(void* self, int unusedEdx, const Wml::UnorderedSet<Wml::MTVertex>* set)
{
	int quantity = set->GetQuantity();
	fn_005412b0(self, 0, quantity);
	return self;
}

namespace RBX
{
	extern char sModel[];
	extern Name& partName;
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::ComputeProp<RBX::Extents,RBX::ModelInstance>;

static bool physicalCharacterHacked = false;

namespace RBX
{
	char sModel[] = "Model";

	// Template members the shared headers only declare (same definitions as Feature.cpp / Hopper.cpp).

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }   // 00584c10

	// DescribedCreatable(Arg0Type) 00585520 is defined inline by reflection/reflection.h (an out-of-line copy here is C2995).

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

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance, RBX::sModel>::Creator::create() const;
