// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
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
