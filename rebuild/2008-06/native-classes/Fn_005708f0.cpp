// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/App
// 005708f0 public: __thiscall RBX::Reflection::ClassDescriptor::ClassDescriptor(class RBX::Reflection::ClassDescriptor &,char const *) as its own unit (hand-written, from from Fn_005708f0.cpp), no afx prelude; body identical to the source unit. // PARKED: 68.27; compare2 helper added; original lower_bound uses checked iterators + raw compare2 call, our vector/lower_bound differs (ctor 531B vs 676B)
#pragma include_alias("reflection/object.h", "../roc_class_registry_native_header_a61a6f26f57e648b.cpp")
#pragma include_alias("util/Name.h", "../roc_member_name_const_header_435e0dbf905df038.cpp")
#pragma include_alias("reflection/member.h", "../roc_member_registry_native_header_9d65f5dc84cdc322.cpp")
#undef _RELEASEASSERT
#include "reflection/object.h"

namespace RBX
{
namespace Reflection
{
static bool compare2(const ClassDescriptor* a, const ClassDescriptor* b) { return a->name < b->name; }  // unit-local helper (dropped by extract_fn), from Q1Stop_ClassDescriptor.cpp
		ClassDescriptor::ClassDescriptor(ClassDescriptor& base, const char* name)
			: Descriptor(name),
			  PropertyContainer(&base),
			  SignalContainer(&base),
			  FunctionContainer(&base),
			  derivedClasses(),
			  base(&base)
		{
			RBXASSERT(!lockedDown);

			{
				boost::recursive_mutex::scoped_lock lock(sync());
				ClassDescriptors::iterator bound = std::lower_bound(base.derivedClasses.begin(), base.derivedClasses.end(), this, compare2);
                base.derivedClasses.insert(bound, this);
                ClassDescriptors::iterator iter = allClasses().begin();
                while (iter != allClasses().end()) {
                    ClassDescriptor* desc = *iter;
                    if (Name::compare(this->name, desc->name) < 0) break;
                    ++iter;
                }
                allClasses().insert(iter, this);
			}
		}
}
}

