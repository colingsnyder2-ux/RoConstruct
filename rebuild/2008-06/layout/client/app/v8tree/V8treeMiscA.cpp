#include "v8tree/Instance.h"

namespace RBX {
bool Instance::contains(const Instance* child) const {
    while (child) {
        if (child == this) return true;
        child = child->getParent();
    }
    return false;
}
}

// 2008-06 native (inactive): Instance::isAncestorOf 004c9c50, signalDescendentAdded 00558220 and signalDescendentRemoving
// 00558370. Same shape as the 2007 donor Instance.cpp:343/364 (read for evidence only): walk from the new/old parent up to the
// first ancestor that is also an ancestor of the other parent, notifying each, then recurse into the children.

namespace RBX
{
	bool Instance::isAncestorOf(const Instance* descendent) const
	{
		if (descendent)
		{
			do
			{
				descendent = descendent->parent;
				if (descendent == this)
					return true;
			} while (descendent);
		}
		return false;
	}

	void Instance::signalDescendentAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == oldParent || p->isAncestorOf(oldParent))
				break;
			p->onDescendentAdded(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();
		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end(); iter++)
				signalDescendentAdded((*iter).get(), beginParent, oldParent);
		}
	}

	void Instance::signalDescendentRemoving(const boost::shared_ptr<Instance>& instance, Instance* beginParent, Instance* newParent)
	{
		for (Instance* p = beginParent; p != NULL; p = p->parent)
		{
			if (p == newParent || p->isAncestorOf(newParent))
				break;
			p->onDescendentRemoving(instance);
		}

		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = instance->children.read();
		if (c)
		{
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end(); iter++)
				signalDescendentRemoving(*iter, beginParent, newParent);
		}
	}
}

// 2008-06 native Value::convert<T> numeric specializations of the reflection unit in 00564000..00570000 (inactive).
// Built /Ob1 like the committed SoundValueConvertFloat.cpp (convert<float> 0056ed00, counted there): each one checks
// the held type against the other numeric types in the order the target compares type descriptors, stores the
// converted value, sets the Type singleton and falls through to genericConvert<T> (tail call).
#include "reflection/type.h"
#include "G3D/g3dmath.h"
#include "G3D/Vector3.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "G3D/CoordinateFrame.h"
#include "v8datamodel/BrickColor.h"
#include "util/ContentProvider.h"

namespace RBX
{
	namespace Reflection
	{
		// 0056ea60: float (0092bedc, G3D::iRound -> fld/fistp), double (0092bee8), bool (00929644); singleton<int> 0056cbc0
		template<>
		int& Value::convert<int>()
		{
			if (isType<float>())
			{
				value = G3D::iRound(boost::any_cast<float>(value));
				_type = &Type::singleton<int>();
			}
			if (isType<double>())
			{
				value = G3D::iRound(boost::any_cast<double>(value));
				_type = &Type::singleton<int>();
			}
			if (isType<bool>())
			{
				value = (int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<int>();
			}
			return genericConvert<int>();
		}

		// 0056ebb0: int (0092bed0), float (fcomp against 0.0f), double; singleton<bool> 0056cc30
		template<>
		bool& Value::convert<bool>()
		{
			if (isType<int>())
			{
				value = boost::any_cast<int>(value) != 0;
				_type = &Type::singleton<bool>();
			}
			if (isType<float>())
			{
				value = boost::any_cast<float>(value) != 0.0f;
				_type = &Type::singleton<bool>();
			}
			if (isType<double>())
			{
				value = boost::any_cast<double>(value) != 0.0;
				_type = &Type::singleton<bool>();
			}
			return genericConvert<bool>();
		}

		// 0056ee50: int, bool, float; singleton<double> 0056cd10
		template<>
		double& Value::convert<double>()
		{
			if (isType<int>())
			{
				value = (double)boost::any_cast<int>(value);
				_type = &Type::singleton<double>();
			}
			if (isType<bool>())
			{
				value = (double)(int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<double>();
			}
			if (isType<float>())
			{
				value = (double)boost::any_cast<float>(value);
				_type = &Type::singleton<double>();
			}
			return genericConvert<double>();
		}
		// 0056efa0..0056efe0: one-instruction forwarders (jmp genericConvert<T> 0056d890 / 0056d9b0 / 0056dae0 /
		// 0056dc00 / 0056dd20)
		template<>
		G3D::Vector3& Value::convert<G3D::Vector3>()
		{
			return genericConvert<G3D::Vector3>();
		}

		template<>
		G3D::CoordinateFrame& Value::convert<G3D::CoordinateFrame>()
		{
			return genericConvert<G3D::CoordinateFrame>();
		}

		template<>
		G3D::Vector2int16& Value::convert<G3D::Vector2int16>()
		{
			return genericConvert<G3D::Vector2int16>();
		}

		template<>
		G3D::Color3& Value::convert<G3D::Color3>()
		{
			return genericConvert<G3D::Color3>();
		}

		template<>
		BrickColor& Value::convert<BrickColor>()
		{
			return genericConvert<BrickColor>();
		}

		// 0056eff0: a held std::string (0092bef8) becomes ContentId(string) (00615440); singleton<ContentId> 0056cd80;
		// then genericConvert<ContentId> 0056de80
		template<>
		ContentId& Value::convert<ContentId>()
		{
			if (isType<std::string>())
			{
				value = ContentId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<ContentId>();
			}
			return genericConvert<ContentId>();
		}
	}
}

// 2008-06 native ReflectionTypedProperties2008 (inactive): TypedPropertyDescriptor<T> members for the remaining value
// types (std::string, TextureId, ContentId, double), same shape as SoundTypedProperties.cpp / G3DTypedProperties2008.cpp.
#include "util/TextureId.h"
#include "reflection/property.h"
#include <string>

namespace RBX { namespace Reflection {
template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
template<class T> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); }
template<class T> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }
#define INSTANTIATE(T) template bool TypedPropertyDescriptor<T>::isWriteOnly() const; template void TypedPropertyDescriptor<T>::getVariant(const DescribedBase*,Value&) const; template void TypedPropertyDescriptor<T>::setVariant(DescribedBase*,const Value&) const;
INSTANTIATE(std::string)
INSTANTIATE(TextureId)
INSTANTIATE(ContentId)
INSTANTIATE(double)
#undef INSTANTIATE
}}

