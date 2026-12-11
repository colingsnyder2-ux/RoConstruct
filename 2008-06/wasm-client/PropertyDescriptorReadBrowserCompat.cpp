// Browser link adapter for the verified 2008 PropertyDescriptor::read ABI.
#include "reflection/property.h"

namespace RBX { namespace Reflection {
void PropertyDescriptor::read(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    readValue(instance, element, binder);
}
}}
