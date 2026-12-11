// =============================================================================
// ScriptDoc__AppUnit460_2008MarshaledEventData.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/ScriptDoc__AppUnit460_2008MarshaledEventData.cpp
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

// `}` (plus a duplicated INFERRED comment) after releaseMarshalWindow that closes namespace RBX before the
#include "util/MarshaledListener.h"
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "util/RunStateOwner.h"

namespace RBX
{
	// INFERRED: the original copies PropertyChanged inline in EventData's ctor 00464af0 (two dword moves from the
	// INFERRED: same evidence; reflection/property.h only declares Property's copy constructor (ConstProperty's is inline).
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}
#ifdef REFLECTION_CONSTPROPERTY_CTOR_UNASSERTED
	inline PropertyChanged::PropertyChanged(const PropertyChanged& other)
		: property(Reflection::Property(other.property.getDescriptor(), other.property.getInstance())) {}
#else
	inline PropertyChanged::PropertyChanged(const PropertyChanged& other) : property(other.property) {}
#endif
}

template class RBX::MarshaledListener<RBX::RunService, RBX::RunState>::EventData;

template class RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::EventData;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>;
template class RBX::MarshaledListener<RBX::RunService,enum RBX::RunState,RBX::RunService,enum RBX::RunState>;
template class boost::shared_ptr<RBX::Instance const >;
template class boost::shared_ptr<RBX::RunService const >;
template class std::_Vector_const_iterator<RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>::EventData *> >;
template class std::_Vector_const_iterator<RBX::MarshaledListener<RBX::RunService,enum RBX::RunState,RBX::RunService,enum RBX::RunState>::EventData *,std::allocator<RBX::MarshaledListener<RBX::RunService,enum RBX::RunState,RBX::RunService,enum RBX::RunState>::EventData *> >;
template class std::_Vector_iterator<RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>::EventData *> >;
template class std::_Vector_iterator<RBX::MarshaledListener<RBX::RunService,enum RBX::RunState,RBX::RunService,enum RBX::RunState>::EventData *,std::allocator<RBX::MarshaledListener<RBX::RunService,enum RBX::RunState,RBX::RunService,enum RBX::RunState>::EventData *> >;
template class std::vector<RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>::EventData *,std::allocator<RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>::EventData *> >;
template class std::vector<RBX::MarshaledListener<RBX::RunService,enum RBX::RunState,RBX::RunService,enum RBX::RunState>::EventData *,std::allocator<RBX::MarshaledListener<RBX::RunService,enum RBX::RunState,RBX::RunService,enum RBX::RunState>::EventData *> >;
