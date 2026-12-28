// MemberDescriptorContainer_declare.cpp
// Registry of reflected class descriptors and their derived-class links.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// RBX::Reflection::ClassDescriptor registry (005708f0), built against the 2008 class layouts in ReflectionObject2008.h
// / ReflectionMember2008.h / UtilName2008.h.
#pragma include_alias("reflection/object.h", "registry-friend-object2008.h")
#pragma include_alias("util/Name.h", "UtilName2008.h")
#pragma include_alias("reflection/member.h", "ReflectionMember2008.h")
#include "reflection/object.h"

namespace RBX
{
	namespace Reflection
	{
		static ClassDescriptor::ClassDescriptors& staticData2()
		{
			static ClassDescriptor::ClassDescriptors result;
			return result;
		}

		static void initStaticData2()
		{
			staticData2();
		}

		// Returns the global list of class descriptors, created once.
		ClassDescriptor::ClassDescriptors& ClassDescriptor::allClasses()
		{
			static boost::once_flag flag = BOOST_ONCE_INIT;
			boost::call_once(&initStaticData2, flag);
			return staticData2();
		}

		std::vector<ClassDescriptor*>& allClassDescriptors()
		{
			return ClassDescriptor::allClasses();
		}

		static bool compare2(const ClassDescriptor* a, const ClassDescriptor* b)
		{
			return a->name < b->name;
		}

		// Registers a derived class under its base and in the sorted global class list.
		ClassDescriptor::ClassDescriptor(ClassDescriptor& base, const char* name)
		    : Descriptor(name),
		      PropertyContainer(&base),
		      SignalContainer(&base),
		      FunctionContainer(&base),
		      derivedClasses(),
		      base(&base)
		{
			RBXASSERT(!lockedDown);

			boost::recursive_mutex::scoped_lock lock(sync());
			ClassDescriptors::iterator bound =
			    std::lower_bound(base.derivedClasses.begin(), base.derivedClasses.end(), this, compare2);
			base.derivedClasses.insert(bound, this);
			ClassDescriptors::iterator iter = allClasses().begin();
			while (iter != allClasses().end())
			{
				ClassDescriptor* desc = *iter;
				if (Name::compare(this->name, desc->name) < 0)
					break;
				++iter;
			}
			allClasses().insert(iter, this);
		}
	}
}

extern const char* const sAuthoringSettings = "AuthoringSettings";
