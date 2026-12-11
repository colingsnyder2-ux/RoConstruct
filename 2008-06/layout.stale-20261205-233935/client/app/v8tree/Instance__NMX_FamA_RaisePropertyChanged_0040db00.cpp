// =============================================================================
// Instance__NMX_FamA_RaisePropertyChanged_0040db00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__NMX_FamA_RaisePropertyChanged_0040db00.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
namespace RBX
{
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
