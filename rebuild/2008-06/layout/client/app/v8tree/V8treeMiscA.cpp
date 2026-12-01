#include "v8tree/Instance.h"
#include "v8datamodel/UserController.h"

namespace RBX {

// INFERRED: explicit instantiation makes the compiler emit the
// `vector deleting destructor'`adjustor{16}' thunk (this -= 16; jmp ...)
// for the secondary-base vtable slot of FactoryProduct<ControllerService,...>.
// The previous failure came from including util/Object.h through two different
// include paths, so only the standard header paths are used now.
template class FactoryProduct<ControllerService, Instance, sControllerService>;

} // namespace RBX

bool RBX::Instance::canAcceptChildren(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
                                      std::vector<boost::shared_ptr<Instance> >::const_iterator last)
{
    for (; first != last; ++first) {
        Instance* child = first->get();
        if (!child || child->contains(this) || child->getParent() == this ||
            (!askAddChild(child) && !child->askSetParent(this)))
            return false;
    }
    return true;
}

namespace RBX {
bool Instance::canAddChild(const Instance* child) const
{
    if (child->contains(this)) return false;
    if (child->parent == this) return false;
    if (askAddChild(child)) return true;
    if (child->askSetParent(this)) return true;
    return false;
}

// 0041f390: canAddChild 0041f340 stays an out-of-line call in the original.
bool Instance::canSetParent(const Instance* newParent) const
{
    return !newParent || newParent->canAddChild(this);
}
}

// readProperties 00557920, readChild 0055b5a0, read 0055b6f0 of v8tree/Instance.cpp. Bodies moved out of the
// NATIVE_APPUNIT558_PENDING block of AppUnit558_2008Instance.cpp (batch 32 measured them IDENTICAL against a header
// that declares them). native-headers/v8tree/Instance.h is read-only and lacks the readProperties/read declarations, so
// this unit overrides it with native-headers/_scratch_instance/v8tree/Instance.h (a copy plus those two lines). When the header
// owner adds the declarations, drop the /I flag and delete _scratch_instance. Without them readChildren's call to readChild is unresolved.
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

// 0041cf60: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "reflection/property.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf3<void,DHTMLWindow,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const &,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,boost::_bi::list4<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,boost::_bi::value<boost::shared_ptr<RBX::Instance> >,boost::reference_wrapper<RBX::Reflection::PropertyDescriptor const >,boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > F;
template boost::function0<void, std::allocator<boost::function_base> >::function0(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
