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

namespace RBX {
bool Instance::contains(const Instance* child) const {
    while (child) {
        if (child == this) return true;
        child = child->getParent();
    }
    return false;
}
}

// 2008-06 native RBX::Instance::findChildIndex 00558ac0 (inactive). Called on the parent by LocalBackpackItem::render2d
// 005fb900 and BackpackItem render 005d05d0: the index of `child` in the children vector (+0x108), found by comparing
// shared_ptr<Instance> (the child's shared_from_this, enable_shared_from_this base +0xe4).
#include <algorithm>

namespace RBX
{
	int Instance::findChildIndex(const Instance* child) const
	{
		const std::vector<boost::shared_ptr<Instance> >& all = *children;
		std::vector<boost::shared_ptr<Instance> >::const_iterator it = std::find(all.begin(), all.end(), const_cast<Instance*>(child)->shared_from_this());
		return it - all.begin();
	}
}

#include "v8xml/XmlElement.h"

void RBX::Instance::readProperty(const XmlElement* element, IReferenceBinder& binder)
{
    const Name* name = NULL;
    if (const XmlAttribute* attribute = element->findAttribute(name_name)) {
        if (attribute->getValue(name)) {
            Reflection::PropertyIterator property = findProperty(*name);
            if (property != properties_end())
                (*property).read(element, binder);
        }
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

// 0059b650: Value::get<G3D::Color3>() const (registry placeholder func_0059b650). The file name is historical: the
// body was first attributed to get<Vector3>, but 0059b650 compares the held type against typeid 009463a4
// '??_R0?AVColor3@G3D@@@8' and calls any_cast<const Color3&> 0059a880 (typeid 009463a4) and convert<Color3> 0056efd0
// (jmp genericConvert<Color3> 0056dc00). The exact Value::get<Vector3> 0059b730 (typeid 00946364) lives in
// Inferred_0056f0b0.cpp, which holds the generic Value::get<T> template (type.h declares it only).
// Caller: TypedPropertyDescriptor<Color3>::setVariant (call at 0059b8e6; Vector3 twin calls 0059b730 at 0059b916).
#include "util/Utilities.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "reflection/type.h"

namespace RBX {
namespace Reflection {

// 0059b650 ??$get@VColor3@G3D@@@Value@Reflection@RBX@@QBE?AVColor3@G3D@@XZ
// Same shape as the generic get<T> in Inferred_0056f0b0.cpp (which no longer instantiates Color3, so the body is
// defined once): the stored value when the type matches, else convert<Color3>() on a copy.
template<>
G3D::Color3 Value::get<G3D::Color3>() const
{
	if (isType<G3D::Color3>())
		return boost::any_cast<const G3D::Color3&>(value);

	Value copy(*this);
	return copy.convert<G3D::Color3>();
}

}
}

// Reflection-unit instances of boost::any_cast<Vector3> that this file proved before it became the Color3 instance:
// 0056dfe0 any_cast<Vector3>(const any&) by value (called from Value::convert<std::string> at 0056f2d5; that unit
// declares the specialization out of line, so it never emits the body) and 0056c6d0 any_cast<Vector3>(any*)
// (called from genericConvert<Vector3> at 0056d930).
template G3D::Vector3 boost::any_cast<G3D::Vector3>(const boost::any&);
template G3D::Vector3* boost::any_cast<G3D::Vector3>(boost::any*);

// 0056e080: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/reflection.h"

namespace boost {

template<>
shared_ptr<RBX::Reflection::DescribedBase> __cdecl static_pointer_cast<RBX::Reflection::DescribedBase, RBX::Instance>(const shared_ptr<RBX::Instance>& r)
{
	return shared_ptr<RBX::Reflection::DescribedBase>(r, boost::detail::static_cast_tag());
}

}

// 0056f3b0: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {
class Instance;
namespace Reflection {
class DescribedBase;
}
}

// 0056e080 is boost::static_pointer_cast<DescribedBase, Instance> (TmplInst_0056e080.cpp / Inferred_0056e080.cpp), called
// out of line by 0056f3b0 (push source, push result slot, add esp 8).

namespace RBX {
namespace Reflection {

template<>
boost::shared_ptr<DescribedBase>& Value::convert<boost::shared_ptr<DescribedBase> >()
{
	typedef boost::shared_ptr<DescribedBase> Shared;
	typedef boost::shared_ptr<Instance> SourceShared;
	if (isType<void>()) {
		value = Shared();
		_type = &Type::singleton<Shared>();
	}
	if (isType<SourceShared>()) {
		SourceShared* source = boost::any_cast<SourceShared>(&value);
		if (source)
			value = boost::static_pointer_cast<DescribedBase>(*source);
		else
			value = Shared();
		_type = &Type::singleton<Shared>();
	}
	Shared* result = boost::any_cast<Shared>(&value);
	if (!result)
		throw std::runtime_error("Unable to cast value to Object");
	return *result;
}

}
}

// 00597bd0 ?setStringValue@?$TypedPropertyDescriptor@VTextureId@RBX@@@Reflection@RBX@@UBE_NPAVDescribedBase@23@AB...
// (registry identity-closure; flags/includes copied from Inferred_00597f30.cpp, the TextureId setVariant sibling).
// Body: default TextureId (basic_string ctor + Name::getNullName 00554270), StringConverter<TextureId>::convertToValue
// (00597480, COMDAT-folded with the SoundId converter), getset (+0x18) vtable slot 3 setValue, `ret 8`.
#include "util/TextureId.h"
#include "util/Name.h"

namespace RBX {
namespace Reflection {

// 00597bd0
template<>
bool TypedPropertyDescriptor<TextureId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	TextureId value;
	if (StringConverter<TextureId>::convertToValue(text, value))
	{
		setValue(instance, value);
		return true;
	}
	return false;
}

}
}
