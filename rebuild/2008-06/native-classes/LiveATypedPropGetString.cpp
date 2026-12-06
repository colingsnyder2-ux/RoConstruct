// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// TypedPropertyDescriptor<T>::getStringValue for the three descriptor types that have no string form (hasStringValue() is false):
// Lua::FunctionRef, shared_ptr<Instance> and shared_ptr<const vector<shared_ptr<Instance>>>. Live undefs from
// LuaBridge2008Instance / ScriptContext vtables. INFERRED: the donor RefPropertyDescriptor pattern (reflection.h) forwards to
// the base PropertyDescriptor::getStringValue; no exe body for these three was recovered.
#include "reflection/property.h"
#include "script/ThreadRef.h"
#include "v8tree/Instance.h"
#include <vector>

namespace RBX
{
	namespace Reflection
	{
#define NOSTRING(T) \
		template<> std::string TypedPropertyDescriptor<T>::getStringValue(const DescribedBase* instance) const \
		{ \
			return PropertyDescriptor::getStringValue(instance); \
		}
		NOSTRING(Lua::FunctionRef)
		NOSTRING(boost::shared_ptr<Instance>)
		NOSTRING(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >)
	}
}
