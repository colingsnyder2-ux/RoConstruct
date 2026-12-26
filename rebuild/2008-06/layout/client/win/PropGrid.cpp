// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PropertyGridItems2008.h"
#include "v8datamodel/DataModel.h"
#include "script/Script.h"

namespace RBX
{
	inline DataModel::Lock::Lock(const DataModel* dataModel) : lock(0)
	{
		doLock(dataModel);
	}

	inline DataModel::Lock::Lock(boost::shared_ptr<const DataModel> dataModel) : lock(0)
	{
		doLock(dataModel.get());
	}

	inline void DataModel::Lock::doLock(const DataModel* dataModel)
	{
		if (dataModel)
		{
			mutex = dataModel->mutex;
			lock = new boost::recursive_mutex::scoped_lock(*mutex);
		}
	}

	inline DataModel::Lock::~Lock()
	{
		delete lock;
	}

	namespace Reflection
	{
		// INFERRED: preserve original right-to-left BrickColor getter evaluation in equality.
		template<>
		bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	}

	void recordCameraHistory(const char* name, const Instance* context);
}

template<>
BrickColorItemBase::XItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid)
    : CPropertyGridItemBrickColor(property->name.c_str(), 0),
      CPropGrid::Item(property, grid),
      descriptor(property)
{
	m_bHidden = TRUE;
	SetReadOnly(property->isReadOnly());
}

XBrickColorItem::XBrickColorItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid)
    : BrickColorItemBase(property, grid)
{
}

BOOL XBrickColorItem::OnDrawItemValue(CDC& dc, CRect rcValue)
{
	if (GetValue() == "")
		return FALSE;
	return CXTPPropertyGridItemColor::OnDrawItemValue(dc, rcValue);
}

Vector3Item::Vector3Item(const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* property, CPropGrid* grid)
    : Vector3ItemBase(property, grid)
{
	components[0] = components[1] = components[2] = NULL;
}

void Vector3Item::update(RBX::SelectionGroup* group)
{
	Vector3ItemBase::update(group);
	for (int i = 0; i < 3; ++i)
		if (components[i])
			components[i]->update(group);
}

BOOL Vector3Item::OnAfterEdit(CString& strValue)
{
	G3D::Vector3 value(0.0f, 0.0f, 0.0f);
	std::string text(strValue);
	return RBX::StringConverter<G3D::Vector3>::convertToValue(text, value);
}

void Vector3Item::OnAddChildItem()
{
	CXTPPropertyGridItem::OnAddChildItem();
	for (int i = 0; i < 3; ++i)
	{
		components[i] = new Vector3ComponentItem(descriptor, grid, i);
		AddChildItem(components[i]);
	}
}

Vector3ComponentItem::Vector3ComponentItem(
    const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* property, CPropGrid* grid, int component)
    : Vector3ItemBase(property, grid),
      component(component),
      value(0.0f, 0.0f, 0.0f)
{
	switch (component)
	{
	case 0:
		m_strCaption = "x";
		break;
	case 1:
		m_strCaption = "y";
		break;
	case 2:
		m_strCaption = "z";
		break;
	}
}

bool Vector3ComponentItem::equalValues(const G3D::Vector3& left, const G3D::Vector3& right)
{
	return left[component] == right[component];
}

void Vector3ComponentItem::displayValue(const G3D::Vector3& v)
{
	value = v;
	char text[32];
	sprintf(text, "%.3g", v[component]);
	SetValue(CString(text));
}

G3D::Vector3 Vector3ComponentItem::readValue()
{
	G3D::Vector3 result = value;
	if (RBX::StringConverter<float>::convertToValue((LPCTSTR)GetValue(), result[component]))
		return result;
	return value;
}

void Vector3ComponentItem::writeValue(RBX::Instance* instance, const G3D::Vector3& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	G3D::Vector3 current = descriptor->getValue(instance);
	current[component] = v[component];
	descriptor->setValue(instance, current);
}

