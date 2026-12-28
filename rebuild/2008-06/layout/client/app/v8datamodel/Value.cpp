// Value.cpp
// Conversions of reflected values between strings and typed values such as mesh IDs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#include "v8datamodel/Value.h"
#include "util/Sound.h"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h" // first: MFC/ATL before windows.h; CLuaFunction
#include "LuaArgs.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "util/MeshIdType.h"
#include <atlsafe.h>
#include "LogReports.h"
#include "reflection/signal.inl"
#include "v8tree/ServiceFind.h"
#include "LogManager.h"

namespace RBX
{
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

#define NATIVE_APPUNIT634_VALUE(T, N, D) \
	template <> \
	const T Value<T, N>::defaultValue = D; \
	template <> \
	Reflection::BoundProp<T, 1> Value<T, N>::desc_Value( \
	    "Value", "Data", &Value<T, N>::value, &Value<T, N>::onValueChanged, Reflection::PropertyDescriptor::STANDARD); \
	template <> \
	Reflection::SignalDesc<Value<T, N>, void(T)> Value<T, N>::desc_ValueChanged("Changed", "value");

	NATIVE_APPUNIT634_VALUE(int, sIntValue, 0)
	NATIVE_APPUNIT634_VALUE(bool, sBoolValue, false)
	NATIVE_APPUNIT634_VALUE(double, sDoubleValue, 0)
	NATIVE_APPUNIT634_VALUE(std::string, sStringValue, std::string())
	NATIVE_APPUNIT634_VALUE(G3D::Vector3, sVector3Value, G3D::Vector3())
	NATIVE_APPUNIT634_VALUE(G3D::CoordinateFrame, sCFrameValue, G3D::CoordinateFrame())
	NATIVE_APPUNIT634_VALUE(G3D::Color3, sColor3Value, G3D::Color3())
	NATIVE_APPUNIT634_VALUE(BrickColor, sBrickColorValue, BrickColor::random())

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
}

void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);

// COM entry point that calls the wrapped Lua function with the variant args and returns its result.
STDMETHODIMP CLuaFunction::Call(VARIANT arg1, VARIANT arg2, VARIANT arg3, VARIANT arg4, VARIANT* result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	try
	{
		LuaArgs args;
		args.push(arg1);
		args.push(arg2);
		args.push(arg3);
		args.push(arg4);
		std::auto_ptr<RBX::Reflection::ValueCollection> values;
		{
			RBX::DataModel::Lock lock(dataModel);
			RBX::ScriptContext* scriptContext = RBX::ServiceProvider::create<RBX::ScriptContext>(dataModel.get());
			RBX::Security::Impersonator impersonate(identity);
			values = scriptContext->call(function, args.values);
		}
		if (!values->empty())
			valueToVariant(&values->front(), result);
		return S_OK;
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "CLuaFunction::Call failed, %s", e.what());
		return LogManager::ReportExceptionAsCOMError(CLSID_LuaFunction, e);
	}
}

// Value::genericConvert<MeshId>

namespace RBX
{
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

#pragma float_control(precise, on, push)

#pragma float_control(pop)

#pragma float_control(precise, on, push)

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
				    ContentId>(); // call 0056cd80 (registry singleton<ContentId>), not singleton<MeshId> 00615490
			}
			return genericConvert<MeshId>();
		}
	}
}
#pragma float_control(pop)
