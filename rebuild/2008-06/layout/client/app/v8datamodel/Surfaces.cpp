// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"
#include "reflection/Metadata.h"
#include "util/SurfaceTypeType.h"


namespace RBX { namespace Reflection {
	template<>
	inline const Type& Type::singleton<Controller::InputType>()
	{
		return EnumDesc<Controller::InputType>::singleton();
	}
}}

namespace RBX {
	namespace Reflection
	{
		template<>
		SurfaceType& Value::genericConvert<SurfaceType>()
		{
			SurfaceType* id = boost::any_cast<SurfaceType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format(
			    "Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<SurfaceType>().tag.name.c_str()));
		}
	}
}

namespace RBX
{
	namespace Reflection
	{
		template<>
		Controller::InputType& Value::genericConvert<Controller::InputType>()
		{
			Controller::InputType* id = boost::any_cast<Controller::InputType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(),
			    Type::singleton<Controller::InputType>().tag.name.c_str()));
		}
	}
}

namespace RBX
{
	namespace Reflection
	{
		// The same specialization as util/ControllerInputTypeType.h, which cannot be included here: its util/Controller.h
		// redefines the RBX::Controller that v8world/Controller.h already declares through PartInstance.h.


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

	// 005ecc00. The templates below sit in the same translation unit and inline it (getValue 005ecd90 adds the face
	// offset to the Surfaces* with no call).
	Surface& Surfaces::operator[](NormalId face)
	{
		switch (face)
		{
		case NORM_Y_NEG:
			return Bottom;
		case NORM_Z:
			return Back;
		case NORM_Z_NEG:
			return Front;
		case NORM_X:
			return Right;
		case NORM_X_NEG:
			return Left;
		default:
			return Top;
		}
	}

	template<NormalId id, typename Type, typename GetFunction, typename SetFunction>
	class SurfaceGetSet : public Reflection::TypedPropertyDescriptor<Type>::GetSet
	{
	private:
		GetFunction get;
		SetFunction set;

	public:
		SurfaceGetSet(GetFunction g, SetFunction s) : get(g), set(s) {}

		virtual bool isReadOnly() const { return false; }

		virtual bool isWriteOnly() const { return false; }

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

	// vftable 00840374 (id 1): dtor, isReadOnly 0060a2f0 (false), isWriteOnly 00565950 (true), equalValues 005eed40,
	// 005eed50 / 005eee80 throw std::runtime_error, hasStringValue 0060a2f0, getStringValue 005eecf0,
	// setStringValue 005eedf0, read 0056be00 (base), writeValue 00458e90 (empty), readValue 005eecc0.
	template<NormalId id>
	class SurfaceDescriptor : public Reflection::PropertyDescriptor
	{
	public:
		SurfaceDescriptor(const char* name)
		    : PropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::Type::singleton<Surface>(), name, "Data", LEGACY)
		{
		}

		virtual bool isReadOnly() const { return false; }

		virtual bool isWriteOnly() const { return true; }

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

		virtual bool hasStringValue() const { return false; }

		virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
		{
			return PropertyDescriptor::setStringValue(instance, text);
		}

		virtual void readValue(
		    Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			static_cast<PartInstance*>(instance)->getSurfaces()[id].readValue(element, binder);
		}

		virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const {}
	};

