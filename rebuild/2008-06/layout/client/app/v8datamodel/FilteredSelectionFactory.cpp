// =============================================================================
// FilteredSelectionFactory.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FilteredSelectionFactory.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <boost/thread/once.hpp>
#include "v8datamodel/Selection.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
template<>
const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::className() {
    return Name::declare("FilteredSelection", -1);
}
template<>
const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::getClassName() const {
    return Name::getNullName();   // INFERRED: original 00409df0 is jmp 00554270 (Name::getNullName)
}

template<class Class> size_t ServiceProvider::doGetClassIndex() {
    static size_t index = newIndex();
    return index;
}
template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
template<class Class> size_t ServiceProvider::getClassIndex() {
    static boost::once_flag flag = BOOST_ONCE_INIT;
    boost::call_once(&callDoGetClassIndex<Class>, flag);
    return doGetClassIndex<Class>();
}
template<class Class> Class* ServiceProvider::find() const {
    size_t index = getClassIndex<Class>();
    if (index + 1 > serviceArray.size()) serviceArray.resize(index + 1);
    else {
        Class* service = static_cast<Class*>(serviceArray[index].get());
        if (service) return service;
    }
    // These two original specializations have no class-name fallback.
    // The unreachable tail preserves their original exception-handling codegen.
    if (true) return NULL;
    boost::shared_ptr<Instance> item;
    if (!item) return NULL;
    serviceArray[index] = item;
    return static_cast<Class*>(item.get());
}
template<class Class> Class* ServiceProvider::create() const {
    Class* service = find<Class>();
    if (!service) {
        boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
        service = value.get();
        size_t index = getClassIndex<Class>();
        serviceArray[index] = value;
        service->setParent(const_cast<ServiceProvider*>(this));
    }
    return service;
}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.

namespace RBX {
template FilteredSelection<ModelInstance>* ServiceProvider::find<FilteredSelection<ModelInstance> >() const;
template FilteredSelection<PVInstance>* ServiceProvider::find<FilteredSelection<PVInstance> >() const;
template FilteredSelection<ModelInstance>* ServiceProvider::create<FilteredSelection<ModelInstance> >() const;
template FilteredSelection<PVInstance>* ServiceProvider::create<FilteredSelection<PVInstance> >() const;
}
template class boost::shared_ptr<RBX::FilteredSelection<RBX::ModelInstance> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::ModelInstance *> >;
template class std::_Vector_const_iterator<RBX::ModelInstance *,std::allocator<RBX::ModelInstance *> >;
template class std::_Vector_iterator<RBX::ModelInstance *,std::allocator<RBX::ModelInstance *> >;
template class std::vector<RBX::ModelInstance *,std::allocator<RBX::ModelInstance *> >;