EnumItem::EnumItem(const RBX::Reflection::EnumPropertyDescriptor* property, CPropGrid* grid)
    : EnumItemBase(property, grid)
{
	std::vector<const RBX::Reflection::EnumDescriptor::Item*>::const_iterator end, it;
	it = property->enumDescriptor.begin();
	end = property->enumDescriptor.end();
	for (; it != end; ++it)
		GetConstraints()->AddConstraint((*it)->name.c_str(), (*it)->value);
}

RefItem::RefItem(const RBX::Reflection::RefPropertyDescriptor* property, CPropGrid* grid)
    : StringItemBase(property, grid),
      refDescriptor(property)
{
	SetReadOnly(TRUE);
}

ScriptItem::ScriptItem(const RBX::Reflection::PropertyDescriptor* property, CPropGrid* grid)
    : StringItemBase(property, grid)
{
	SetFlags(GetFlags() | xtpGridItemHasExpandButton);
	SetFlags(GetFlags() & ~xtpGridItemHasEdit);
	SetValue("(Script)");
}

TextureItem::TextureItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* property, CPropGrid* grid)
    : ContentItem<RBX::TextureId>(property, grid)
{
	SetValue("(Texture)");
}

SoundItem::SoundItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* property, CPropGrid* grid)
    : ContentItem<RBX::Soundscape::SoundId>(property, grid)
{
	SetValue("(Sound)");
}

// Type-specific XItem operations (explicit specializations; the generic template declares them only).
template<>
RBX::BrickColor BrickColorItemBase::readValue()
{
	COLORREF clr = GetColor();
	const float scale = 1.0f / 255.0f;
	return RBX::BrickColor::closest(
	    G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale, GetBValue(clr) * scale));
}

template<>
void BrickColorItemBase::displayValue(const RBX::BrickColor& value)
{
	G3D::Color4uint8 color = value.color4uint8();
	SetColor(RGB(color.r, color.g, color.b));
}

template<>
void BrickColorItemBase::writeValue(RBX::Instance* instance, const RBX::BrickColor& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

template<>
G3D::Vector3 Vector3ItemBase::readValue()
{
	G3D::Vector3 value(0.0f, 0.0f, 0.0f);
	if (RBX::StringConverter<G3D::Vector3>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return G3D::Vector3(0.0f, 0.0f, 0.0f);
}

template<>
void Vector3ItemBase::displayValue(const G3D::Vector3& value)
{
	char text[256];
	sprintf(text, "%.3g, %.3g, %.3g", value.x, value.y, value.z);
	SetValue(CString(text));
}

template<>
int EnumItemBase::readValue()
{
	return GetEnum();
}

template<>
void EnumItemBase::displayValue(const int& value)
{
	SetEnum(value);
}

template<>
void EnumItemBase::writeValue(RBX::Instance* instance, const int& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setEnumValue(instance, value);
}

template<>
RBX::TextureId XItem<RBX::TextureId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::readValue()
{
	return RBX::TextureId((LPCTSTR)GetValue());
}

template<>
void XItem<RBX::TextureId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::displayValue(const RBX::TextureId& value)
{
	SetValue(CString(value.c_str()));
}

template<>
RBX::Soundscape::SoundId XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::readValue()
{
	return RBX::Soundscape::SoundId((LPCTSTR)GetValue());
}

template<>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::displayValue(const RBX::Soundscape::SoundId&
        value)
{
	SetValue(CString(value.c_str()));
}

void ScriptItem::update(RBX::SelectionGroup* selection)
{
	if (selection == 0)
		_invalid_parameter_noinfo();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator c = classes.begin(), ce = classes.end();
	    c != ce; ++c)
	{
		const RBX::Reflection::ClassDescriptor* key = *c;
		RBX::SelectionGroup::iterator selected = selection->find(key);
		size_t n = selected != selection->end() ? selected->second.size() : 0;
		if (n > 0)
		{
			SetHidden(0);
			return;
		}
	}
	SetHidden(1);
}

void RefItem::update(RBX::SelectionGroup* group)
{
	bool found = false;
	RBX::Instance* first;
	const RBX::SelectionGroup::iterator groupEnd = group->end();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end();
	    it != end; ++it)
	{
		const RBX::Reflection::ClassDescriptor* descriptor = *it;
		RBX::SelectionGroup::iterator instances = group->find(descriptor);
		if (instances != groupEnd)
		{
			for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = instances->second.begin(),
			                                                              end = instances->second.end();
			    i != end; ++i)
			{
				if (!found)
				{
					first = static_cast<RBX::Instance*>(refDescriptor->getRefValue(i->get()));
					displayValue(first ? first->getName() : std::string(""));
				}
				else if (first != refDescriptor->getRefValue(i->get()))
				{
					CXTPPropertyGridItem::SetValue(CString(""));
					SetHidden(0);
					return;
				}
				found = true;
			}
		}
	}
	SetHidden(!found);
}

