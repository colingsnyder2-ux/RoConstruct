// =============================================================================
// TypedPropertiesBatchB2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/TypedPropertiesBatchB.cpp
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

// 2008-06 native TypedPropertiesBatchB2008 (inactive): TypedPropertyDescriptor<T>::isWriteOnly / getVariant / setVariant
// for value types that no other native unit instantiates (donor-free trial, rebuild/2008-06/out/donorfree/
// report-all-native.json). Only types the 2008 exe has a TypedPropertyDescriptor<T> RTTI class for: enum and raw
// pointer properties use EnumPropDescriptor / RefPropDescriptor there, so their TypedPropertyDescriptor references
// come from the native headers, not from 2008 code. Same generic bodies as G3DTypedProperties2008.cpp / ReflectionTypedProperties2008.cpp.
#include "reflection/type.h"
#include "reflection/property.h"
#include "util/MeshId.h"
#include "v8datamodel/BrickColor.h"
#include "script/ThreadRef.h"
#include <vector>
#include <boost/shared_ptr.hpp>
namespace RBX { namespace Reflection {
template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
template<class T> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); }
template<class T> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }
#define INSTANTIATE(T) template bool TypedPropertyDescriptor<T>::isWriteOnly() const; template void TypedPropertyDescriptor<T>::getVariant(const DescribedBase*,Value&) const; template void TypedPropertyDescriptor<T>::setVariant(DescribedBase*,const Value&) const;
INSTANTIATE(RBX::MeshId)
INSTANTIATE(RBX::BrickColor)
// removed: 2008 exe has no vtable for this TPD (RTTI TD only, no COL)
// removed: 2008 exe has no vtable for this TPD (RTTI TD only, no COL)
// removed: 2008 exe has no vtable for this TPD (RTTI TD only, no COL)
typedef boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > > InstancesRef;
// removed: 2008 exe has no vtable for this TPD (RTTI TD only, no COL)
#undef INSTANTIATE
}}
