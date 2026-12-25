// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#include "v8datamodel/Value.h"
#include "util/Sound.h"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"   // first: MFC/ATL before windows.h; CLuaFunction
#include "LuaArgs.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "util/MeshIdType.h"
#include "reflection/Metadata.h"
#include <atlsafe.h>
#include "reflection/reflection.inl"
#include "v8tree/Service.inl"
#include "reflection/signal.inl"
#include "reflection/type.inl"
#include "v8datamodel/Sparkles.h"
#include "CWorkspace.h"
#include <stdlib.h>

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

	// util/Object.h declares Creator::create() only (same definition as AppUnit48C_2008Creators.cpp): slot 0 of
	// each Value Creator vtable, 00639f20..0063a3f0 (175 B each).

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

namespace RBX { namespace Reflection {
template float& Value::genericConvert<float>();
}}

namespace RBX { namespace Reflection {
template bool Value::get<bool>() const;
template float Value::get<float>() const;
template int Value::get<int>() const;
template Soundscape::SoundId Value::get<Soundscape::SoundId>() const;
}}

namespace RBX
{
	template const Name& Name::declare<sScriptContext>();
	template ScriptContext* ServiceProvider::create<ScriptContext>() const;
	template boost::shared_ptr<Object> FactoryProduct<ScriptContext, Instance, sScriptContext>::Creator::create() const;
}

extern void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);              // 00416370
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const std::exception&);   // 00429360

// 0042e0c0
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

template class boost::shared_ptr<RBX::ScriptContext>;

template void RBX::Name::callDoDeclare<RBX::sVector3Value>(); // 00633560
template void RBX::Name::callDoDeclare<RBX::sColor3Value>();  // 00633580

// 006154e0: Value::genericConvert<MeshId>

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

extern void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);

SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection* values) {
    ATL::CComSafeArray<VARIANT> array;
    array.Create(static_cast<ULONG>(values->size()));
    for (unsigned int i = 0; i < values->size(); i++)
        { RBX::Reflection::Value* value=&(*values)[i]; VARIANT* dest=&array[(LONG)i]; valueToVariant(value,dest); }
    return array.Detach();
}

template class ATL::CComSafeArray<tagVARIANT,12>;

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

// 004a0c90
template class boost::signal3<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >),std::allocator<void> > >;

// 00563f60 ??$any_cast@AAN@boost@@YAAANAAVany@0@@Z: explicit template instantiation

template double & boost::any_cast<double &>(boost::any &);

// 0042d3f0 ??$create@VScriptContext@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VScriptContext@RBX@@@boost@@XZ: explicit template instantiation

template boost::shared_ptr<RBX::ScriptContext> RBX::Creatable<RBX::Instance>::create<RBX::ScriptContext>();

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

// 006154e0: Value::genericConvert<MeshId> (draft)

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

// 00563f60

template double & __cdecl boost::any_cast<double &>(boost::any & operand);

// 0059b650: Value::get<G3D::Color3>() const. The file name is historical: the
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

template G3D::Vector3 boost::any_cast<G3D::Vector3>(const boost::any&);
template G3D::Vector3* boost::any_cast<G3D::Vector3>(boost::any*);

// unit). This conversion copy is kept out of the build and reported for retirement; the Ogre include path above
// (as ViewNewPartChunk.cpp uses) fixes the C1083 OgreMaterial.h failure of RenderLib/Material2008.h.
#if defined(PARTCHUNK_CONVERSION_COPY_ENABLED)
// 004e8250

RBX::ViewNew::PartChunk::~PartChunk()
{
}
#endif

template RBX::Reflection::Value::Value(const float&);

// ---- merged from CameraConstants.cpp ----
namespace RBX
{
	extern const float cameraRadiansToDegrees = 57.2957763671875f;
}

// ---- merged from SparklesEffect.cpp ----
namespace RBX
{
	Effect::Effect() {}

	Effect::~Effect() {}
}

// ---- merged from LaneDummy.cpp ----
struct LaneDummy
{
	~LaneDummy();
	void g();
};

LaneDummy::~LaneDummy() {}

