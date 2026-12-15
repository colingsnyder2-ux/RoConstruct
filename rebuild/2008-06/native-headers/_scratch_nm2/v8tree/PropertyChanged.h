#pragma once
#include "reflection/property.h"

namespace RBX {
class Instance;
// Existing donor event declaration; original grid callback observes its descriptor.
class PropertyChanged {
    friend class Instance;
    Reflection::Property property;
public:
    bool getProperty(Reflection::Property*&);
    const Reflection::Property& getProperty() const { return property; }
    const Reflection::PropertyDescriptor& getDescriptor() { return property.getDescriptor(); }
    const Name& getName();
#if NMC==1
    PropertyChanged(const PropertyChanged& o) : property(o.property) {}
#elif NMC==2
    PropertyChanged(const PropertyChanged& o) : property(o.property.getDescriptor(), o.property.getInstance()) {}
#elif NMC==3
    PropertyChanged(const PropertyChanged& o) : property(Reflection::Property(o.property.getDescriptor(), o.property.getInstance())) {}
#else
    PropertyChanged(const PropertyChanged&);
#endif
private:
    PropertyChanged(const Reflection::Property& value)
#if NMV==1
        : property(value) {}
#elif NMV==2
        : property(value.getDescriptor(), value.getInstance()) {}
#else
        : property(Reflection::Property(value.getDescriptor(), value.getInstance())) {}
#endif
};
}
