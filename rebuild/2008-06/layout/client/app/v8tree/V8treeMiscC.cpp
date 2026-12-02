// =============================================================================
// V8treeMiscC.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/V8treeMiscC.cpp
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

// readProperties 00557920, readChild 0055b5a0, read 0055b6f0 of v8tree/Instance.cpp. Bodies moved out of the
// NATIVE_APPUNIT558_PENDING block of AppUnit558_2008Instance.cpp (batch 32 measured them IDENTICAL against a header
// that declares them). native-headers/v8tree/Instance.h is read-only and lacks the readProperties/read declarations, so
// this unit overrides it with native-headers/_scratch_instance/v8tree/Instance.h (a copy plus those two lines). When the header
// owner adds the declarations, drop the /I flag and delete _scratch_instance. Without them readChildren's call to readChild is unresolved.
#include "v8tree/Instance.h"
#include "v8xml/XmlElement.h"
#include "v8datamodel/MergeBinder2008.h"  // IReferenceBinder (announceID slot 0)

namespace RBX {

// 00557920
void Instance::readProperties(const XmlElement* container, IReferenceBinder& binder)
{
    for (const XmlElement* i = container->firstChild(); i != NULL; i = i->nextSibling())
        readProperty(i, binder);
}

// 0055b5a0
void Instance::readChild(const XmlElement* childElement, IReferenceBinder& binder)
{
    const Name* className = NULL;
    const XmlAttribute* classAttrib = childElement->findAttribute(tag_class);
    if (classAttrib) {
        if (classAttrib->getValue(className)) {
            boost::shared_ptr<Instance> childInstance = createChild(*className);
            if (childInstance) {
                childInstance->read(childElement, binder);
                if (childInstance)
                    childInstance->setParent(this);
            } else {
                const XmlAttribute* nameRef = childElement->findAttribute(name_referent);
                if (nameRef)
                    binder.announceID(nameRef, NULL);
            }
        }
    }
}

// 0055b6f0
void Instance::read(const XmlElement* element, IReferenceBinder& binder)
{
    const XmlAttribute* nameRef = element->findAttribute(name_referent);
    if (nameRef)
        binder.announceID(nameRef, this);
    if (element->getTag() == tag_Item) {
        const XmlElement* properties = element->findFirstChildByTag(tag_Properties);
        if (properties)
            readProperties(properties, binder);
        readChildren(element, binder);
    } else
        readProperty(element, binder);
}

// 0055b770: static wrapper, `mov ecx, [esp+4]; jmp predelete()` (0055b060)
void Instance::predelete(Instance* instance)
{
    instance->predelete();
}

// 00557640 (shared_ptr argument by value; one result variable so the argument is released at a single epilogue)
bool Instance::isAncestorOf2(boost::shared_ptr<Instance> descendent)
{
    bool result;
    if (!descendent) {
        result = false;
    } else {
        Instance* p = descendent->parent;
        if (p == this)
            result = true;
        else
            result = isAncestorOf(p);
    }
    return result;
}

// 00557890
bool Instance::isDescendentOf2(boost::shared_ptr<Instance> ancestor)
{
    bool result;
    Instance* p = parent;
    if (ancestor.get() == p) {
        result = true;
    } else if (p) {
        result = p->isDescendentOf(ancestor.get());
    } else {
        result = false;
    }
    return result;
}

// 00558970
boost::shared_ptr<Instance> Instance::findFirstChildByName2(std::string findName, bool recursive)
{
    return recursive ? shared_from(findFirstChildByNameRecursive(findName)) : shared_from(findFirstChildByName(findName));
}

// 005581b0
Instance* Instance::findFirstChildByNameRecursive(const std::string& findName) const
{
    Instance* foundChild = findFirstChildByName(findName);
    if (foundChild)
        return foundChild;
    if (!children)
        return NULL;
    const std::vector<boost::shared_ptr<Instance> >& c = *children;
    for (size_t i = 0; i < c.size(); i++) {
        Instance* child = c[i]->findFirstChildByNameRecursive(findName);
        if (child)
            return child;
    }
    return NULL;
}

}

// INFERRED: this is boost::shared_count::shared_count(Instance* p, Creatable<Instance>::Deleter d).
// It allocates an sp_counted_impl_pd block (0x14 bytes: vtable, use_count, weak_count, ptr, deleter).
// On exception it runs the deleter on p and rethrows.

namespace RBX {
    class Instance;
}

struct DeleterStub {
    // INFERRED: empty functor passed by value (occupies one stack dword)
    char pad;
};

struct SharedCountStub {
    void* pi_;
};

struct CountedImplStub {
    const void* const* vtbl;
    int use_count;
    int weak_count;
    RBX::Instance* ptr;
    // deleter is empty; block size is 0x14 (padded by the allocator call)
};

// INFERRED: callee is operator new(0x14); the disassembly shows a single pushed argument.
extern "C" void* fn_006a0920(int size);

// vtable of sp_counted_impl_pd<Instance*, Creatable<Instance>::Deleter>
// INFERRED: unknown global, declared as an array so its address is the vtable pointer.
extern "C" const void* const g_0081987c[];

// RBX::Creatable<RBX::Instance>::Deleter::operator()(Instance*)
extern "C" void __fastcall fn_00405e30(DeleterStub* self, int unusedEdx, RBX::Instance* p);

extern "C" SharedCountStub* __fastcall fn_0045b8c0(SharedCountStub* self, int unusedEdx,
                                                   RBX::Instance* p, DeleterStub d)
{
    self->pi_ = 0;
    try {
        CountedImplStub* impl = (CountedImplStub*)fn_006a0920(0x14);
        if (impl) {
            impl->use_count = 1;
            impl->weak_count = 1;
            impl->vtbl = g_0081987c;
            impl->ptr = p;
        }
        self->pi_ = impl;
    }
    catch (...) {
        fn_00405e30(&d, 0, p);
        throw;
    }
    return self;
}
