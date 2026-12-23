// =============================================================================
// PropGrid_rebuild.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/PropGrid_rebuild.cpp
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
extern "C" void __stdcall fn_004023f0_impl(unsigned* self, const unsigned* src);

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
