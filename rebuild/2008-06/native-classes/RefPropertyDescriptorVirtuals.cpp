#include "reflection/property.h"
#include "reflection/type.h"
#include "reflection/reflection.h"
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>
namespace { void probe0048q2(boost::shared_ptr<RBX::Instance> v) { boost::any a; a = v; } }

namespace RBX {
namespace Reflection {

// The reconstructed Value::operator=<DescribedBase*> instantiates the matching
// Type singleton. The original 2008 client used the shared_ptr<DescribedBase>
// "Object" type instead, but this header's getRefValue() returns a raw
// DescribedBase*, so provide the raw-pointer singleton using the same authentic
// explicit-specialization pattern as AppUnit564_2008Type.cpp (0056ca70).
// dedup: RBX::Reflection::Type::singleton<class RBX::Reflection::DescribedBase *> defined in dup5_client_app_v8tree_enumproperty.obj






bool RefPropertyDescriptor::isWriteOnly() const
{
	// STOPGAP: 2008 body forwards through the typed descriptor's GetSet interface.
	// INFERRED: derived RefPropDescriptor stores getset at +0x1c; target body loads it there.
	typedef TypedPropertyDescriptor<DescribedBase*>::GetSet GetSet;
	const GetSet* getset = *reinterpret_cast<const GetSet* const*>(reinterpret_cast<const char*>(this) + 0x1c);
	return getset->isWriteOnly();
}

void RefPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const
{
    value = getRefValue(instance);
}

void RefPropertyDescriptor::setVariant(RBX::Reflection::DescribedBase* instance, const RBX::Reflection::Value& value) const
{
	boost::shared_ptr<RBX::Reflection::DescribedBase> ref = value.get<boost::shared_ptr<RBX::Reflection::DescribedBase> >();
	setRefValue(instance, ref.get());
}

// 005defb0 FOLDED (openrbx reflection/property.h inline body).
std::string RefPropertyDescriptor::getStringValue(const DescribedBase* instance) const
{
    return PropertyDescriptor::getStringValue(instance);
}

// 004ab720 FOLDED (openrbx reflection/property.h inline body).
bool RefPropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& value) const
{
    hasStringValue();
    return false;
}

}
}