// 2008-06 native TypedPropertyDescriptor<T> explicit specializations (readValue / writeValue / getStringValue /
// setStringValue) for bool, int, float, std::string, Vector2int16, Vector3 and SoundId (inactive). Names from the
// identity registry; bodies byte-proved by the named lane (native_placeholder_llm.py --named).
#include "v8xml/XmlElement.h"
#include "util/Sound.h"

// 0056e6e0
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<bool>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    if (!element->isXsiNil())
    {
        bool value;
        if (element->getValue(value))
            getset->setValue(instance, value);
    }
}

}
}

// 0056e310
namespace RBX {
namespace Reflection {

template<>
std::string TypedPropertyDescriptor<G3D::Vector3>::getStringValue(const DescribedBase* instance) const
{
    return StringConverter<G3D::Vector3>::convertToString(getValue(instance));
}

} // namespace Reflection
} // namespace RBX

// 005b8150
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<RBX::Soundscape::SoundId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    if (!element->isXsiNil())
    {
        RBX::Soundscape::SoundId value;
        if (element->getValue(value))
        {
            RBX::Soundscape::SoundId copy(value);
            setValue(instance, copy);
        }
    }
}

}
}

// 0056e1c0
namespace RBX {
namespace Reflection {

template<>
bool TypedPropertyDescriptor<float>::setStringValue(DescribedBase* instance, const std::string& text) const
{
    float value;
    if (StringConverter<float>::convertToValue(text, value))
    {
        getset->setValue(instance, value);
        return true;
    }
    return false;
}

}
}

// 0056e550
namespace RBX {
namespace Reflection {

bool TypedPropertyDescriptor<G3D::Vector2int16>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	G3D::Vector2int16 value(0, 0);
	if (StringConverter<G3D::Vector2int16>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

}
}

// 0056e3a0
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		const XmlElement* xElement = element->findFirstChildByTag(tag_X);
		const XmlElement* yElement = element->findFirstChildByTag(tag_Y);
		int x;
		int y;
		xElement->getValue(x);
		yElement->getValue(y);
		setValue(instance, G3D::Vector2int16((G3D::int16)x, (G3D::int16)y));
	}
}

}
}

// 0056e0c0
namespace RBX {
namespace Reflection {

template<>
std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* object) const
{
	return getValue(object);
}

}
}

// 0056e430
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* x = element->addChild(tag_X);
	XmlElement* y = element->addChild(tag_Y);
	G3D::Vector2int16 value = getValue(instance);
	x->setValue((int)value.x);
	y->setValue((int)value.y);
}

}
}

// 0056e7e0
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<int>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    if (!element->isXsiNil())
    {
        int value;
        if (element->getValue(value))
            getset->setValue(instance, value);
    }
}

}
}

