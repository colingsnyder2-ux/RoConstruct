#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Gyro.h"
#include "v8datamodel/PartInstance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isReadOnly() const
		{
			return getset->isReadOnly();
		}
template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
		}
template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setRefValue(DescribedBase* instance, DescribedBase* value) const
		{
			setValue(instance, dynamic_cast<ReturnType*>(value));
		}
template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setValue(DescribedBase* instance, ReturnType* value) const
		{
			getset->setValue(instance, value);
		}
template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			reinterpret_cast<Local_RefIO_Element*>(element)->setValue(Local_RefIO_Handle(getset->getValue(instance)));
		}
}
template class RBX::Reflection::RefPropDescriptor<RBX::Rocket,RBX::PartInstance>;
