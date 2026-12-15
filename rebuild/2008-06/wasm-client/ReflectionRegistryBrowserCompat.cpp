// Browser replacement for native-classes/ReflectionRegistry.cpp (same exports, populated registries).
// The native unit's accessors return function-static vectors that nothing fills: the linked ClassDescriptor constructor
// (ClassDescriptorCtor2008.cpp) does not push into a global list, and PropertyDescriptor registers through
// MemberDescriptorContainer<PropertyDescriptor>::declare, which inserts into that template's own allDescriptors()
// (name-sorted, member.h:163; the 2008 exe's 004a7ca0 static vector at 970fe8 is that same per-T static). With both
// empty, DescriptorDictionary<T> (Replicator::classNames/propNames, built from these lists) stayed empty and the
// ID_DICTIONARIES exchange (OnReceive 004b8c20) desynchronised.
//   allPropertyDescriptors(): the real per-T registry (private static, reached through a private->public include).
//   allClassDescriptors(): every class under rootDescriptor() (derivedClasses tree), sorted by name like the 2008 list
//   (AutoRecover_005708f0.cpp inserts by Name::compare). Rebuilt only when the count changes so the
//   begin()/end() pair the dictionary constructor takes from two calls stays valid.
#include <vector>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <typeinfo>
#define private public
#include "reflection/object.h"
#include "reflection/property.h"
#undef private

namespace RBX { namespace Reflection {
	long propertyRegistryOnce;                       // 00971004

	std::vector<PropertyDescriptor*>& allPropertyDescriptors()
	{
		return MemberDescriptorContainer<PropertyDescriptor>::allDescriptors();
	}
	void initPropertyRegistry() { allPropertyDescriptors(); }

	static bool byName(ClassDescriptor* a, ClassDescriptor* b)
	{
		return Name::compare(const_cast<Name&>(a->name), const_cast<Name&>(b->name)) < 0;
	}
	static void collect(const ClassDescriptor& c, std::vector<ClassDescriptor*>& out)
	{
		for (std::vector<ClassDescriptor*>::const_iterator i = c.derivedClasses_begin(); i != c.derivedClasses_end(); ++i)
		{
			out.push_back(*i);
			collect(**i, out);
		}
	}
	std::vector<ClassDescriptor*>& allClassDescriptors()
	{
		static std::vector<ClassDescriptor*> all;
		std::vector<ClassDescriptor*> now;
		collect(ClassDescriptor::rootDescriptor(), now);
		if (now.size() != all.size())
		{
			std::stable_sort(now.begin(), now.end(), byName);
			all.swap(now);
		}
		return all;
	}
}}