template<>
std::string XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::readValue()
{
	return std::string((LPCTSTR)GetValue());
}

template<>
void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::displayValue(std::string const& v)
{
	SetValue(v.c_str());
}

template<>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::writeValue(RBX::Instance* instance,
    RBX::Soundscape::SoundId const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

// XItem<TextureId, CXTPPropertyGridItem, TypedPropertyDescriptor<TextureId>> specializations
template<>
void XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::update(
    RBX::SelectionGroup*);

template<>
void XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::writeValue(
    RBX::Instance* instance, RBX::TextureId const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template<>
void XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::writeValue(
    RBX::Instance* instance, G3D::Vector3 const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template<class T, class GridItem, class Descriptor>
void XItem<T, GridItem, Descriptor>::applyValue(const T& value)
{
	try
	{
		std::vector<boost::shared_ptr<RBX::Instance> > instances;
		const RBX::SelectionGroup::iterator groupEnd = grid->groups.end();
		const std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator end = classes.end();
		for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(); it != end;)
		{
			const RBX::Reflection::ClassDescriptor* descriptor = *it;
			RBX::SelectionGroup& groups = grid->groups;
			RBX::SelectionGroup::iterator found = groups.find(descriptor);
			if (found != groupEnd)
			{
				for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = found->second.begin(),
				                                                              iend = found->second.end();
				    i != iend; ++i)
					instances.push_back(*i);
			}
			++it;
		}
		std::for_each(instances.begin(), instances.end(),
		    boost::bind(&XItem::writeValue, this, boost::bind(&boost::shared_ptr<RBX::Instance>::get, _1), value));
		if (grid->dataModel)
		{
			RBX::DataModel::Lock lock(grid->dataModel);
			RBX::recordCameraHistory(descriptor->name.c_str(), grid->dataModel);
			grid->dataModel->setDirty(true);
		}
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what());
	}
}

template class std::_Vector_val<RBX::Reflection::ClassDescriptor const*,
    std::allocator<RBX::Reflection::ClassDescriptor const*> >;
template void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::applyValue(
    const bool&);
template void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::applyValue(
    const float&);
template void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::applyValue(const int&);
template void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::applyValue(const RBX::Soundscape::SoundId&);
template void XItem<RBX::TextureId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::applyValue(const RBX::TextureId&);
template void XItem<G3D::Vector3, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::applyValue(const G3D::Vector3&);
template void XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::applyValue(const int&);
template void XItem<G3D::Color3, CXTPPropertyGridItemColor,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::applyValue(const G3D::Color3&);
template void XItem<RBX::BrickColor, CPropertyGridItemBrickColor,
    RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >::applyValue(const RBX::BrickColor&);
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::applyValue(
    const std::string&);

template class boost::shared_ptr<boost::recursive_mutex>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>;

