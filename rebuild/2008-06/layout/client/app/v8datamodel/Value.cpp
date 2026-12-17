// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 native RBX::Value<T, sXValue> instances other than Value<double> (application range 00634000..00640000),
// inactive. The class template, its descriptor statics and the class-name arrays are declared by the committed
// read-only native v8datamodel/Value.h; ValueDouble2008.cpp (value-double2008-working.json) owns T = double.
// Evidence (verified by tests/record_native_app_unit634_2008.py):
//   * RTTI .?AV?$Value@H$1?sIntValue@RBX@@3PADA@RBX@@, _N sBoolValue, basic_string sStringValue, Vector3 sVector3Value,
//     CoordinateFrame sCFrameValue, Color3 sColor3Value, BrickColor sBrickColorValue (non-const char arrays, 3PADA);
//     the 2008 binary has no Value<float>.
//   * The shared_count<Value<T>*, Deleter> instances 00635150..00636210 (creatable-shared-count) give the per-T order
//     int, bool, double, string, Vector3, CFrame, Color3, BrickColor; the instances below follow it.
//   * Each Value<T> body (constructor, desc_Value BoundProp<T, 1>("Value", "Data", +0x130, onValueChanged, STANDARD),
//     desc_ValueChanged SignalDesc<Value, void(T)>("Changed", "value")) has the DoubleValue shape; the allocation
//     sizes are read from the create<T> bodies by the recorder.
#include "v8datamodel/Value.h"
#include "util/Object.h"

namespace RBX
{
	char sIntValue[] = "IntValue";
	char sBoolValue[] = "BoolValue";
	char sStringValue[] = "StringValue";
	char sVector3Value[] = "Vector3Value";
	char sCFrameValue[] = "CFrameValue";
	char sColor3Value[] = "Color3Value";
	char sBrickColorValue[] = "BrickColorValue";
	char sObjectValue[] = "ObjectValue";

	// Template members the shared headers only declare (same definitions as ValueDouble2008.cpp / ClickDetector.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	namespace Reflection
	{
		// SignalDescImpl<1, S> members reflection/signal.h only declares (as in ValueDouble2008.cpp).
		template<typename S>
		SignalDescImpl<1, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<typename S>
		boost::signals::connection SignalDescImpl<1, S>::connectGeneric(SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}
	}

	// util/Object.h declares Creator::create() only (same definition as AppUnit48C_2008Creators.cpp): slot 0 of
	// each Value Creator vtable, 00639f20..0063a3f0 (175 B each).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	// The constructors copy the class's defaultValue: a load of the constant for int / bool, a copy from the
	// statics std::string 0097d280 (initializer 007f86a0), Vector3 009611c0 (static zero data), CoordinateFrame
	// 0097d3a0 (initializer 007f8760), Color3 0097d320 (zero-filled, no initializer: empty Color3()) and BrickColor
	// 0097d3ec (initializer 007f8820 calls BrickColor::random 005b5ee0).
	template<typename ValueType, const char* ClassName>
	Value<ValueType, ClassName>::Value()
		: value(defaultValue)
	{
		setName("Value");
	}

	template<typename ValueType, const char* ClassName>
	bool Value<ValueType, ClassName>::askSetParent(const Instance*) const
	{
		return true;
	}

	template<typename ValueType, const char* ClassName>
	void Value<ValueType, ClassName>::onValueChanged(const Reflection::PropertyDescriptor&)
	{
		desc_ValueChanged.fire(this, value);
	}

#define NATIVE_APPUNIT634_VALUE(T, N, D) \
	template<> \
	const T Value<T, N>::defaultValue = D; \
	template<> \
	Reflection::BoundProp<T, 1> Value<T, N>::desc_Value("Value", "Data", &Value<T, N>::value, &Value<T, N>::onValueChanged, Reflection::PropertyDescriptor::STANDARD); \
	template<> \
	Reflection::SignalDesc<Value<T, N>, void(T)> Value<T, N>::desc_ValueChanged("Changed", "value"); \
	template class Value<T, N>; \
	template boost::shared_ptr<Value<T, N> > Creatable<Instance>::create<Value<T, N> >();

