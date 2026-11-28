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
#include "v8datamodel/Value.h"
#include "v8tree/Instance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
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
template class RBX::Reflection::RefPropDescriptor<RBX::ObjectValue,RBX::Instance>;
