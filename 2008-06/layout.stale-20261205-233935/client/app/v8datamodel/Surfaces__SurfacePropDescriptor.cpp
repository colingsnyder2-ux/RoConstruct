// =============================================================================
// Surfaces__SurfacePropDescriptor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surfaces__SurfacePropDescriptor.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef _RELEASEASSERT
#include <stdexcept>
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"
#include "util/SurfaceTypeType.h"
namespace RBX
{
	namespace Reflection
	{
		// The same specialization as util/ControllerInputTypeType.h, which cannot be included here: its util/Controller.h
		// redefines the RBX::Controller that v8world/Controller.h already declares through PartInstance.h.
		template<>
		inline const Type& Type::singleton<Controller::InputType>()
		{
			return EnumDesc<Controller::InputType>::singleton();
		}

		template<>
		SurfaceType& Value::convert<SurfaceType>()
		{
			return genericConvert<SurfaceType>();
		}

		template<>
		Controller::InputType& Value::convert<Controller::InputType>()
		{
			return genericConvert<Controller::InputType>();
		}
	}

	Surface& Surfaces::operator[](NormalId face)
	{
		switch (face)
		{
		case NORM_Y_NEG: return Bottom;
		case NORM_Z: return Back;
		case NORM_Z_NEG: return Front;
		case NORM_X: return Right;
		case NORM_X_NEG: return Left;
		default: return Top;
		}
	}

	template<NormalId id, typename Type, typename GetFunction, typename SetFunction>
	class SurfaceGetSet : public Reflection::TypedPropertyDescriptor<Type>::GetSet
	{
	private:
		GetFunction get;
		SetFunction set;

	public:
		SurfaceGetSet(GetFunction g, SetFunction s)
			: get(g),
			  set(s)
		{
		}

		virtual bool isReadOnly() const
		{
			return false;
		}
		virtual bool isWriteOnly() const
		{
			return false;
		}
		virtual Type getValue(const Reflection::DescribedBase* instance) const
		{
			PartInstance* o = (PartInstance*)instance;
			return (o->getSurfaces()[id].*get)();
		}
		virtual void setValue(Reflection::DescribedBase* instance, const Type& value) const
		{
			PartInstance* o = (PartInstance*)instance;
			(o->getSurfaces()[id].*set)(value);
		}
	};

	template<NormalId id>
	class SurfaceDescriptor : public Reflection::PropertyDescriptor
	{
	public:
		SurfaceDescriptor(const char* name)
			: PropertyDescriptor(PartInstance::classDescriptor(), Reflection::Type::singleton<Surface>(), name, "Data", LEGACY)
		{
		}

