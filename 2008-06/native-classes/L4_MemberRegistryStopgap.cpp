// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/App /I{headers}/../../../tools/rbxgs/Client
// STOPGAP: server-exact mined unit copy (roc_member_registry_native_family_2f6c824474218c1a)
#pragma include_alias("util/Name.h", "roc_member_name_const_header_435e0dbf905df038.cpp")
#pragma include_alias("reflection/member.h", "roc_member_registry_native_header_9d65f5dc84cdc322.cpp")
#undef _RELEASEASSERT
#include "reflection/object.h"
template void RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::declare(RBX::Reflection::PropertyDescriptor*);
template void RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::SignalDescriptor>::declare(RBX::Reflection::SignalDescriptor*);
template void RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::FunctionDescriptor>::declare(RBX::Reflection::FunctionDescriptor*);
