#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "reflection/property.h"
#include "Network/NetworkSettings.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<class T> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); }
template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
template<class T> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }
}
template class RBX::Reflection::TypedPropertyDescriptor<RBX::NetworkSettings::PhysicsReceiveMethod>;
