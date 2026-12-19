// =============================================================================
// Script.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/Script.cpp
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

#include "util/NativeContentProvider.h"   // the 2008 service class (the 2007 util/ContentProvider.h singleton was 0x88 B)   // first: later headers include the 2007 file
#include "script/Script.h"
#include "script/ScriptContext.h"
#include "v8tree/Service.h"
#include "boost/thread/once.hpp"

namespace RBX
{
	char sScript[] = "Script";             // doDeclare / getClassName 00586310
	char sLocalScript[] = "LocalScript";   // getClassName 005863c0

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}
	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.
}

using namespace RBX;

const Reflection::PropDescriptor<Script, std::string> Script::prop_EmbeddedSourceCode(
	"Source",
	"Data",
	&Script::getEmbeddedCode,
	&Script::setEmbeddedCode,
	Reflection::PropertyDescriptor::LEGACY);
const Reflection::PropDescriptor<Script, ContentId> Script::prop_SourceCodeId(
	"LinkedSource",
	"Data",
	&Script::getScriptId,
	&Script::setScriptId,
	Reflection::PropertyDescriptor::LEGACY);
Reflection::BoundProp<bool, true> Script::prop_Disabled(
	"Disabled",
	"Behavior",
	&Script::disabled,
	Reflection::PropertyDescriptor::STANDARD);

static boost::shared_ptr<const std::string> helloWorld;
static boost::once_flag flagInitScriptCpp = BOOST_ONCE_INIT;

void initScriptCpp()   // 005862a0 (boost::call_once target)
{
	helloWorld.reset(new std::string("print(\"Hello world!\")\r\n"));
}

Script::Script()   // 00586960
	: DescribedCreatable("Script"),
	disabled(false),
	owner(NULL)
{
	boost::call_once(&initScriptCpp, flagInitScriptCpp);
	embeddedSource = helloWorld;
}

LocalScript::LocalScript()   // 00586d70
{
	setName("LocalScript");
}

Script::~Script()   // 00585e40
{
}

LocalScript::~LocalScript()   // 00586eb0
{
}

void Script::setEmbeddedCode(const std::string& value)
{
	if (getEmbeddedCode() != value)
	{
		embeddedSource.reset(new std::string(value));
		raisePropertyChanged(prop_EmbeddedSourceCode);
	}
}

void Script::setScriptId(const ContentId& value)
{
	if (getScriptId() != value)
	{
		scriptId = value;
		requestCode();
		raisePropertyChanged(prop_SourceCodeId);
	}
}

void Script::onAncestorChanged(const AncestorChanged& event)
{
	Instance::onAncestorChanged(event);
	IScriptOwner* newOwner = NULL;
	Instance* parent = this->getParent();
	while (parent)
	{
		IScriptOwner* parentOwner = dynamic_cast<IScriptOwner*>(parent);
		if (parentOwner)
		{
			newOwner = parentOwner->scriptShouldRun(this);
			if (newOwner)
				break;
		}
		parent = parent->getParent();
	}
	if (newOwner != owner)
	{
		if (owner)
			owner->releaseScript(this);
		owner = newOwner;
		ScriptContext* sc = ServiceProvider::find<ScriptContext>(this);
		if (sc)
		{
			sc->removeScript(this);
			if (owner)
				owner->runScript(this, sc);
		}
	}
}

void Script::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	if (ScriptContext* sc = ServiceProvider::find<ScriptContext>(oldProvider))
	{
		sc->removeScript(this);
	}
	if (newProvider)
		requestCode();	// prefetch the script source when entering a provider
}

// INFERRED: ContentProvider::requestContentString (00562730, registry placeholder func_00562730, exact) is not declared
extern "C" boost::shared_ptr<const std::string>* __fastcall fn_00562730(RBX::ContentProvider* self, int unusedEdx,
	boost::shared_ptr<const std::string>* result, const RBX::ContentId& id);

template class boost::function1<void,RBX::Security::Context *,std::allocator<boost::function_base> >;
template class boost::function1<void,void *,std::allocator<boost::function_base> >;
template class boost::shared_ptr<std::string const >;

template void RBX::Name::callDoDeclare<RBX::sScript>();

#include <afxwin.h>

CString applicationBaseUrlText;

CString applicationBaseUrl()
{
	return applicationBaseUrlText;
}

#include <afxstat_.h>
#include "LuaFunctionCom2008.h"

STDMETHODIMP CLuaFunction::Slot8(DWORD, void** result)
{
	AFX_MAINTAIN_STATE2 state(AfxGetAppModuleState());
	if (result)
		*result = makeSafeArray(0);
	return E_NOTIMPL;
}

#include "reflection/type.h"
#include "util/TextureId.h"
#include <boost/any.hpp>

