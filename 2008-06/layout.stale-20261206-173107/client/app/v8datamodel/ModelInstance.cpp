// Inactive native 2008-06 recovery: RBX::ModelInstance flag height and front/top orientation (v8datamodel/ModelInstance.cpp
// range 00583520..00583c88). Flags copied from AppUnit57C_2008ModelInstance.cpp (same unit, /fp:fast for x87 order).
// The header-inline ModelInstance bodies (setModelInPrimary 005834c0, getExtentsWorld 00584a50, getExtentsLocal 00584aa0,
// getPrimaryPart/getPrimaryPartConst via 00584b10 and its vtordisp thunks 00584b20 / 005907e0 / 005a2c60) are already
// defined in native-headers/v8datamodel/ModelInstance.h and are not duplicated here.
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	// 00583520: 6.0f at 00826e74; both Extents come from vtable slot 0x54 (getExtentsWorld), high.y at +0x10.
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

	// 00583ba0: CoordinateFrame() 004782d0, lookAt 00518e20, PartInstance::getCoordinateFrame 00598cb0,
	// Matrix3::transpose 00513510 / operator* 00513350 / operator= 00513220, Vector3::zero static 0096f044;
	// the ComputeProp dirty bytes +0x240 / +0x270 / +0x20c are dirtyAll inlined (its body is in the same original unit;
	// it is out of line in AppUnit57C_2008ModelInstance.cpp, so this split unit spells the three setDirty calls).
	void ModelInstance::setFrontAndTop(const G3D::Vector3& lookVector)
	{
		if (primaryPart)
		{
			G3D::CoordinateFrame lookFrame;
			lookFrame.lookAt(lookVector);
			modelInPrimary = G3D::CoordinateFrame(primaryPart->getCoordinateFrame().rotation.transpose() * lookFrame.rotation, G3D::Vector3::zero());
			LocalGridExtents.setDirty();
			WorldGridExtents.setDirty();
			FlagHeight.setDirty();
		}
	}
}

// INFERRED: no class header excerpt was provided, so the include path above is a guess.
// The target is the compiler-generated adjustor{16} thunk (this -= 16; jmp to the
// vector deleting destructor) for the secondary-base vtable slot of
// RBX::ModelInstance. The compiler emits it when ModelInstance's virtual destructor
// is defined, so the destructor definition below is what produces the thunk.
namespace RBX {

ModelInstance::~ModelInstance()
{
}

} // namespace RBX

namespace RBX {


}

namespace RBX {
void ModelInstance::onDescendentAdded(Instance* instance) {
    PVInstance::onDescendentAdded(instance);
    LocalGridExtents.setDirty();
    WorldGridExtents.setDirty();
    FlagHeight.setDirty();
    if (instance == (Instance*)candidatePrimaryPart.get()) {
        candidatePrimaryPart.reset();
        updatePrimaryPart((PartInstance*)instance);
    }
    shouldRenderSetDirty();
}
void ModelInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance) {
    if (primaryPart == (PartInstance*)instance.get()) primaryPart = 0;
    if (candidatePrimaryPart.get() == (PartInstance*)instance.get()) candidatePrimaryPart.reset();
    LocalGridExtents.setDirty();
    WorldGridExtents.setDirty();
    FlagHeight.setDirty();
    shouldRenderSetDirty();
    PVInstance::onDescendentRemoving(instance);
}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::ComputeProp<RBX::Extents,RBX::ModelInstance>;

// 005a52c0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Stats.h"
#include "util/Name.h"

namespace RBX {
namespace Stats {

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

// Soundscape::loopedProperty 00977118: PropDescriptor<SoundChannel, bool> "Looped" / "Behavior", getter 005b69d0, setter
// 005bd4b0, flags 5 (STANDARD); static initializer 007f53b0 (ctor 005bbc20). External linkage: SoundChannel.cpp declares it extern.
#include "util/Sound.h"

namespace RBX
{
	namespace Soundscape
	{
		Reflection::PropDescriptor<SoundChannel, bool> loopedProperty("Looped", "Behavior", &SoundChannel::getLooped, &SoundChannel::setLooped, Reflection::PropertyDescriptor::STANDARD);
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
namespace Wml {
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

namespace RBX {
	extern char sModel[];
	static const Name& partName = Name::declare(sModel, 2000);
}