		virtual bool isReadOnly() const
		{
			return false;
		}
		virtual bool isWriteOnly() const
		{
			return true;
		}
		virtual bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const
		{
			return false;
		}
		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			throw std::runtime_error("SurfaceDescriptor::set not implemented");
		}
		virtual void setVariant(Reflection::DescribedBase* instance, const Reflection::Value& value) const
		{
			throw std::runtime_error("SurfaceDescriptor::get not implemented");
		}
		virtual bool hasStringValue() const
		{
			return false;
		}
		virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}
		virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
		{
			return PropertyDescriptor::setStringValue(instance, text);
		}
		virtual void readValue(Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			static_cast<PartInstance*>(instance)->getSurfaces()[id].readValue(element, binder);
		}
		virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const
		{
		}
	};

	template<NormalId id, typename Type>
	class SurfacePropDescriptor : public Reflection::TypedPropertyDescriptor<Type>
	{
	public:
		template<typename GetFunction, typename SetFunction>
		SurfacePropDescriptor(const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
			: Reflection::TypedPropertyDescriptor<Type>::TypedPropertyDescriptor(PartInstance::classDescriptor(), name, category,
			  std::auto_ptr<Reflection::TypedPropertyDescriptor<Type>::GetSet>(new SurfaceGetSet<id, Type, GetFunction, SetFunction>(get, set)), flags)
		{
		}
	};

	template<NormalId id, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;

	public:
		template<typename GetFunction, typename SetFunction>
		SurfaceEnumPropDescriptor(const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
			: EnumPropertyDescriptor(PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
			  getset(new SurfaceGetSet<id, Enum, GetFunction, SetFunction>(get, set))
		{
		}

		virtual bool isReadOnly() const
		{
			return getset->isReadOnly();
		}
		virtual bool isWriteOnly() const
		{
			return getset->isWriteOnly();
		}
		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}
		virtual void setVariant(Reflection::DescribedBase*, const Reflection::Value&) const;
		Enum getValue(const Reflection::DescribedBase* object) const
		{
			return getset->getValue(object);
		}
		void setValue(Reflection::DescribedBase* object, Enum value) const
		{
			getset->setValue(object, value);
		}
		virtual bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		virtual bool hasStringValue() const
		{
			return true;
		}
		virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToString(getValue(instance));
		}
		virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(Name::lookup(text.c_str()), val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}
		virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}
		virtual void readValue(Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder&) const
		{
			if (!element->isXsiNil())
			{
				if (element->isValueType<std::string>())
				{
					std::string text;
					if (element->getValue(text))
					{
						Enum val;
						if (Reflection::EnumDesc<Enum>::singleton().convertToValue(Name::lookup(text.c_str()), val))
						{
							getset->setValue(instance, val);
							return;
						}
					}
				}
				int value;
				if (element->getValue(value))
					getset->setValue(instance, (Enum) value);
			}
		}
		virtual unsigned getIndexValue(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToIndex(getValue(instance));
		}
		virtual bool setIndexValue(Reflection::DescribedBase* instance, unsigned index) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(index, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}
		virtual int getEnumValue(const Reflection::DescribedBase* instance) const
		{
			return getValue(instance);
		}
		virtual bool setEnumValue(Reflection::DescribedBase* instance, int intValue) const
		{
			if (Reflection::EnumDesc<Enum>::singleton().isValue(intValue))
			{
				setValue(instance, (Enum) intValue);
				return true;
			}
			return false;
		}
	};

	// setVariant below calls them out of line. INFERRED which address is which (unit labels).
	namespace Reflection
	{
		template<> SurfaceType Value::get<SurfaceType>() const
		{
			if (isType<SurfaceType>())
				return boost::any_cast<const SurfaceType&>(value);
			Value copy(*this);
			return copy.convert<SurfaceType>();
		}
		template<> Controller::InputType Value::get<Controller::InputType>() const
		{
			if (isType<Controller::InputType>())
				return boost::any_cast<const Controller::InputType&>(value);
			Value copy(*this);
			return copy.convert<Controller::InputType>();
		}
	}

	template<NormalId id, typename Enum>
	void SurfaceEnumPropDescriptor<id, Enum>::setVariant(Reflection::DescribedBase* instance, const Reflection::Value& value) const
	{
		getset->setValue(instance, value.get<Enum>());
	}

	// Dynamic initializers 007f7000..007f7140 (in this order). INFERRED: object names from the donor Surfaces.cpp
	static SurfaceDescriptor<NORM_Y> desc_LegacyTop("Top");
	static SurfaceDescriptor<NORM_Y_NEG> desc_LegacyBottom("Bottom");
	static SurfaceDescriptor<NORM_X_NEG> desc_LegacyLeft("Back");
	static SurfaceDescriptor<NORM_X> desc_LegacyRight("Front");
	static SurfaceDescriptor<NORM_Z_NEG> desc_LegacyFront("Right");
	static SurfaceDescriptor<NORM_Z> desc_LegacyBack("Left");

	template SurfaceEnumPropDescriptor<NORM_Y, SurfaceType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		SurfaceType (Surface::*)() const,
		void (Surface::*)(SurfaceType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		Controller::InputType (Surface::*)() const,
		void (Surface::*)(Controller::InputType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfacePropDescriptor<NORM_Y, float>::SurfacePropDescriptor(
		const char*,
		const char*,
		float (Surface::*)() const,
		void (Surface::*)(float),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Y_NEG, SurfaceType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		SurfaceType (Surface::*)() const,
		void (Surface::*)(SurfaceType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Y_NEG, Controller::InputType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		Controller::InputType (Surface::*)() const,
		void (Surface::*)(Controller::InputType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfacePropDescriptor<NORM_Y_NEG, float>::SurfacePropDescriptor(
		const char*,
		const char*,
		float (Surface::*)() const,
		void (Surface::*)(float),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_X_NEG, SurfaceType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		SurfaceType (Surface::*)() const,
		void (Surface::*)(SurfaceType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_X_NEG, Controller::InputType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		Controller::InputType (Surface::*)() const,
		void (Surface::*)(Controller::InputType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfacePropDescriptor<NORM_X_NEG, float>::SurfacePropDescriptor(
		const char*,
		const char*,
		float (Surface::*)() const,
		void (Surface::*)(float),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_X, SurfaceType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		SurfaceType (Surface::*)() const,
		void (Surface::*)(SurfaceType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_X, Controller::InputType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		Controller::InputType (Surface::*)() const,
		void (Surface::*)(Controller::InputType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfacePropDescriptor<NORM_X, float>::SurfacePropDescriptor(
		const char*,
		const char*,
		float (Surface::*)() const,
		void (Surface::*)(float),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Z_NEG, SurfaceType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		SurfaceType (Surface::*)() const,
		void (Surface::*)(SurfaceType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Z_NEG, Controller::InputType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		Controller::InputType (Surface::*)() const,
		void (Surface::*)(Controller::InputType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfacePropDescriptor<NORM_Z_NEG, float>::SurfacePropDescriptor(
		const char*,
		const char*,
		float (Surface::*)() const,
		void (Surface::*)(float),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Z, SurfaceType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		SurfaceType (Surface::*)() const,
		void (Surface::*)(SurfaceType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Z, Controller::InputType>::SurfaceEnumPropDescriptor(
		const char*,
		const char*,
		Controller::InputType (Surface::*)() const,
		void (Surface::*)(Controller::InputType),
		Reflection::PropertyDescriptor::Functionality);
	template SurfacePropDescriptor<NORM_Z, float>::SurfacePropDescriptor(
		const char*,
		const char*,
		float (Surface::*)() const,
		void (Surface::*)(float),
		Reflection::PropertyDescriptor::Functionality);
}
