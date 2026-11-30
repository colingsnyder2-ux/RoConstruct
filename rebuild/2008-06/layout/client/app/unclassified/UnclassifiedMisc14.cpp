// INFERRED: This is an exception-unwind funclet that accesses its parent's EBP frame.
// The supplied analog is empty, so the parent function and destructor are unknown.
// A standalone C++ definition cannot reproduce this funclet from the supplied evidence.

#include "PropertyGridItems.h"

template XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::XItem(const RBX::Reflection::EnumPropertyDescriptor*, CPropGrid*);

#include "reflection/reflection.h"
#include "reflection/property.h"

namespace RBX { namespace Reflection {
template void MemberDescriptorContainer<PropertyDescriptor>::mergeMembers(const MemberDescriptorContainer<PropertyDescriptor>*);
template void MemberDescriptorContainer<SignalDescriptor>::mergeMembers(const MemberDescriptorContainer<SignalDescriptor>*);
template void MemberDescriptorContainer<FunctionDescriptor>::mergeMembers(const MemberDescriptorContainer<FunctionDescriptor>*);
template MemberDescriptorContainer<PropertyDescriptor>::CollectionType::const_iterator MemberDescriptorContainer<PropertyDescriptor>::findDescriptor(const Name&) const;
}}

// 2008-06 native Minedopenrbxclientdllrocespeonglobalpair31391fc200652c51 (inactive): mined exact source openrbx-client-dll roc_espeon_globalpair_31391fc200652c51.cpp, verbatim.
#include <boost/shared_ptr.hpp>

typedef boost::shared_ptr<void> Pair;
extern Pair global_pair;
Pair __cdecl func_004306c0() { return global_pair; }
