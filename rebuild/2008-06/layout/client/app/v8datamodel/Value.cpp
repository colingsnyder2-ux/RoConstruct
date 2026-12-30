// Value.cpp
// IntValue, BoolValue, NumberValue, StringValue, Vector3Value, CFrameValue, Color3Value, BrickColorValue, ObjectValue.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters.h" // FilterCharacterOcclusion 00660210 (testOcclusion)
#include "v8tree/ServiceFind.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/Seat.h"
#include "util/Color.h"
#include "v8datamodel/Value.h"
#include "util/Sound.h"
#include "LuaHtmlBinder.h" // first: MFC/ATL before windows.h; CLuaFunction
#include "script/ScriptContext.h"
#include "util/MeshId.h"
#include "reflection/signal.inl"
#include <atlsafe.h>
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Teams.h"


namespace RBX
{
	namespace Reflection
	{
		template<> inline const Type& Type::singleton<MeshId>()
		{
			return Type::singleton<ContentId>();
		}
	}

	char sIntValue[] = "IntValue";
	char sBoolValue[] = "BoolValue";
	char sDoubleValue[] = "NumberValue";
	char sStringValue[] = "StringValue";
	char sVector3Value[] = "Vector3Value";
	char sCFrameValue[] = "CFrameValue";
	char sColor3Value[] = "Color3Value";
	char sBrickColorValue[] = "BrickColorValue";
	char sObjectValue[] = "ObjectValue";

	// util/Object.h declares Creator::create() only: slot 0 of each Value Creator vtable.

	template <typename ValueType, const char* ClassName>
	Value<ValueType, ClassName>::Value() : value(defaultValue)
	{
		setName("Value");
	}

	template <typename ValueType, const char* ClassName>
	bool Value<ValueType, ClassName>::askSetParent(const Instance*) const
	{
		return true;
	}

	template <typename ValueType, const char* ClassName>
	void Value<ValueType, ClassName>::onValueChanged(const Reflection::PropertyDescriptor&)
	{
		desc_ValueChanged.fire(this, value);
	}

#define DEFINE_VALUE_TYPE(T, N, D) \
	template <> \
	const T Value<T, N>::defaultValue = D; \
	template <> \
	Reflection::BoundProp<T, 1> Value<T, N>::desc_Value( \
	    "Value", "Data", &Value<T, N>::value, &Value<T, N>::onValueChanged, Reflection::PropertyDescriptor::STANDARD); \
	template <> \
	Reflection::SignalDesc<Value<T, N>, void(T)> Value<T, N>::desc_ValueChanged("Changed", "value");

	DEFINE_VALUE_TYPE(int, sIntValue, 0)
	DEFINE_VALUE_TYPE(bool, sBoolValue, false)
	DEFINE_VALUE_TYPE(double, sDoubleValue, 0)
	DEFINE_VALUE_TYPE(std::string, sStringValue, std::string())
	DEFINE_VALUE_TYPE(G3D::Vector3, sVector3Value, G3D::Vector3())
	DEFINE_VALUE_TYPE(G3D::CoordinateFrame, sCFrameValue, G3D::CoordinateFrame())
	DEFINE_VALUE_TYPE(G3D::Color3, sColor3Value, G3D::Color3())
	DEFINE_VALUE_TYPE(BrickColor, sBrickColorValue, BrickColor::random())