inline void CPropGrid::rebuild(const RBX::Reflection::ClassDescriptor* descriptor)
{
	boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
	std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
	    boost::bind(&CPropGrid::rebuild, this, _1));
	std::for_each(descriptor->RBX::Reflection::PropertyContainer::descriptors_begin(),
	    descriptor->RBX::Reflection::PropertyContainer::descriptors_end(),
	    boost::bind(&CPropGrid::addProperty, this, descriptor, _1));
}

// INFERRED: thiscall member (ecx=this) copying one dword from arg pointer; unknown owner class.

extern "C" unsigned __fastcall fn_004023f0(unsigned* self, int unusedEdx, const unsigned* src)
{
	*self = *src;
	return 0;
}

// INFERRED: the disassembly pushes no stack arguments before the call, so the
// callee is declared with zero stack args here, unlike the 2-arg prototype in
// the task text. It is probably the default constructor of a member (e.g. a
// vertex or point sub-object).
extern "C" int __fastcall fn_00542930(void* self, int unusedEdx);

namespace Wml
{
	// INFERRED: no class header was available, so this is a minimal layout.
	template<class Real>
	class ConvexHull2
	{
	public:
		class SortedVertex
		{
		public:
			SortedVertex();
			// INFERRED: members are unknown; the constructor only forwards to fn_00542930.
			Real m_afData[3];
		};
	};

	template<>
	inline ConvexHull2<float>::SortedVertex::SortedVertex()
	{
		fn_00542930(this, 0);
	}

} // namespace Wml

// INFERRED: opaque G3D::ReferenceCountedPointer<Texture>; layout is one pointer.
struct TexPtr
{
	void* p;
};

struct TexOwner
{
	char pad[0x2c];
	TexPtr tex;
};

extern "C" TexPtr* __fastcall fn_004f0820(TexPtr* self, int unusedEdx, const TexPtr* src);

// Returns a copy of the texture pointer at +0x2c through a hidden return slot.
extern "C" TexPtr* __fastcall fn_00552720(TexOwner* self, int unusedEdx, TexPtr* out)
{
	fn_004f0820(out, 0, &self->tex);
	return out;
}

template class boost::_bi::value<CPropGrid*>;
template class boost::_bi::value<RBX::Reflection::ClassDescriptor const*>;


// ---- merged from HolderPropertyDescriptor.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 0042b950: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "AppLeaves2008/DHTMLWindow2008.h"

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, CLuaHtmlView::Binder>,
    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<CLuaHtmlView::Binder> > > >
    F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
#pragma auto_inline(off)
#pragma inline_depth(0)

void c2770_FunctorInst_0042b950_1(F g)
{
	boost::function0<void, std::allocator<boost::function_base> > f(g);
}

#pragma inline_depth()
#pragma auto_inline(on)

extern "C" int __fastcall fn_0041a820(void* self, int unusedEdx, int a1);

// INFERRED: holder<boost::function<void(shared_ptr<Instance>)>> is 0x28 bytes:
// vtable at +0, 'held' (the boost::function) at +8. Its copy constructor is fn_0041a820,
// a real __thiscall constructor that returns 'this'. It is declared but not defined here,
// so the compiler emits a thiscall (no edx setup) and uses the returned this in eax.
struct HolderFn
{
	char data[0x28];
	HolderFn(const void* value);
};

// Alias the member-constructor symbol to the fixed-convention fn_ name.
#pragma comment(linker, "/alternatename:??0HolderFn@@QAE@PBX@Z=@fn_0041a820@12")

// INFERRED: the allocator call at 0x6a0920 is operator new(size_t).
// virtual placeholder* clone() const { return new holder(held); }
extern "C" void* __fastcall fn_0041a890(void* self, int unusedEdx)
{
	return new HolderFn((const char*)self + 8);
}