void LaneDummy::g() {}

// ---- merged from WorkspaceFactory.cpp ----
typedef HRESULT(WINAPI* WorkspaceFactory)(ATL::CComObject<CWorkspace>**);
WorkspaceFactory nativeWorkspaceFactory = &ATL::CComObject<CWorkspace>::CreateInstance;

HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown*)
{
	return ATL::CComObject<CWorkspace>::CreateInstance(result);
}

// ---- merged from MetadataContainersLifetime.cpp ----
namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			Members::Members() {}

			bool Members::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Member*>(child) != NULL;
			}

			Member::Member() {}

			Member::~Member() {}

			Properties::Properties() {}

			Properties::~Properties() {}

			Functions::Functions() {}

			Functions::~Functions() {}

			Events::Events() {}

			Events::~Events() {}

			typedef char ItemSize[sizeof(Item) == 0x150 ? 1 : -1];
			typedef char MemberSize[sizeof(Member) == 0x150 ? 1 : -1];
			typedef char PropertiesSize[sizeof(Properties) == 0x130 ? 1 : -1];
			typedef char FunctionsSize[sizeof(Functions) == 0x130 ? 1 : -1];
			typedef char EventsSize[sizeof(Events) == 0x130 ? 1 : -1];
		}
	}
}

// ---- merged from SkyPropAtexitStubs.cpp ----
extern "C" void* __fastcall stopgapD_005b15c0(void* self, void*, int flags)
{ // orig base dtor 005b0da0
	if (flags & 1)
		free(self);
	return self;
}

extern "C" void* __fastcall stopgapD_005b6e20(void* self, void*, int flags)
{ // orig base dtor 005b6a40
	if (flags & 1)
		free(self);
	return self;
}

extern "C" void* __fastcall stopgapD_005e1de0(void* self, void*)
{
	return self;
}

extern "C" void* stopgapD_005a3050(void)
{
	return 0;
}

extern "C" void __fastcall stopgapD_00699c60(void*, void*, int, int, int, int) {}

extern "C" void __fastcall stopgapD_0065a5d0(void*, void*, int, int, int, int, int) {}

extern "C" void stopgapD_007fb770(void) {}

extern "C" void stopgapD_007fcac0(void) {}

extern "C" void stopgapD_007ff500(void) {}

// ---- Sky prop_SkyRt atexit destructors: orig: if(p=prop.ptr) free(p); prop.vtable = 0x80b730 (base BoundProp vtbl).
// INFERRED: layout {vtbl@+0, ..., ptr@+0x18} from disasm (e.g. 976198/9761b0). Operates on a dummy, not the real static.
struct StopgapSkyProp
{
	void* vtbl;
	char pad[0x14];
	void* ptr;
};

static StopgapSkyProp g_stopgapSkyProp = {0};

static void stopgapSkyDtor()
{
	if (g_stopgapSkyProp.ptr)
	{
		free(g_stopgapSkyProp.ptr);
		g_stopgapSkyProp.ptr = 0;
	}
}

extern "C" void stopgapD_007fdd90(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007fe0b0(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007ff340(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007ff3c0(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007ff400(void)
{
	stopgapSkyDtor();
}

// ALIAS: @fn_005b15c0@12=@stopgapD_005b15c0@12
// ALIAS: @fn_005b6e20@12=@stopgapD_005b6e20@12
// ALIAS: @fn_005e1de0@8=@stopgapD_005e1de0@8
// ALIAS: _fn_005a3050=_stopgapD_005a3050
// ALIAS: @fn_00699c60@24=@stopgapD_00699c60@24
// ALIAS: _fn_007fb770=_stopgapD_007fb770
// ALIAS: _fn_007fcac0=_stopgapD_007fcac0
// ALIAS: _fn_007ff500=_stopgapD_007ff500
// Sky: one distinct wanted spelling (not currently in unresolved.json); five addresses cannot share one name, bind to first.
// ALIAS: ??__F?prop_SkyRt@Sky@RBX@@2V?$BoundProp@VTextureId@RBX@@$00@Reflection@2@A@@YAXXZ=_stopgapD_007fdd90
