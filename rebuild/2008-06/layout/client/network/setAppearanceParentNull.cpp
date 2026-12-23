// =============================================================================
// setAppearanceParentNull.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/setAppearanceParentNull.cpp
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

#include "Network/Player.h"
#include "v8tree/Service.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/TimerService.h"
#include "reflection/reflection.h"
#include <stdexcept>

namespace RBX
{
	// Template members the shared headers only declare (the same definitions NetworkPlayer.cpp / Team.cpp use).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	const ServiceProvider* ServiceProvider::findServiceProvider(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider;
			context = context->getParent();
		}
		return NULL;
	}
}

void addChild(const boost::shared_ptr<RBX::ModelInstance>& parent, const boost::shared_ptr<RBX::Instance>& child)
{
	child->setParent(parent.get());
}

void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance)
{
	if (dynamic_cast<RBX::CharacterAppearance*>(instance.get()))
	{
		instance->setParent(parent.get());
	}
	else if (dynamic_cast<RBX::Accoutrement*>(instance.get()))
	{
		instance->setParent(parent.get());
	}
	else
	{
		throw std::runtime_error("Attempt to add a non-CharacterAppearance/Accoutrement object to a character");
	}
}

void setAppearanceParentNull(RBX::Instance* instance)
{
	if (dynamic_cast<RBX::CharacterAppearance*>(instance))
		instance->setParent(NULL);
}

// Out-of-line copies of the header inlines (address taken so this build emits the COMDAT bodies).
size_t (RBX::Instance::*const numChildrenOutOfLine)() const = &RBX::Instance::numChildren;
void (RBX::Network::Player::*const setUnder13OutOfLine)(bool) = &RBX::Network::Player::setUnder13;
void (RBX::Network::Player::*const setSuperSafeChatOutOfLine)(bool) = &RBX::Network::Player::setSuperSafeChat;

template<>
inline bool RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::equalValues(
	const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::TypedPropertyDescriptor(
	RBX::Reflection::ClassDescriptor&, const char*, const char*,
	std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::GetSet>,
	RBX::Reflection::PropertyDescriptor::Functionality);
template boost::shared_ptr<RBX::ModelInstance> boost::shared_dynamic_cast<RBX::ModelInstance, RBX::Instance>(
	const boost::shared_ptr<RBX::Instance>&);

template class RBX::Reflection::PropDescriptor<RBX::Network::Player, std::string>::GetSetImpl<
	std::string (RBX::Network::Player::*)() const, void (RBX::Network::Player::*)(const std::string&)>;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.

template class boost::any::holder<RBX::BrickColor>;
template bool RBX::Reflection::Value::isType<RBX::BrickColor>() const;
template boost::any& boost::any::operator=<RBX::BrickColor>(const RBX::BrickColor&);
template const RBX::BrickColor& boost::any_cast<const RBX::BrickColor&>(const boost::any&);
template RBX::Reflection::Value& RBX::Reflection::Value::operator=<RBX::BrickColor>(const RBX::BrickColor&);
template RBX::Backpack* RBX::Instance::findFirstChildOfType<RBX::Backpack>() const;
template boost::shared_ptr<RBX::Backpack> RBX::Creatable<RBX::Instance>::create<RBX::Backpack>();
template boost::shared_ptr<RBX::TimerService> RBX::Creatable<RBX::Instance>::create<RBX::TimerService>();
template class RBX::DescribedCreatable<RBX::Network::Player, RBX::Instance, RBX::Network::sPlayer>;
template class RBX::Reflection::TypedPropertyDescriptor<bool>;
template class RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >;
template class boost::function0<void,std::allocator<boost::function_base> >;
template class boost::function0<void,std::allocator<void> >;
template class boost::shared_ptr<RBX::Backpack>;
template class boost::shared_ptr<RBX::ModelInstance>;
template class boost::shared_ptr<RBX::TimerService>;
template class boost::weak_ptr<RBX::Instance>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<bool>::GetSet>;
template class std::deque<boost::function<void __cdecl(void),std::allocator<void> >,std::allocator<boost::function<void __cdecl(void),std::allocator<void> > > >;
