// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PropertyGridItems2008.h"
#include "script/Script.h"
#include "CSettingsPropGrid.h"
#include "CPropGrid.h"
#include "v8datamodel/Selection.h"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "v8tree/PropertyChanged.h"

void CPropGrid::addProperty(
    const RBX::Reflection::ClassDescriptor* descriptor, const RBX::Reflection::PropertyDescriptor* property)
{
	if (property->owner != *descriptor)
		return;
	// INFERRED: inline bIsPublic test (bit 0 of the byte at +0x10, 00440e64), the same codegen analog as
	if (!(reinterpret_cast<const unsigned char*>(property)[0x10] & 1))
		return;

	if (const RBX::Reflection::TypedPropertyDescriptor<bool>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<bool>*>(property))
	{
		addItem(new XBoolItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<float>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<float>*>(property))
	{
		addItem(new XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<int>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<int>*>(property))
	{
		addItem(new XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>*>(property))
	{
		addItem(
		    new XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >(
		        typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>*>(property))
	{
		addItem(new XBrickColorItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>*>(property))
	{
		addItem(new Vector3Item(typed, this));
		return;
	}
	if (const RBX::Reflection::EnumPropertyDescriptor* typed =
	        dynamic_cast<const RBX::Reflection::EnumPropertyDescriptor*>(property))
	{
		addItem(new EnumItem(typed, this));
		return;
	}
	if (const RBX::Reflection::RefPropertyDescriptor* typed =
	        dynamic_cast<const RBX::Reflection::RefPropertyDescriptor*>(property))
	{
		addItem(new RefItem(typed, this));
		return;
	}
	if (property == &RBX::Script::prop_EmbeddedSourceCode)
	{
		addItem(new ScriptItem(property, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>*>(property))
	{
		addItem(new TextureItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>*>(property))
	{
		addItem(new SoundItem(typed, this));
		return;
	}
	if (property->hasStringValue())
		addItem(new XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>(property, this));
}

IMPLEMENT_DYNAMIC(CPropGrid, CXTPPropertyGrid)

CPropGrid::CPropGrid() : dataModel(NULL), posted(false), dirty(false)
{
	m_bHelpVisible = FALSE;
}

CPropGrid::~CPropGrid() {}

void CPropGrid::addInstance(boost::shared_ptr<RBX::Instance> instance)
{
	groups.add(instance.get());
	RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::connect(instance, this);
}

void CSettingsPropGrid::addProperty(
    const RBX::Reflection::ClassDescriptor* descriptor, const RBX::Reflection::PropertyDescriptor* property)
{
	if (property->owner != RBX::Instance::classDescriptor())
		CPropGrid::addProperty(descriptor, property);
}

template class CMap<unsigned int, unsigned int, int, int&>;

#pragma float_control(precise, on, push)

IMPLEMENT_DYNAMIC(CSelectionPropGrid, CPropGrid)

CSelectionPropGrid::~CSelectionPropGrid()
{
	setSelection(NULL);
}

void CSelectionPropGrid::onEvent(const RBX::Selection*, RBX::SelectionChanged change)
{
	boost::shared_ptr<RBX::Instance>* p = reinterpret_cast<boost::shared_ptr<RBX::Instance>*>(&change);
	if (p[0])
		addInstance(p[0]);
	if (p[1])
		removeInstance(p[1]);
	boost::recursive_mutex::scoped_lock lock(mutex);
	dirty = true;
	pendingItems.clear();
	requestUpdate();
}

void CSelectionPropGrid::setSelection(RBX::Selection* value)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	if (selection)
	{
		RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::disconnect(selection, this);
		std::for_each(selection->selection->begin(), selection->selection->end(),
		    boost::bind(&CPropGrid::removeInstance, this, _1));
	}
	pendingItems.clear();
	groups.clear();
	selection = RBX::shared_from(value);
	if (selection)
	{
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), boost::bind(&CPropGrid::addInstance, this, _1));
		RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::connect(selection, this);
	}
	dirty = true;
	requestUpdate();
}

#pragma float_control(pop)

#pragma float_control(precise, on, push)

namespace
{
	typedef CLuaHtmlView::Binder Binder;
	typedef CLuaHtmlView::Binder::PropBinding PropBinding;
	typedef RBX::Reflection::PropertyDescriptor PropertyDescriptor;

	typedef boost::_bi::bind_t<bool, boost::_mfi::mf0<bool, Binder>, boost::_bi::list1<boost::_bi::value<Binder*> > >
	    OnChangeCall;
	typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, Binder>,
	    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<Binder> > > >
	    UpdateCall;
	typedef boost::_bi::bind_t<void, void (*)(const PropertyDescriptor*, const PropertyDescriptor&, Binder*),
	    boost::_bi::list3<boost::arg<1>, boost::reference_wrapper<const PropertyDescriptor>,
	        boost::_bi::value<Binder*> > >
	    PropertyChangedCall;
	typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, PropBinding, const std::string*>,
	    boost::_bi::list2<boost::arg<1>, boost::_bi::value<std::string*> > >
	    SetValueCall;
}

void AppUnit428_instantiateFunction0Ctors(const void* onChange, const void* update)
{
	boost::function0<bool, std::allocator<boost::function_base> > a(*static_cast<const OnChangeCall*>(onChange));
	boost::function0<void, std::allocator<boost::function_base> > b(*static_cast<const UpdateCall*>(update));
}

#pragma float_control(pop)

int CPropGrid::OnCreate(LPCREATESTRUCT)
{
	if (Default() == -1)
		return -1;
	SetTheme((XTPPropertyGridPaintTheme)6);
	XTPImageManager()->InternalAddRef();
	SetImageManager(XTPImageManager());
	return 0;
}

void CPropGrid::rebuild(const RBX::Reflection::ClassDescriptor* descriptor)
{
	boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
	std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
	    boost::bind(&CPropGrid::rebuild, this, _1));
	std::for_each(descriptor->RBX::Reflection::PropertyContainer::descriptors_begin(),
	    descriptor->RBX::Reflection::PropertyContainer::descriptors_end(),
	    boost::bind(&CPropGrid::addProperty, this, descriptor, _1));
}

void CPropGrid::onEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	if (!dirty)
	{
		std::map<const RBX::Reflection::PropertyDescriptor*, Item*>::const_iterator found =
		    propertyItems.find(&event.getDescriptor());
		if (found != propertyItems.end())
			pendingItems.insert(found->second);
		requestUpdate();
	}
}

void CPropGrid::removeInstance(boost::shared_ptr<RBX::Instance> instance)
{
	RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::disconnect(instance, this);
	groups.remove(instance.get());
}
