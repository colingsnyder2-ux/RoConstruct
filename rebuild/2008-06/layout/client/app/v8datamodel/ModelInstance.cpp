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

// 2008-06 native FactoryProduct<C, D, N>::creator static members: their dynamic initializers (??__E?creator@...)
// Creator()/~Creator() and `creator` in the header; the native util/Object.h only declares them, so this unit is
// their definition (the pattern of AppUnit400_2008Creators.cpp for Creator::create()). Creator() ends with
// isConstructed = 666: iOS 2013 Object.h asserts Creator::wasConstructed() (isConstructed == 0x29a) and each 2008
// initializer stores 0x29a to its own instantiation. Byte-proved per class by native_creator_gate.py.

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

// ---- merged from ModelInstance_getCameraIgnorePrimitives.cpp ----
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