// 0056e900
namespace RBX {
namespace Reflection {

template<>
void TypedPropertyDescriptor<G3D::Vector3>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* x = element->addChild(tag_X);
	XmlElement* y = element->addChild(tag_Y);
	XmlElement* z = element->addChild(tag_Z);
	G3D::Vector3 value = getValue(instance);
	x->setValue(value.x);
	y->setValue(value.y);
	z->setValue(value.z);
}

}
}

// 005599d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "boost/cast.hpp"

template RBX::Instance* __cdecl boost::polymorphic_cast<RBX::Instance*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);

// 2008-06 native Notifier<Class, Event>::raise(Event, Listener*) const instances of Instance and ServiceProvider (inactive):
// the try { listener->onEvent((Class*)this, event) } catch (std::exception&) body of util/Events.h (read-only), with the
// by-value event copied inline.
//   Notifier<Instance, ChildAdded>        00557a00 (event: shared_ptr<Instance>, v8tree/InstanceEvents.h)
//   Notifier<Instance, ChildRemoved>      00557b20 (event layout equal to ChildAdded: the same 280-byte body)
//   Notifier<Instance, DescendantRemoving> 00557c40 (two shared_ptrs, AppUnit558_2008/InstanceDescendantRemoving2008.h)
//   Notifier<ServiceProvider, ServiceRemoving> 005727d0 (event: shared_ptr<Instance>, v8tree/Service.h)
// and the listener-loop raise(Event) const throw() overloads (RaiseRange over the listeners, inline event copy, no EH
// frame), 205 B each:
//   Notifier<Instance, ChildAdded>::raise(ChildAdded)           005584c0 (calls 00557a00)
//   Notifier<Instance, ChildRemoved>::raise(ChildRemoved)       00558590 (calls 00557b20)
//   Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded) 005728f0 (registry name; calls the COMDAT-folded
//     listener raise 005727d0, which the registry names after ServiceRemoving)
#include "v8tree/InstanceEvents.h"
#include "v8tree/Service.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"

namespace RBX
{
	// INFERRED: v8tree/Instance.h only forward-declares ChildRemoved; 00557b20 is byte-identical to the ChildAdded raise, so
	// the event is the same single shared_ptr<Instance>.
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(const ChildRemoved& other) : child(other.child) {}
	};

	// The shared headers declare these copy constructors (004116f0 for ChildAdded) without a body; the raise bodies copy the
	// event inline, so the defaults are defined here.
	ChildAdded::ChildAdded(const ChildAdded& other) : child(other.child) {}
	ServiceRemoving::ServiceRemoving(const ServiceRemoving& other) : service(other.service) {}
	ServiceAdded::ServiceAdded(const ServiceAdded& other) : service(other.service) {}

	template void Notifier<Instance, ChildAdded>::raise(ChildAdded, Listener<Instance, ChildAdded>*) const;
	template void Notifier<Instance, ChildRemoved>::raise(ChildRemoved, Listener<Instance, ChildRemoved>*) const;
	template void Notifier<Instance, DescendantRemoving>::raise(DescendantRemoving, Listener<Instance, DescendantRemoving>*) const;
	template void Notifier<ServiceProvider, ServiceRemoving>::raise(ServiceRemoving, Listener<ServiceProvider, ServiceRemoving>*) const;

	template void Notifier<Instance, ChildAdded>::raise(ChildAdded) const throw();             // 005584c0
	template void Notifier<Instance, ChildRemoved>::raise(ChildRemoved) const throw();         // 00558590
	template void Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded) const throw(); // 005728f0
}

// 0040dd60 ?create@Creator@?$FactoryProduct@VClass@Metadata@Reflection@RBX@@VItem@234@$1?sClass@234@3PADA@RBX@@UBE?AV?$shared_ptr@V: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Class, RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sClass>::Creator::create() const;

// 2008-06 BoundFuncDesc<_, _, 2> constructors at 00559cb0 (RBX::Instance) and 00579360 (RBX::DataModel).
// C2995 showed reflection/reflection.h already defines the constructor body, so this file must not redefine it.
// The constructors are emitted by explicitly instantiating the two descriptor classes.
#include "reflection/reflection.h"
#include "v8datamodel/DataModel.h"
#include <boost/shared_ptr.hpp>

namespace RBX
{
	namespace Reflection
	{
		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(std::string, bool), 2>;
		template class BoundFuncDesc<RBX::DataModel, std::string(std::string, bool), 2>;
		// 00579990 execute (vtable 0083008c slot 1, RTTI .?AV?$BoundFuncDesc@VDataModel@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@):
		// dynamic_cast<DataModel*> (type descriptor 0092e8a0) then the bound void() member call through +0x38/+0x3c.
		template class BoundFuncDesc<RBX::DataModel, void(), 0>;
	}
}