	// Dynamic initializers in this order: 007f85b0..007f8630 (int, bool), [007f8650 / 007f8680 DoubleValue,
	// ValueDouble2008.cpp], 007f86a0..007f8860 (string, Vector3, CFrame, Color3, BrickColor).
	NATIVE_APPUNIT634_VALUE(int, sIntValue, 0)
	NATIVE_APPUNIT634_VALUE(bool, sBoolValue, false)
	NATIVE_APPUNIT634_VALUE(std::string, sStringValue, std::string())
	NATIVE_APPUNIT634_VALUE(G3D::Vector3, sVector3Value, G3D::Vector3())
	NATIVE_APPUNIT634_VALUE(G3D::CoordinateFrame, sCFrameValue, G3D::CoordinateFrame())
	NATIVE_APPUNIT634_VALUE(G3D::Color3, sColor3Value, G3D::Color3())
	NATIVE_APPUNIT634_VALUE(BrickColor, sBrickColorValue, BrickColor::random())
#undef NATIVE_APPUNIT634_VALUE

	// Creator::create for every Value class (DoubleValue's 0063a080 too; create<DoubleValue> 00639800 is counted by
	// value-double2008-working.json).
	template boost::shared_ptr<Object> FactoryProduct<IntValue, Instance, sIntValue>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<BoolValue, Instance, sBoolValue>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<DoubleValue, Instance, sDoubleValue>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<StringValue, Instance, sStringValue>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<Vector3Value, Instance, sVector3Value>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<CFrameValue, Instance, sCFrameValue>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<Color3Value, Instance, sColor3Value>::Creator::create() const;
	template boost::shared_ptr<Object> FactoryProduct<BrickColorValue, Instance, sBrickColorValue>::Creator::create() const;

	// ObjectValue (Value.h): desc_Value RefPropDescriptor<ObjectValue, Instance> 0097d364 (initializer 007f8880:
	// getValue 00565e30, setValue 0063a920, STANDARD), desc_ValueChanged 0097d330 (initializer 007f88c0).
	Reflection::RefPropDescriptor<ObjectValue, Instance> ObjectValue::desc_Value("Value", "Data", &ObjectValue::getValue, &ObjectValue::setValue, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<ObjectValue, void(boost::shared_ptr<Instance>)> ObjectValue::desc_ValueChanged("Changed", "value");

	Instance* ObjectValue::getValue() const
	{
		return value.get();
	}

	// 0063a920: compare, assign shared_from(newValue), raisePropertyChanged(desc_Value), fire desc_ValueChanged.
	void ObjectValue::setValue(Instance* newValue)
	{
		if (value.get() != newValue)
		{
			value = shared_from(newValue);
			raisePropertyChanged(desc_Value);
			desc_ValueChanged.fire(this, value);
		}
	}

	// 00637ae0: the classDescriptor calls in the order the original makes them (the DoubleValue one is 00636b50).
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
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::TSignalDesc<void __cdecl(G3D::Color3)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(G3D::CoordinateFrame)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(G3D::Vector3)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(RBX::BrickColor)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(bool)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(int)>;
template class RBX::Reflection::TSignalDesc<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >)>;
template class RBX::Reflection::TypedPropertyDescriptor<RBX::Instance *>;
template class boost::function1<void,G3D::Color3,std::allocator<void> >;
template class boost::function1<void,G3D::CoordinateFrame,std::allocator<void> >;
template class boost::function1<void,G3D::Vector3,std::allocator<void> >;
template class boost::function1<void,RBX::BrickColor,std::allocator<void> >;
template class boost::function1<void,bool,std::allocator<void> >;
template class boost::function1<void,double,std::allocator<void> >;
template class boost::function1<void,int,std::allocator<void> >;
template class boost::function1<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<void> >;
template class boost::function<void __cdecl(G3D::Color3),std::allocator<void> >;
template class boost::function<void __cdecl(G3D::CoordinateFrame),std::allocator<void> >;
template class boost::function<void __cdecl(G3D::Vector3),std::allocator<void> >;
template class boost::function<void __cdecl(RBX::BrickColor),std::allocator<void> >;
template class boost::function<void __cdecl(bool),std::allocator<void> >;
template class boost::function<void __cdecl(boost::shared_ptr<RBX::Instance>),std::allocator<void> >;
template class boost::function<void __cdecl(int),std::allocator<void> >;
template class boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),std::allocator<void> >;
template class boost::mpl::integral_c<unsigned int,4>;
template class boost::signal1<void,G3D::Color3,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(G3D::Color3),std::allocator<void> > >;
template class boost::signal1<void,G3D::CoordinateFrame,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(G3D::CoordinateFrame),std::allocator<void> > >;
template class boost::signal1<void,G3D::Vector3,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(G3D::Vector3),std::allocator<void> > >;
template class boost::signal1<void,RBX::BrickColor,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(RBX::BrickColor),std::allocator<void> > >;
template class boost::signal1<void,bool,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(bool),std::allocator<void> > >;
template class boost::signal1<void,int,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(int),std::allocator<void> > >;
template class boost::signal1<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),std::allocator<void> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::any> >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::signals::connection> >;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::signals::trackable const *> >;
template class std::allocator<RBX::Reflection::SignatureDescriptor::Item>;
template class std::allocator<boost::signals::connection>;
template class std::allocator<std::_List_nod<boost::signals::connection,std::allocator<boost::signals::connection> >::_Node *>;
template class std::vector<boost::any,std::allocator<boost::any> >;
template class std::vector<boost::signals::trackable const *,std::allocator<boost::signals::trackable const *> >;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sIntValue>();
template void RBX::Name::callDoDeclare<RBX::sBoolValue>();
template void RBX::Name::callDoDeclare<RBX::sStringValue>();
template void RBX::Name::callDoDeclare<RBX::sCFrameValue>();
template void RBX::Name::callDoDeclare<RBX::sBrickColorValue>();

