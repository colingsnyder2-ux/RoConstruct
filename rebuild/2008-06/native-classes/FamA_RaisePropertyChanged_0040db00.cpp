// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_famA /I{headers}
// 2008-06 Instance::raisePropertyChanged 0040db00 (inactive). Body per the donor Instance.h; needs the scratch Instance.h
// declaring event_propertyChanged (00973f48) and unit-local inline Property/PropertyChanged copy ctors (see NotifierRaiseTemplatesB2008.cpp).
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
namespace RBX {
inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}
inline PropertyChanged::PropertyChanged(const PropertyChanged& other) : property(other.property) {}
void Instance::raisePropertyChanged(const Reflection::PropertyDescriptor& descriptor) {
    PropertyChanged event(Reflection::Property(descriptor, this));
    Notifier<Instance, PropertyChanged>::raise(event);
    if (!event_propertyChanged.empty(this)) event_propertyChanged.fire(this, &descriptor);
    Instance* p = parent;
    if (p) p->onChildChanged(this, event);
}
}