	Reflection::RefPropDescriptor<ObjectValue, Instance> ObjectValue::desc_Value(
	    "Value", "Data", &ObjectValue::getValue, &ObjectValue::setValue, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<ObjectValue, void(boost::shared_ptr<Instance>)> ObjectValue::desc_ValueChanged(
	    "Changed", "value");

	bool ObjectValue::askSetParent(const Instance*) const
	{
		return true;
	}

	Instance* ObjectValue::getValue() const
	{
		return value.get();
	}

	// compare, assign shared_from(newValue), raisePropertyChanged(desc_Value), fire desc_ValueChanged.
	void ObjectValue::setValue(Instance* newValue)
	{
		if (value.get() != newValue)
		{
			value = shared_from(newValue);
			raisePropertyChanged(desc_Value);
			desc_ValueChanged.fire(this, value);
		}
	}

	// The classDescriptor calls are in the order the original makes them.
	void registerValueClasses()
	{
		IntValue::classDescriptor();
		DoubleValue::classDescriptor();
		BoolValue::classDescriptor();
		StringValue::classDescriptor();
		Vector3Value::classDescriptor();
		CFrameValue::classDescriptor();
		Color3Value::classDescriptor();
		BrickColorValue::classDescriptor();
		ObjectValue::classDescriptor();
	}

	ObjectValue::ObjectValue()
	{
		std::string name("Value");
		Instance::setName(name);
	}

// Value::genericConvert<MeshId>

	namespace Reflection
	{
		// Returns the value as a mesh ID, parsing it from a string if needed.
		template <>
		MeshId& Value::genericConvert<MeshId>()
		{
			MeshId* id = boost::any_cast<MeshId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				MeshId v;
				if (StringConverter<MeshId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<MeshId>();
					return *boost::any_cast<MeshId>(&value);
				}
			}
			throw std::runtime_error(G3D::format(
			    "Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<MeshId>().tag.name.c_str()));
		}
	}
}

SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection* values);
extern template const char* std::basic_string<char>::c_str() const;

// Fills a VARIANT according to the value's type.
void __cdecl valueToVariant(RBX::Reflection::Value* value, VARIANT* result)
{
	if (value->isVoid())
	{
		result->vt = VT_NULL;
		return;
	}
	if (value->isType<int>())
	{
		ATL::CComVariant v(value->cast<int>());
		v.Detach(result);
		return;
	}
	if (value->isType<bool>())
	{
		ATL::CComVariant v(value->cast<bool>());
		v.Detach(result);
		return;
	}
	if (value->isType<float>())
	{
		ATL::CComVariant v(value->cast<float>());
		v.Detach(result);
		return;
	}
	if (value->isType<double>())
	{
		ATL::CComVariant v(value->cast<double>());
		v.Detach(result);
		return;
	}
	if (value->isType<std::string>())
	{
		ATL::CComVariant v(value->cast<std::string>().c_str());
		v.Detach(result);
		return;
	}
	if (value->isType<RBX::ContentId>())
	{
		ATL::CComVariant v(value->cast<RBX::ContentId>().c_str());
		v.Detach(result);
		return;
	}
	if (value->isType<RBX::Reflection::ValueCollection>())
	{
		ATL::CComVariant v(makeSafeArray(
		    const_cast<RBX::Reflection::ValueCollection*>(&value->asRef<RBX::Reflection::ValueCollection>())));
		v.Detach(result);
		return;
	}
	result->vt = VT_EMPTY;
}

// Copies a value list into a new array of VARIANTs.
SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection* values)
{
	ATL::CComSafeArray<VARIANT> array;
	array.Create(static_cast<ULONG>(values->size()));
	for (unsigned int i = 0; i < values->size(); i++)
	{
		RBX::Reflection::Value* value = &(*values)[i];
		VARIANT* dest = &array[(LONG)i];
		valueToVariant(value, dest);
	}
	return array.Detach();
}

using namespace RBX;
using namespace RBX::Reflection;
typedef boost::shared_ptr<Instance> InstancePtr;

#define ADAPTER1(T) template void SignalDescImpl<1, void(T)>::GenericSlotAdapter::operator()(T);
ADAPTER1(std::string)
ADAPTER1(InstancePtr)
ADAPTER1(double)
ADAPTER1(G3D::Vector3)
ADAPTER1(G3D::CoordinateFrame)
ADAPTER1(G3D::Color3)
ADAPTER1(BrickColor)

template G3D::Vector3 boost::any_cast<G3D::Vector3>(const boost::any&);

template RBX::Reflection::Value::Value(const float&);


namespace RBX
{
	namespace Reflection
	{
		// Converts a stored string value into a mesh ID.
		template <>
		MeshId& Value::convert<MeshId>()
		{
			if (isType<std::string>())
			{
				value = MeshId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<
				    ContentId>();
			}
			return genericConvert<MeshId>();
		}
	}
}
