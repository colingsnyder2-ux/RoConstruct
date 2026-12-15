// Browser-only RBX::Reflection::TypedPropertyDescriptor<T> variant members.
//
// These exact template specializations are not emitted by any recovered unit
// currently in the manifest (the recovered units that carry the generic
// TypedPropertyDescriptor templates instantiate other types, and
// TypedPropertySpecializations2008.cpp cannot be linked wholesale without
// duplicating symbols). Bodies match the recovered 2008 shapes:
//   isWriteOnly() { return getset->isWriteOnly(); }
//   getVariant(instance,value) { value = getset->getValue(instance); }
//   setVariant(instance,value) { getset->setValue(instance, value.get<T>()); }
// Only the currently-missing specializations are provided; nothing is redefined.
#include "reflection/property.h"
#include <typeinfo>

#include "G3D/Vector3.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "G3D/CoordinateFrame.h"
#include "v8datamodel/BrickColor.h"
#include "util/MeshId.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename T>
		static void browserGetVariant(const TypedPropertyDescriptor<T>* self, const DescribedBase* instance, Value& value)
		{
			value = self->getValue(instance);
		}

#define RBX_TPD_VARIANT(T) \
		template<> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); } \
		template<> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); } \
		template<> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }

#define RBX_TPD_VARIANTS(T) \
		template<> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); } \
		template<> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }

		RBX_TPD_VARIANT(G3D::CoordinateFrame)
		RBX_TPD_VARIANT(G3D::Vector3)
		RBX_TPD_VARIANT(RBX::BrickColor)
		RBX_TPD_VARIANT(bool)
		RBX_TPD_VARIANT(float)
		RBX_TPD_VARIANT(int)
		RBX_TPD_VARIANT(G3D::Color3)
		RBX_TPD_VARIANT(RBX::MeshId)
		RBX_TPD_VARIANTS(G3D::Vector2int16)

#undef RBX_TPD_VARIANT
#undef RBX_TPD_VARIANTS

		// ConstProperty::getValue<T>: declared in reflection/property.h, defined in no native header. Same body as
		// native-classes/LuaBridge2008Instance.cpp pass 4 / AppUnit49C_2008Streaming.cpp 004a7460: checked
		// dynamic_cast to TypedPropertyDescriptor<T>, std::bad_cast on failure, then the getset slot.
		template<typename T>
		T ConstProperty::getValue() const
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}
		template bool ConstProperty::getValue<bool>() const;
		template float ConstProperty::getValue<float>() const;
		template int ConstProperty::getValue<int>() const;

		// PropertyDescriptor::setStringValue base: 005eedf0 (folded slot after getStringValue 005eecf0 in the
		// PropertyDescriptor-derived vtables, e.g. 008216ac): mov eax,[ecx]; call [eax+0x18] (hasStringValue);
		// xor al,al; ret 8. Sibling of Inferred_00491480 getStringValue.
		bool PropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}
	}
}