	template<NormalId id, typename Type>
	class SurfacePropDescriptor : public Reflection::TypedPropertyDescriptor<Type>
	{
	public:
		template<typename GetFunction, typename SetFunction>
		SurfacePropDescriptor(
		    const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
		    : Reflection::TypedPropertyDescriptor<Type>::TypedPropertyDescriptor(PartInstance::classDescriptor(), name,
		          category,
		          std::auto_ptr<Reflection::TypedPropertyDescriptor<Type>::GetSet>(
		              new SurfaceGetSet<id, Type, GetFunction, SetFunction>(get, set)),
		          flags)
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
		SurfaceEnumPropDescriptor(
		    const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
		    : EnumPropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
		      getset(new SurfaceGetSet<id, Enum, GetFunction, SetFunction>(get, set))
		{
		}

		// 0059d490 / 00565960: forwarded to the getset (+0x1c).
		virtual bool isReadOnly() const { return getset->isReadOnly(); }

		virtual bool isWriteOnly() const { return getset->isWriteOnly(); }

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}

		virtual void setVariant(Reflection::DescribedBase*, const Reflection::Value&) const;

		Enum getValue(const Reflection::DescribedBase* object) const { return getset->getValue(object); }

		void setValue(Reflection::DescribedBase* object, Enum value) const { getset->setValue(object, value); }

		virtual bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		virtual bool hasStringValue() const { return true; }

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
					getset->setValue(instance, (Enum)value);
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

		// INFERRED: slots 16/17 (original 18-slot vtable; same pair as EnumPropDescriptor): 005edb80/005ee550 getEnumItem, 005ee970/005ee860 setStringValue(Name)
		virtual const Reflection::EnumDescriptor::Item* getEnumItem(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToItem(getValue(instance));
		}

		virtual bool setStringValue(Reflection::DescribedBase* instance, const Name& name) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(name, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}

		virtual int getEnumValue(const Reflection::DescribedBase* instance) const { return getValue(instance); }

		virtual bool setEnumValue(Reflection::DescribedBase* instance, int intValue) const
		{
			if (Reflection::EnumDesc<Enum>::singleton().isValue(intValue))
			{
				setValue(instance, (Enum)intValue);
				return true;
			}
			return false;
		}
	};

	// 005ef240 / 005ef2f0: Value::get<SurfaceType> / get<Controller::InputType> (same shape as the generic get<T> of
	// Inferred_0056f0b0.cpp: the stored value when the type matches, else convert<T>() on a copy), emitted here because
	// setVariant below calls them out of line. INFERRED which address is which (unit labels).
	namespace Reflection
	{
		template<>
		SurfaceType Value::get<SurfaceType>() const
		{
			if (isType<SurfaceType>())
				return boost::any_cast<const SurfaceType&>(value);
			Value copy(*this);
			return copy.convert<SurfaceType>();
		}

		template<>
		Controller::InputType Value::get<Controller::InputType>() const
		{
			if (isType<Controller::InputType>())
				return boost::any_cast<const Controller::InputType&>(value);
			Value copy(*this);
			return copy.convert<Controller::InputType>();
		}
	}

	// 005ef3a0 (SurfaceType) / 005ef3d0 (InputType): Value::get<Enum> 005ef240 / 005ef2f0, then the getset's setValue (slot 3).
	template<NormalId id, typename Enum>
	void SurfaceEnumPropDescriptor<id, Enum>::setVariant(
	    Reflection::DescribedBase* instance, const Reflection::Value& value) const
	{
		getset->setValue(instance, value.get<Enum>());
	}