namespace RBX {
ObjectValue::ObjectValue()
{
    std::string name("Value");
    Instance::setName(name);
}
}

#include "reflection/type.h"
#include "util/Utilities.h"
#include "G3D/format.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "G3D/CoordinateFrame.h"
#include "v8datamodel/BrickColor.h"
#include <stdexcept>

namespace RBX { namespace Reflection {
template<class T> T& Value::genericConvert() {
    T* id = boost::any_cast<T>(&value);
    if (id) return *id;
    if (isType<std::string>()) {
        T v;
        if (StringConverter<T>::convertToValue(*boost::any_cast<std::string>(&value),v)) {
            value = v;
            _type = &Type::singleton<T>();
            return *boost::any_cast<T>(&value);
        }
    }
    throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.c_str(), Type::singleton<T>().tag.c_str()));
}
template float& Value::genericConvert<float>();
}}

#include "util/Sound.h"

namespace RBX { namespace Reflection {
template<class T> T Value::get() const {
    if (isType<T>()) return boost::any_cast<const T&>(value);
    Value copy(*this);
    return copy.convert<T>();
}
template bool Value::get<bool>() const;
template float Value::get<float>() const;
template int Value::get<int>() const;
template Soundscape::SoundId Value::get<Soundscape::SoundId>() const;
}}

// 2008-06 native rows of the CLuaFunction translation unit of the application range 00424000..00430000 (inactive).
// Verified by tests/record_native_app_unit424_2008.py; the unit map is in its receipt.
//
// The CLuaFunction unit (0042cf40..0042e45f: the COM object CComObject<CLuaFunction> 0080ebd8, LuaArgs::push 0042db20)
// reaches the ScriptContext service and is, in link order, the first to emit these RBX template COMDATs:
//   * Name::doDeclare<sScriptContext>() 0042ced0 (pushes the class-name array "ScriptContext") and its
//     Name::callDoDeclare<sScriptContext>() 0042d090 (5-byte jmp);
//   * ServiceProvider::doGetClassIndex<ScriptContext>() 0042d030 and callDoGetClassIndex<ScriptContext>() 0042d180;
//   * ServiceProvider::create<ScriptContext>() const 0042dfd0 (callers: CLuaFunction 0042e229 and the app units
//     00453f59..) and the find<ScriptContext>() const 0042de90 it calls. find is emitted here only through create and
//     is not exact: the original calls ~shared_ptr<Instance> out of line (00600660) where the native boost header
//     inlines it (the same open row shape as find<C>() 00490af0.. in app-unit48c-2008);
//   * Creatable<Instance>::create<ScriptContext>() 0042d3f0 (malloc 0x1f8 = sizeof(ScriptContext), constructor
//     005ae490) with its shared_ptr<ScriptContext>(ScriptContext*, Deleter) 0042d2c0;
//   * FactoryProduct<ScriptContext, Instance, sScriptContext>::Creator::create() const 0042dde0, the only slot of the
//     Creator vtable 00810710 (RTTI .?AVCreator@?$FactoryProduct@VScriptContext@RBX@@VInstance@2@$1?sScriptContext@2@
//     3PADA@RBX@@: the class name is a non-const char array).
// Headers are read-only here (script/ScriptContext.h, v8tree/Service.h, util/Object.h, util/Name.h). Service.h and
// Object.h only declare the ServiceProvider index / find / create templates and Creator::create, so their template
// definitions are given below (the same definitions as ServiceProvider.cpp, AppUnit480_2008PlayerTemplates.cpp and
// AppUnit634_2008Value.cpp).
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"   // first: MFC/ATL before windows.h; CLuaFunction
#include "LuaArgs.h"
#include "v8datamodel/DataModel.h"
#include "util/standardout.h"
#include "script/ScriptContext.h"
#include "v8tree/Service.h"
#include "util/Name.h"
#include "boost/thread/once.hpp"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class> void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}


	template const Name& Name::declare<sScriptContext>();
	template ScriptContext* ServiceProvider::create<ScriptContext>() const;
	template boost::shared_ptr<Object> FactoryProduct<ScriptContext, Instance, sScriptContext>::Creator::create() const;
}

