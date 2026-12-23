// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CPropGrid.h"
#include "reflection/object.h"
#include <algorithm>
#include <boost/bind.hpp>

inline void CPropGrid::rebuild(const RBX::Reflection::ClassDescriptor* descriptor)
{
	boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
	std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
		boost::bind(&CPropGrid::rebuild, this, _1));
	std::for_each(descriptor->RBX::Reflection::PropertyContainer::descriptors_begin(),
		descriptor->RBX::Reflection::PropertyContainer::descriptors_end(),
		boost::bind(&CPropGrid::addProperty, this, descriptor, _1));
}

// INFERRED: thiscall member (ecx=this) copying one dword from arg pointer; unknown owner class.

extern "C" unsigned __fastcall fn_004023f0(unsigned* self, int unusedEdx, const unsigned* src)
{
	*self = *src;
	return 0;
}

// INFERRED: the disassembly pushes no stack arguments before the call, so the
// callee is declared with zero stack args here, unlike the 2-arg prototype in
// the task text. It is probably the default constructor of a member (e.g. a
// vertex or point sub-object).
extern "C" int __fastcall fn_00542930(void* self, int unusedEdx);

namespace Wml
{
	// INFERRED: no class header was available, so this is a minimal layout.
	template <class Real>
	class ConvexHull2 {
	public:
		class SortedVertex {
		public:
			SortedVertex();
			// INFERRED: members are unknown; the constructor only forwards to fn_00542930.
			Real m_afData[3];
		};
	};

	template <>
	inline ConvexHull2<float>::SortedVertex::SortedVertex()
	{
		fn_00542930(this, 0);
	}

} // namespace Wml

// INFERRED: opaque G3D::ReferenceCountedPointer<Texture>; layout is one pointer.
struct TexPtr { void* p; };
struct TexOwner { char pad[0x2c]; TexPtr tex; };

extern "C" TexPtr* __fastcall fn_004f0820(TexPtr* self, int unusedEdx, const TexPtr* src);

// Returns a copy of the texture pointer at +0x2c through a hidden return slot.
extern "C" TexPtr* __fastcall fn_00552720(TexOwner* self, int unusedEdx, TexPtr* out)
{
	fn_004f0820(out, 0, &self->tex);
	return out;
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::_bi::value<CPropGrid *>;
template class boost::_bi::value<RBX::Reflection::ClassDescriptor const *>;
