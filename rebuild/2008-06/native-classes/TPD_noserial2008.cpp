// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// TypedPropertyDescriptor<T> readValue / writeValue / setStringValue for the runtime-only property types
// FunctionRef, shared_ptr<Instance>, shared_ptr<DescribedBase>, shared_ptr<const vector<shared_ptr<Instance> > >.
// The 2008-06 exe has no vtable (RTTI or otherwise) for any of these four instantiations (rtti_vtable.py finds none),
// so no original bodies exist; LuaBridge2008Instance.cpp explicitly instantiates them and its vtables reference these members.
// INFERRED: these values are never serialized or parsed from text; readValue/writeValue do nothing and setStringValue
// follows the 2008 no-string-form types BrickColor/CoordinateFrame (005eedf0: hasStringValue() then false).
#include "LuaBridge2008/LuaArguments2008.h"
#include "script/ThreadRef.h"
#include "v8tree/Instance.h"
#include "reflection/property.h"
#include <vector>
#include <boost/shared_ptr.hpp>

namespace RBX {
namespace Reflection {

#define TPD_NOSERIAL(T) \
template<> void TypedPropertyDescriptor<T >::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const {} \
template<> void TypedPropertyDescriptor<T >::writeValue(const DescribedBase* instance, XmlElement* element) const {} \
template<> bool TypedPropertyDescriptor<T >::setStringValue(DescribedBase* instance, const std::string& text) const { hasStringValue(); return false; }

TPD_NOSERIAL(Lua::FunctionRef)
TPD_NOSERIAL(boost::shared_ptr<Instance>)
TPD_NOSERIAL(boost::shared_ptr<DescribedBase>)
TPD_NOSERIAL(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >)

}
}