extern void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);              // 00416370
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const std::exception&);   // 00429360

// 0042e0c0 (ILuaFunction slot 7 of CComObject<CLuaFunction>, ret 0x48; catch funclet 0042e350).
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
		return reportWorkspaceSiteError(CLSID_LuaFunction, e);
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::ScriptContext>;

// Name registrations of the original Value unit (00634000 range) that AppUnit634_2008Value.cpp does not instantiate.
// 00633560 'jmp 006332d0' and 00633580 'jmp 006333b0': each tail-calls the doDeclare whose .data name relocation is
// 0095da08 ?sVector3Value@RBX@@3PADA / 0095da24 ?sColor3Value@RBX@@3PADA (registry), between callDoDeclare<sIntValue>
// 00633520 and callDoDeclare<sDoubleValue> 00633540 (AppUnit634_2008Value.cpp / ValueDouble2008.cpp).
// (The former sHint clone row here bound to no target: candidates 00401a00 / 00406700, identity not established.)

template void RBX::Name::callDoDeclare<RBX::sVector3Value>(); // 00633560
template void RBX::Name::callDoDeclare<RBX::sColor3Value>();  // 00633580

// INFERRED: sub_00637a30 (placeholder name for 00637a30 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "reflection/signal.h"

void sub_00637a30(RBX::Reflection::SignalDescImpl<1, void(G3D::Vector3)>::GenericSlotAdapter* self, G3D::Vector3 v)
{
	(*self)(v);
}

// 006154e0: Value::genericConvert<MeshId> (inactive)
#include "util/MeshId.h"
#include "util/MeshIdType.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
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
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<MeshId>().tag.name.c_str()));
		}
	}
}

#include "reflection/Metadata.h"

namespace RBX {
namespace Reflection {
namespace Metadata {
RBX::Reflection::Metadata::Class* Reflection::lookup(const RBX::Reflection::ClassDescriptor& descriptor, bool flag) const
{
    if (classes)
        return classes->lookup(descriptor, flag);
    return 0;
}
}
}
}

#include <afxwin.h>
#include <atlsafe.h>

extern void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);

SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection* values) {
    ATL::CComSafeArray<VARIANT> array;
    array.Create(static_cast<ULONG>(values->size()));
    for (unsigned int i = 0; i < values->size(); i++)
        { RBX::Reflection::Value* value=&(*values)[i]; VARIANT* dest=&array[(LONG)i]; valueToVariant(value,dest); }
    return array.Detach();
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class ATL::CComSafeArray<tagVARIANT,12>;

// 2008-06 native SignalDescImpl<N, S>::GenericSlotAdapter::operator() and ::fire instances (inactive) of the owner
// units listed per row below. The 1-argument operator() body is the inline one of the native reflection/signal.h; the
// 2-argument one is declared only, so it is defined here exactly like AppUnit554RunServiceTemplates.cpp /
// AppUnit628Explosion.cpp (vector<any>(2), args[0] = a, args[1] = b, wrapper->execute).
#include "reflection/property.h"
#include "v8tree/Instance.h"
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include <string>
#include <vector>

namespace RBX
{
	namespace Reflection
	{
		template<class S>
		void SignalDescImpl<2, S>::GenericSlotAdapter::operator()(
			typename boost::function_traits<S>::arg1_type a, typename boost::function_traits<S>::arg2_type b)
		{
			std::vector<boost::any> args(2);
			args[0] = a;
			args[1] = b;
			wrapper->execute(args);
		}
	}
}

using namespace RBX;
using namespace RBX::Reflection;
typedef boost::shared_ptr<Instance> InstancePtr;

#define ADAPTER1(T) template void SignalDescImpl<1, void(T)>::GenericSlotAdapter::operator()(T);
ADAPTER1(std::string)               // 0041b5a0
ADAPTER1(InstancePtr)               // 0049a770
ADAPTER1(double)                    // 00636430
ADAPTER1(G3D::Vector3)              // 006364f0
ADAPTER1(G3D::CoordinateFrame)      // 006365c0
ADAPTER1(G3D::Color3)               // 00636670
ADAPTER1(BrickColor)                // 00636740
template void SignalDescImpl<2, void(std::string, InstancePtr)>::GenericSlotAdapter::operator()(std::string, InstancePtr); // 00491090
template void SignalDescImpl<2, void(std::string, bool)>::GenericSlotAdapter::operator()(std::string, bool);               // 004b35e0
template void SignalDescImpl<2, void(InstancePtr, const PropertyDescriptor*)>::GenericSlotAdapter::operator()(InstancePtr, const PropertyDescriptor*); // 00578670
template void SignalDescImpl<2, void(std::string, int)>::fire(SignalSource*, std::string, int);                            // 004b6040

// 004a0c90 (registry placeholder func_004a0c90): boost::signal3<void, std::string, int, std::string>::operator()
// (thiscall, ret 0x40: hidden unusable result + string, int, string; ecx = TSignalInstance + 0x10). Its only caller is
// SignalDescImpl<3, void(std::string, int, std::string)>::fire 004a0f00 (Client::event_ConnectionFailed, fired by
// Client::OnReceive 004a1070), whose body stays blocked: the core reflection/signal.h has no arity-3 fire (proposal).
// Same explicit-instantiation pattern as the signal2 rows of AppUnit4B0_2008Signals.cpp / AppUnit48C_2008Signals.cpp.
template class boost::signal3<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >),std::allocator<void> > >;

// 00563f60 ??$any_cast@AAN@boost@@YAAANAAVany@0@@Z: explicit template instantiation (generic_templates.py, function form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>

template double & boost::any_cast<double &>(boost::any &);

// 0042d3f0 ??$create@VScriptContext@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VScriptContext@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::ScriptContext> RBX::Creatable<RBX::Instance>::create<RBX::ScriptContext>();

#include <new>

// INFERRED: boost::any::holder<function<void(shared_ptr<Instance>)>>::clone() is `new holder(held)`.
// fn_006a0920 is operator new(size); fn_006343a0 is the holder copy constructor (held = this+8).
extern "C" void* __fastcall fn_006343a0(void* self, int unusedEdx, void* heldSrc);

extern "C" void* __fastcall fn_00634410(char* self, int unusedEdx)
{
    void* mem = ::operator new(0x28);
    if (!mem)
        return 0;
    return fn_006343a0(mem, 0, self + 8);
}

#include <intrin.h>

// INFERRED: slot list layout from disassembly: {begin@+0, end@+0xc/+0x10 of data_t}; vector of 8-byte shared_ptr-like entries.
struct SpCount { void** vtbl; long use; long weak; };
struct SlotEntry { void* px; SpCount* pn; };
struct SlotData { SlotEntry* begin; int pad[2]; SlotEntry* cur; SlotEntry* end; };