	// (desc_Legacy<face>); the name strings ("Top", "Bottom", "Back", "Front", "Right", "Left") are the target's.
	static SurfaceDescriptor<NORM_Y> desc_LegacyTop("Top");
	static SurfaceDescriptor<NORM_Y_NEG> desc_LegacyBottom("Bottom");
	static SurfaceDescriptor<NORM_X_NEG> desc_LegacyLeft("Back");
	static SurfaceDescriptor<NORM_X> desc_LegacyRight("Front");
	static SurfaceDescriptor<NORM_Z_NEG> desc_LegacyFront("Right");
	static SurfaceDescriptor<NORM_Z> desc_LegacyBack("Left");
	// Dynamic initializers 007f7180..007f75d0 (in this order); data 0097b128..0097b468.
	static SurfaceEnumPropDescriptor<NORM_Y, SurfaceType> desc_TopType("TopSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType> desc_TopSurfaceInput("TopSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamA("TopParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamB("TopParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, SurfaceType> desc_BottomType("BottomSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, Controller::InputType> desc_BottomSurfaceInput("BottomSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamA("BottomParamA", "Surface Inputs",
	    &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamB("BottomParamB", "Surface Inputs",
	    &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, SurfaceType> desc_LeftType("LeftSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, Controller::InputType> desc_LeftSurfaceInput("LeftSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamA("LeftParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamB("LeftParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, SurfaceType> desc_RightType("RightSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, Controller::InputType> desc_RightSurfaceInput("RightSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamA("RightParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamB("RightParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, SurfaceType> desc_FrontType("FrontSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, Controller::InputType> desc_FrontSurfaceInput("FrontSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamA("FrontParamA", "Surface Inputs",
	    &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamB("FrontParamB", "Surface Inputs",
	    &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, SurfaceType> desc_BackType("BackSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, Controller::InputType> desc_BackSurfaceInput("BackSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamA("BackParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamB("BackParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);

	// 005ec9f0 (target decorated name returns const bool: ?isSurfaceDescriptor@Surfaces@RBX@@SA?B_N...; the read-only
	// header declares plain bool). The if chain gives the target's mov al,1 / final sete al; an || chain and an if chain
	// ending in "return &descriptor == &desc_BackType" do not.
	bool Surfaces::isSurfaceDescriptor(const Reflection::PropertyDescriptor& descriptor)
	{
		if (&descriptor == &desc_TopType)
			return true;
		if (&descriptor == &desc_BottomType)
			return true;
		if (&descriptor == &desc_LeftType)
			return true;
		if (&descriptor == &desc_RightType)
			return true;
		if (&descriptor == &desc_FrontType)
			return true;
		if (&descriptor == &desc_BackType)
			return true;
		return false;
	}

	// 005eca30
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceType(NormalId face) const
	{
		switch (face)
		{
		case NORM_Y_NEG:
			return desc_BottomType;
		case NORM_Z:
			return desc_BackType;
		case NORM_Z_NEG:
			return desc_FrontType;
		case NORM_X:
			return desc_RightType;
		case NORM_X_NEG:
			return desc_LeftType;
		default:
		case NORM_Y:
			return desc_TopType;
		}
	}

	// 005eca90
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceInput(NormalId face) const
	{
		switch (face)
		{
		case NORM_Y_NEG:
			return desc_BottomSurfaceInput;
		case NORM_Z:
			return desc_BackSurfaceInput;
		case NORM_Z_NEG:
			return desc_FrontSurfaceInput;
		case NORM_X:
			return desc_RightSurfaceInput;
		case NORM_X_NEG:
			return desc_LeftSurfaceInput;
		default:
		case NORM_Y:
			return desc_TopSurfaceInput;
		}
	}

	// 005ecaf0
	const Reflection::PropertyDescriptor& Surfaces::getParamA(NormalId face) const
	{
		switch (face)
		{
		case NORM_Y_NEG:
			return desc_BottomParamA;
		case NORM_Z:
			return desc_BackParamA;
		case NORM_Z_NEG:
			return desc_FrontParamA;
		case NORM_X:
			return desc_RightParamA;
		case NORM_X_NEG:
			return desc_LeftParamA;
		default:
		case NORM_Y:
			return desc_TopParamA;
		}
	}

	// 005ecb50
	const Reflection::PropertyDescriptor& Surfaces::getParamB(NormalId face) const
	{
		switch (face)
		{
		case NORM_Y_NEG:
			return desc_BottomParamB;
		case NORM_Z:
			return desc_BackParamB;
		case NORM_Z_NEG:
			return desc_FrontParamB;
		case NORM_X:
			return desc_RightParamB;
		case NORM_X_NEG:
			return desc_LeftParamB;
		default:
		case NORM_Y:
			return desc_TopParamB;
		}
	}

	// 005ecbb0
	Surfaces::Surfaces(PartInstance* partInstance)
	    : Top(partInstance, NORM_Y),
	      Bottom(partInstance, NORM_Y_NEG),
	      Left(partInstance, NORM_X_NEG),
	      Right(partInstance, NORM_X),
	      Front(partInstance, NORM_Z_NEG),
	      Back(partInstance, NORM_Z)
	{
	}

	// 005ecc50: Bottom INLET (4), then Front / Back / Left / Right NO_SURFACE (Surface::getSurfaceType 005f1290)
	const bool Surfaces::isStandardPart() const
	{
		return Bottom.getSurfaceType() == INLET && Front.getSurfaceType() == NO_SURFACE &&
		       Back.getSurfaceType() == NO_SURFACE && Left.getSurfaceType() == NO_SURFACE &&
		       Right.getSurfaceType() == NO_SURFACE;
	}

	namespace Reflection
	{
		template<>
		const Type& Type::singleton<Surface>()
		{
			static Type type("Surface", typeid(Surface), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template<>
		const Type& Type::singleton<Tuple>()
		{
			static Type type("Tuple", typeid(Tuple), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template<>
		const Type& Type::singleton<PartInstance::FormFactor>()
		{
			static Type type("FormFactor", typeid(PartInstance::FormFactor), "Enum");
			return type;
		}
	}
}

extern "C" char g_005ed620[]; // INFERRED: unnamed global at 0x005ed620 in the original
extern "C" char g_0097b11c[]; // INFERRED: unnamed global at 0x0097b11c in the original

struct Local_005ee210_Getter
{
	virtual void slot0();
	virtual void slot1();
	virtual int get(int value);
};

struct Local_005ee210_EnumDesc
{
	void convert(void* result, const int* value);
};

// INFERRED: callee types; real symbols are boost::call_once and a static enum descriptor accessor.
extern "C" Local_005ee210_EnumDesc* __cdecl fn_005ed5c0();

struct Local_005ee210_Self
{
	char padding[28];
	Local_005ee210_Getter* getter;
};

extern "C" void* __fastcall fn_005ee210(Local_005ee210_Self* self, int unusedEdx, void* result, int value)
{
	volatile int state = 0;
	value = self->getter->get(value);
	boost::call_once(reinterpret_cast<void (*)()>(reinterpret_cast<void(__cdecl*)()>(((int)&g_005ed620))),
	    *reinterpret_cast<long*>(reinterpret_cast<int*>(((int)&g_0097b11c))));
	Local_005ee210_EnumDesc* descriptor = fn_005ed5c0();
	descriptor->convert(result, &value);
	return result;
}

// INFERRED: EnumPropDescriptor::getIndexValue analog; ecx=self (+0x1c getset ptr), 1 stack arg (object).

typedef unsigned int(__thiscall* Local_005ee310_GetFn)(void*, void*);
extern "C" void __cdecl fn_005ed690();
extern "C" int g_0097b120;
extern "C" char* __cdecl fn_005ed630();
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo();

extern "C" int __fastcall fn_005ee310(void* self, int unusedEdx, void* object)
{
	void* source = *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 0x1c);
	unsigned int index = (*reinterpret_cast<Local_005ee310_GetFn**>(source))[2](source, object);
	boost::call_once(fn_005ed690, *reinterpret_cast<long*>(&g_0097b120));
	char* table = fn_005ed630();

	if (index < static_cast<unsigned int>(
	                *reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc)))
	{
		if (index >= static_cast<unsigned int>(
		                 *reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc)))
			_invalid_parameter_noinfo();
		return (*reinterpret_cast<int**>(table + 0xdc))[index];
	}

	return -1;
}

namespace RBX
{
	template<>
	bool StringConverter<SurfaceType>::convertToValue(const std::string& text, SurfaceType& value)
	{
		return Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(text, value);
	}

	template<>
	std::string StringConverter<SurfaceType>::convertToString(const SurfaceType& value)
	{
		return Reflection::EnumDesc<SurfaceType>::singleton().convertToString(value);
	}
}

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sFunctions>();

namespace RBX
{
	template<>
	bool StringConverter<Controller::InputType>::convertToValue(const std::string& text, Controller::InputType& value)
	{
		return Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(text, value);
	}

	template<>
	std::string StringConverter<Controller::InputType>::convertToString(const Controller::InputType& value)
	{
		return Reflection::EnumDesc<Controller::InputType>::singleton().convertToString(value);
	}

}
#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern void G1_func_005ed620();

void func_005ed620()
{
	G1_func_005ed620();
}

#pragma float_control(pop)

extern void G1_func_005ed690();

void func_005ed690()
{
	G1_func_005ed690();
}
