// =============================================================================
// CPropGrid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CPropGrid.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "PropertyGridItems2008.h"
#include "script/Script.h"
#include "v8datamodel/DataModel.h"
#include <algorithm>
#include <functional>
#include "CPropGrid.h"
#include "v8tree/Instance.h"

void CPropGrid::addProperty(const RBX::Reflection::ClassDescriptor* descriptor,
	const RBX::Reflection::PropertyDescriptor* property)
{
	if (property->owner != *descriptor)
		return;
	// INFERRED: inline bIsPublic test (bit 0 of the byte at +0x10, 00440e64), the same codegen analog as
	if (!(reinterpret_cast<const unsigned char*>(property)[0x10] & 1))
		return;

	if (const RBX::Reflection::TypedPropertyDescriptor<bool>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<bool>*>(property)) {
		addItem(new XBoolItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<float>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<float>*>(property)) {
		addItem(new XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<int>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<int>*>(property)) {
		addItem(new XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>*>(property)) {
		addItem(new XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>*>(property)) {
		addItem(new XBrickColorItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>*>(property)) {
		addItem(new Vector3Item(typed, this));
		return;
	}
	if (const RBX::Reflection::EnumPropertyDescriptor* typed =
		dynamic_cast<const RBX::Reflection::EnumPropertyDescriptor*>(property)) {
		addItem(new EnumItem(typed, this));
		return;
	}
	if (const RBX::Reflection::RefPropertyDescriptor* typed =
		dynamic_cast<const RBX::Reflection::RefPropertyDescriptor*>(property)) {
		addItem(new RefItem(typed, this));
		return;
	}
	if (property == &RBX::Script::prop_EmbeddedSourceCode) {
		addItem(new ScriptItem(property, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>*>(property)) {
		addItem(new TextureItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* typed =
		dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>*>(property)) {
		addItem(new SoundItem(typed, this));
		return;
	}
	if (property->hasStringValue())
		addItem(new XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>(property, this));
}

// ---- merged from CPropGrid_2.cpp ----
IMPLEMENT_DYNAMIC(CPropGrid, CXTPPropertyGrid)

CPropGrid::CPropGrid() : dataModel(NULL), posted(false), dirty(false)
{
    m_bHelpVisible = FALSE;
}

CPropGrid::~CPropGrid()
{
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Listener<RBX::Instance,RBX::PropertyChanged>;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Reflection::ClassDescriptor const * const,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,CPropGrid::Item *> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<void * const,void *> > >;
template class std::_Tmap_traits<RBX::Reflection::ClassDescriptor const *,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >,std::less<RBX::Reflection::ClassDescriptor const *>,std::allocator<std::pair<RBX::Reflection::ClassDescriptor const * const,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > >,0>;
template class std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,CPropGrid::Item *,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,CPropGrid::Item *> >,0>;
template class std::_Tmap_traits<void *,void *,std::less<void *>,std::allocator<std::pair<void * const,void *> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Reflection::ClassDescriptor const *,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >,std::less<RBX::Reflection::ClassDescriptor const *>,std::allocator<std::pair<RBX::Reflection::ClassDescriptor const * const,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,CPropGrid::Item *,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,CPropGrid::Item *> >,0> >;
template class std::_Tree<std::_Tmap_traits<void *,void *,std::less<void *>,std::allocator<std::pair<void * const,void *> >,0> >;
template class std::_Vector_val<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::ClassDescriptor const *,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >,std::less<RBX::Reflection::ClassDescriptor const *>,std::allocator<std::pair<RBX::Reflection::ClassDescriptor const * const,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,CPropGrid::Item *,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,CPropGrid::Item *> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<void *,void *,std::less<void *>,std::allocator<std::pair<void * const,void *> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::Reflection::ClassDescriptor const * const,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > >;
template class std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,CPropGrid::Item *> >;
template class std::allocator<std::pair<void * const,void *> >;
template class std::map<RBX::Reflection::ClassDescriptor const *,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >,std::less<RBX::Reflection::ClassDescriptor const *>,std::allocator<std::pair<RBX::Reflection::ClassDescriptor const * const,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > > >;
template class std::map<RBX::Reflection::PropertyDescriptor const *,CPropGrid::Item *,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,CPropGrid::Item *> > >;
template class std::map<void *,void *,std::less<void *>,std::allocator<std::pair<void * const,void *> > >;

void CPropGrid::addInstance(boost::shared_ptr<RBX::Instance> instance)
{
	groups.add(instance.get());
	RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::connect(instance, this);
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Vector_const_iterator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *,
    std::allocator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *,
    std::allocator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *,
    std::allocator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *> >;