// INFERRED: boost::shared_ptr<T> ctor(T* p): sp_counted_base_impl<T*, checked_deleter<T>> with use=1, weak=1, ptr at +0xc.

struct CountedBase
{
	int use;
	int weak;
	void* ptr;

	virtual ~CountedBase() {}

	virtual void dispose() {}

	virtual void destroy() {}
};

struct SharedPtrHolder
{
	CountedBase* pn;
};

extern "C" SharedPtrHolder* __fastcall fn_0041ae30(SharedPtrHolder* self, int unusedEdx, void* p)
{
	self->pn = 0;
	CountedBase* c = (CountedBase*)::operator new(0x10);
	if (c)
	{
		c->use = 1;
		c->weak = 1;
		c->ptr = p;
	}
	self->pn = c;
	return self;
}

// INFERRED: this is a boost::signals connect() wrapper that forwards to
// signal_base_impl::connect_slot(slot_any, name_any, shared_ptr<data_t>, at).
// Boost types are modelled as opaque structs because no headers were available.

struct SigConnection
{ // returned through the hidden pointer (arg1)
	int pad0;
	int body;
	int count;
	char controlling;
};

struct SlotData
{
	char pad[8];
	int func; // +8: function being wrapped
};

struct SlotBase
{ // boost::signals::detail::slot_base

	struct Data
	{
		char pad[0x1c];
	}* dummy;
};

struct SlotObj
{
	char* data; // shared_ptr<data_t>::px, checked at +0x1c
};

struct SpCountBase
{
	virtual void dispose() = 0;
	virtual void destroy() = 0;
};

struct SharedPtrInt
{
	int* px;
	SpCountBase* pn;
};

struct AnyHolder
{
	struct Placeholder
	{
		virtual ~Placeholder() {}
	}* content;
};

struct SignalImpl;

struct SignalOwner
{
	SignalImpl* impl;
};

extern "C" void __cdecl fn_0047d410(void* sp, void* a, void* b);
extern "C" void __fastcall fn_0042b220(void* anyOut, int unusedEdx, void* func);
extern "C" void __fastcall fn_004915b0(void* slot, int unusedEdx, void* retSharedPtr);
extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, SigConnection* result, void* slotAny,
    void* nameAny, void* dataPtr0, void* dataPtr1, int at);

extern "C" SigConnection* __fastcall fn_0042b400(
    SignalOwner* self, int unusedEdx, SigConnection* result, int* group, SlotObj* slot, int at)
{
	char* d = slot->data;
	if (d == 0 || *(int*)(d + 8) == 0)
	{
		result->body = 0;
		result->count = 0;
		result->controlling = 0;
		return result;
	}

	int* raw = (int*)::operator new(4);
	if (raw)
	{
		*raw = *group;
	}

	SharedPtrInt nameSp;
	nameSp.px = raw;
	::new (&nameSp.pn) boost::detail::shared_count((int*)(raw));
	fn_0047d410(&nameSp, raw, raw);

	AnyHolder slotAny;
	fn_0042b220(&slotAny, 0, (char*)slot + 8);

	struct
	{
		void* px;
		void* pn;
	} data;

	fn_004915b0(slot, 0, &data);

	fn_0056a900(self->impl, 0, result, &slotAny, &nameSp, data.px, data.pn, at);

	if (slotAny.content)
	{
		delete slotAny.content;
	}

	if (nameSp.pn)
	{
		nameSp.pn->dispose();
		nameSp.pn->destroy();
	}
	return result;
}

struct Flag
{
	bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0092e9b8[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_0042b550(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_0042b870(const void* source, void* destination, int operation)
{
	if (operation != 3)
	{
		Flag flag = {false};
		fn_0042b550(source, destination, operation, flag);
	}
	else
	{
		*static_cast<const void**>(destination) = g_0092e9b8;
	}
}

template class RBX::Reflection::BoundFuncDesc<class DHTMLWindow, void __cdecl(void), 0>;