extern "C" int __fastcall fn_004d7c00(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004e6300(void* self, int unusedEdx, int arg);
extern "C" void fn_004915b0(void* slot, SlotData** out);

extern "C" int __fastcall fn_004d7c00(void* self, int unusedEdx, int a1, int a2)
{
    // INFERRED: signal member at +0x108; null means no slots connected
    char* sig = (char*)self + 0x108;
    if (*(int*)sig != 0) {
        SlotData* d;
        fn_004915b0(sig, &d);
        for (SlotEntry* it = d->cur; it != d->end; ++it) {
            SlotEntry tmp = *it;
            if (tmp.pn)
                _InterlockedIncrement(&tmp.pn->use);
            fn_004e6300(&tmp, 0, a1);
            fn_004d7c00(it->px, 0, a1, a2);
        }
    }
    return 0;
}

// INFERRED: sub_0063a340 (placeholder name for 0063a340 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Team.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a340()
{
	return Creatable<Instance>::create<Team>();
}

}

// INFERRED: sub_0063a3f0 (placeholder name for 0063a3f0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Clothing.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a3f0()
{
	return Creatable<Instance>::create<Skin>();
}

}

// 006154e0: Value::genericConvert<MeshId> (inactive, draft)

// INFERRED: sub_005c2920 (placeholder name for 005c2920 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Rocket.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c2920()
{
	return Creatable<Instance>::create<Rocket>();
}

}

// INFERRED: sub_00639f20 (placeholder name for 00639f20 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00639f20()
{
	return Creatable<Instance>::create<Skin>();
}

}

// INFERRED: sub_00639fd0 (placeholder name for 00639fd0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00639fd0()
{
	return Creatable<Instance>::create<Skin>();
}

}


struct SlotResult {
    int a0;
    int a4;
    int a8;
    char ac;
};

extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004d81c0(void* self, int unusedEdx, SlotResult* out, int* a2, int a3, int a4);

// INFERRED: arg1 is a hidden return struct, arg2 a signal desc pointer; ecx is unused.
extern "C" SlotResult* __fastcall fn_004d8390(void* self, int unusedEdx, SlotResult* out, void* desc, int a3, int a4)
{
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004d81c0((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->a4 = 0;
    out->a8 = 0;
    out->ac = 0;
    return out;
}

// INFERRED: sub_00637aa0 (placeholder name for 00637aa0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "AppUnit49C_2008/Streaming2008.h"

namespace RBX {
void sub_00637aa0(void* function_obj_ptr, G3D::Color3 a0)
{
	typedef Reflection::SignalDescImpl<1, void(G3D::Color3)>::GenericSlotAdapter FunctionObj;
	FunctionObj* f = reinterpret_cast<FunctionObj*>(function_obj_ptr);
	(*f)(a0);
}
}

// INFERRED: sub_0063a080 (placeholder name for 0063a080 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<RBX::Object> __stdcall sub_0063a080()
{
	return RBX::Creatable<RBX::Instance>::create<RBX::Teams>();
}

}

// 00563f60: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "boost/any.hpp"

template double & __cdecl boost::any_cast<double &>(boost::any & operand);

// 0059b650: Value::get<G3D::Color3>() const (registry placeholder func_0059b650). The file name is historical: the
// body was first attributed to get<Vector3>, but 0059b650 compares the held type against typeid 009463a4
// '??_R0?AVColor3@G3D@@@8' and calls any_cast<const Color3&> 0059a880 (typeid 009463a4) and convert<Color3> 0056efd0
// (jmp genericConvert<Color3> 0056dc00). The exact Value::get<Vector3> 0059b730 (typeid 00946364) lives in
// Inferred_0056f0b0.cpp, which holds the generic Value::get<T> template (type.h declares it only).
// Caller: TypedPropertyDescriptor<Color3>::setVariant (call at 0059b8e6; Vector3 twin calls 0059b730 at 0059b916).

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

// ??1PartChunk@ViewNew@RBX@@UAE@XZ (PartChunk::~PartChunk) converted from the exact server analog src/2008-06/004e8250.cpp; byte-exact vs 2008.
#include "RenderLib/Material2008.h"
#include "ViewNew/RenderBaseMesh.h"
#include "ViewNew/PartChunk.h"

// DUPLICATE: PartChunk::~PartChunk 004e8250 is already byte-exact in native-classes/ViewNewPartChunk.cpp (the class's own
// unit). This conversion copy is kept out of the build and reported for retirement; the Ogre include path above
// (as ViewNewPartChunk.cpp uses) fixes the C1083 OgreMaterial.h failure of RenderLib/Material2008.h.
#if defined(PARTCHUNK_CONVERSION_COPY_ENABLED)
// 004e8250

RBX::ViewNew::PartChunk::~PartChunk()
{
}
#endif
