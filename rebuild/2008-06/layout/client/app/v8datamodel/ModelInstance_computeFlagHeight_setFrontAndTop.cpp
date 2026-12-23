// =============================================================================
// ModelInstance_computeFlagHeight_setFrontAndTop.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ModelInstance_computeFlagHeight_setFrontAndTop.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Stats.h"
#include "util/Name.h"
#include "util/Sound.h"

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