namespace RBX { namespace Reflection {
		template<class T> T Value::get() const
		{
			if (isType<T>()) return boost::any_cast<const T&>(value);
			Value copy(*this);
			return copy.convert<T>();
		}
		template TextureId Value::get<TextureId>() const;
}}

#include "reflection/reflection.h"
#include "util/Name.h"

namespace RBX
{
	namespace Reflection
	{

		template<>
		void TypedPropertyDescriptor<TextureId>::setVariant(DescribedBase* instance, const Value& value) const
		{
			getset->setValue(instance, value.get<TextureId>());
		}

	}
}

#include "CRenderSettings.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item, sRenderSettings>::Creator::create() const;

// INFERRED: sub_00415150 (placeholder name for 00415150 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/Instance.h"
#include "boost/shared_ptr.hpp"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_00415150()
	{
		return Creatable<Instance>::create<ChangeHistoryService>();
	}

}

// INFERRED: sub_0044d560 (placeholder name for 0044d560 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Team.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_0044d560()
	{
		return Creatable<Instance>::create<Team>();
	}

}

// INFERRED: sub_0048eda0 (placeholder name for 0048eda0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_0048eda0()
	{
		return Creatable<Instance>::create<BodyVelocity>();
	}

}

// INFERRED: sub_0049a260 (placeholder name for 0049a260 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Feature.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_0049a260()
	{
		return Creatable<Instance>::create<Hole>();
	}

	// INFERRED: sub_0049a4d0 (placeholder name for 0049a4d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

	boost::shared_ptr<Object> __stdcall sub_0049a4d0()
	{
		return Creatable<Instance>::create<Script>();
	}

}

// INFERRED: sub_004b2df0 (placeholder name for 004b2df0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/JointInstance.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_004b2df0()
	{
		return Creatable<Instance>::create<Glue>();
	}

}

// INFERRED: sub_004b3060 (placeholder name for 004b3060 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "V8DataModel/JointInstance.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_004b3060()
	{
		return Creatable<Instance>::create<Glue>();
	}

}

// INFERRED: sub_005c0be0 (placeholder name for 005c0be0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/DebrisService.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_005c0be0()
	{
		return Creatable<Instance>::create<DebrisService>();
	}

}

// INFERRED: sub_005c0e50 (placeholder name for 005c0e50 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Explosion.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_005c0e50()
	{
		return Creatable<Instance>::create<Explosion>();
	}

	// INFERRED: sub_005c1330 (placeholder name for 005c1330 from the identity tier; body byte-proved against the native headers by the placeholder lane)

	boost::shared_ptr<Object> __stdcall sub_005c1330()
	{
		return Creatable<Instance>::create<DebrisService>();
	}

}

// INFERRED: no class header was provided. Vtable slots are written through
// unknown-global vtable symbols at the offsets shown in the disassembly.

extern "C" void __fastcall fn_0055b7e0(void* self, int unusedEdx); // RBX::Instance::Instance()

extern "C" char g_0082d3b4[];
extern "C" char g_0082d3a8[];
extern "C" char g_0082d3a0[];
extern "C" char g_0082d398[];
extern "C" char g_0082d388[];
extern "C" char g_0082d378[];
extern "C" char g_0082d368[];
extern "C" char g_0082d358[];
extern "C" char g_0082d348[];
extern "C" char g_0082d338[];

extern "C" void* __fastcall fn_005543b0(void* self, int unusedEdx)
{
	fn_0055b7e0(self, 0);
	void** p = (void**)self;
	p[0x00 / 4] = g_0082d3b4;
	p[0x10 / 4] = g_0082d3a8;
	p[0x14 / 4] = g_0082d3a0;
	p[0x20 / 4] = g_0082d398;
	p[0x24 / 4] = g_0082d388;
	p[0x44 / 4] = g_0082d378;
	p[0x64 / 4] = g_0082d368;
	p[0x84 / 4] = g_0082d358;
	p[0xa4 / 4] = g_0082d348;
	p[0xc4 / 4] = g_0082d338;
	return self;
}

// INFERRED: sub_00408f50 (placeholder name for 00408f50 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_00408f50()
	{
		return Creatable<Instance>::create<CRenderSettings>();
	}

}

// INFERRED: sub_00406020 (placeholder name for 00406020 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/RunStateOwner.h"

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_00406020()
	{
		return Creatable<Instance>::create<RunService>();
	}

}

#include "v8datamodel/Sky.h"

// removed: prop_SkyRt is initialized by its gated unit.

// =============================================================================
// Fn_00586b10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/Fn_00586b10.cpp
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

#include "util/NativeContentProvider.h"

namespace RBX
{
	boost::shared_ptr<const std::string> Script::requestCode()
	{
		if (scriptId.isNull())
			return embeddedSource;
		if (ContentProvider* provider = ServiceProvider::create<ContentProvider>(this))
			return provider->sub_00562730(scriptId);
		return boost::shared_ptr<const std::string>();
	}
}
