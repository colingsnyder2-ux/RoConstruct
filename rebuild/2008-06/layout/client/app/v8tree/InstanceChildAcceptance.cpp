// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/MergeBinder2008.h"
#include "v8tree/Instance.h"
#include "util/Name.h"
#include "v8xml/XmlElement.h"
#include "reflection/reflection.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "reflection/property.h"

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
// NATIVE_APPUNIT558_PENDING block of AppUnit558_2008Instance.cpp (measured them IDENTICAL against a header
// owner adds the declarations, drop the /I flag and delete variants/instance. Without them readChildren's call to readChild is unresolved.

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

// 0041cf60: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]

typedef boost::_bi::bind_t<void,boost::_mfi::mf3<void,DHTMLWindow,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const &,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,boost::_bi::list4<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,boost::_bi::value<boost::shared_ptr<RBX::Instance> >,boost::reference_wrapper<RBX::Reflection::PropertyDescriptor const >,boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > F;
template boost::function0<void, std::allocator<boost::function_base> >::function0(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* instance) const
		{
			return getset->getValue(instance); // as RefPropDescriptorMembers.cpp; no unit emitted the <Instance, Instance> getValue
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template Instance* RefPropDescriptor<Instance, Instance>::getValue(const DescribedBase*) const;
		template bool RefPropDescriptor<Instance, Instance>::equalValues(const DescribedBase*, const DescribedBase*) const;
	}
}

namespace RBX
{
	// INFERRED: 00491760 builds the InstanceHandle through the out-of-line ctor 00594e00 (thiscall, one stack arg) directly
	struct Local_RefIO_Handle
	{
		void* ptr;
		void* count;
		Local_RefIO_Handle(Instance*);
		Local_RefIO_Handle(const Local_RefIO_Handle&);   // never defined: elided
		~Local_RefIO_Handle() {}
	};
	struct Local_RefIO_NameValue { void setValue(Local_RefIO_Handle); };
	// INFERRED: 00491760 adds 0x10 (no null test) to reach XmlNameValuePair inside XmlElement before the member call.
	struct Local_RefIO_Pad { char pad[0x10]; };
	struct Local_RefIO_Element : Local_RefIO_Pad, Local_RefIO_NameValue {};
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			reinterpret_cast<Local_RefIO_Element*>(element)->setValue(Local_RefIO_Handle(getset->getValue(instance)));
		}

		template void RefPropDescriptor<Instance, Instance>::writeValue(const DescribedBase*, XmlElement*) const;

	}
}

#pragma comment(linker, "/alternatename:??0Local_RefIO_Handle@RBX@@QAE@PAVInstance@1@@Z=_fn_00594e00")
#pragma comment(linker, "/alternatename:?setValue@Local_RefIO_NameValue@RBX@@QAEXULocal_RefIO_Handle@2@@Z=_fn_004915e0")
