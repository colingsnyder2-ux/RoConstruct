// Browser-only RBX::Reflection::Property::setValue<T> for the types Replicator::readProperties (004b7a30) sets.
// No recovered unit instantiates setValue<bool> / setValue<int>: native-classes/Fn_004ad1e0.cpp names the bool instance
// without a body, LuaBridge2008Instance.cpp defines the template but instantiates other types. The body is the 2008
// template 004a74c0 (AppUnit49C_2008Streaming.cpp, LuaBridge2008Instance.cpp pass 4): checked dynamic_cast of the
// descriptor to TypedPropertyDescriptor<T>, std::bad_cast on failure, then the getset setValue slot.
#include "reflection/property.h"
#include <typeinfo>

namespace RBX { namespace Reflection {
template<typename T>
void Property::setValue(const T& value)
{
	const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
	if (typed == NULL)
		throw std::bad_cast();
	typed->setValue(getInstance(), value);
}
template void Property::setValue<bool>(const bool&);
template void Property::setValue<int>(const int&);
}}
