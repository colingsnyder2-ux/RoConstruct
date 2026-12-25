// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h" // the 2008 service class (the 2007 util/ContentProvider.h singleton was 0x88 B)   // first: later headers include the 2007 file
#include "script/ScriptContext.h"
#include "LuaFunctionCom2008.h"
#include "util/TextureId.h"
#include "CRenderSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Explosion.h"
#include "reflection/reflection.inl"
#include "reflection/type.inl"
#include "script/ScriptEvent.h"

namespace RBX
{
	char sScript[] = "Script";           // doDeclare / getClassName 00586310
	char sLocalScript[] = "LocalScript"; // getClassName 005863c0

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.
}

using namespace RBX;

const Reflection::PropDescriptor<Script, std::string> Script::prop_EmbeddedSourceCode(
    "Source", "Data", &Script::getEmbeddedCode, &Script::setEmbeddedCode, Reflection::PropertyDescriptor::LEGACY);
const Reflection::PropDescriptor<Script, ContentId> Script::prop_SourceCodeId(
    "LinkedSource", "Data", &Script::getScriptId, &Script::setScriptId, Reflection::PropertyDescriptor::LEGACY);
Reflection::BoundProp<bool, true> Script::prop_Disabled(
    "Disabled", "Behavior", &Script::disabled, Reflection::PropertyDescriptor::STANDARD);

static boost::shared_ptr<const std::string> helloWorld;
static boost::once_flag flagInitScriptCpp = BOOST_ONCE_INIT;

void initScriptCpp() // 005862a0 (boost::call_once target)
{
	helloWorld.reset(new std::string("print(\"Hello world!\")\r\n"));
}

Script::Script() // 00586960
    : DescribedCreatable("Script"),
      disabled(false),
      owner(NULL)
{
	boost::call_once(&initScriptCpp, flagInitScriptCpp);
	embeddedSource = helloWorld;
}

LocalScript::LocalScript() // 00586d70
{
	setName("LocalScript");
}

Script::~Script() // 00585e40
{
}

LocalScript::~LocalScript() // 00586eb0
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
		requestCode(); // prefetch the script source when entering a provider
}

// INFERRED: ContentProvider::requestContentString (00562730, exact) is not declared
extern "C" boost::shared_ptr<const std::string>* __fastcall fn_00562730(
    RBX::ContentProvider* self, int unusedEdx, boost::shared_ptr<const std::string>* result, const RBX::ContentId& id);

CString applicationBaseUrlText;

CString applicationBaseUrl()
{
	return applicationBaseUrlText;
}

STDMETHODIMP CLuaFunction::Slot8(DWORD, void** result)
{
	AFX_MAINTAIN_STATE2 state(AfxGetAppModuleState());
	if (result)
		*result = makeSafeArray(0);
	return E_NOTIMPL;
}

namespace RBX
{
	namespace Reflection
	{
		template TextureId Value::get<TextureId>() const;

		template<>
		void TypedPropertyDescriptor<TextureId>::setVariant(DescribedBase* instance, const Value& value) const
		{
			getset->setValue(instance, value.get<TextureId>());
		}

	}

}

// INFERRED: sub_0049a260 (placeholder name for 0049a260)

namespace RBX
{
	boost::shared_ptr<Object> __stdcall sub_0049a260()
	{
		return Creatable<Instance>::create<Hole>();
	}

}

// INFERRED: sub_005c0e50 (placeholder name for 005c0e50)

namespace RBX
{
	boost::shared_ptr<Object> __stdcall sub_005c0e50()
	{
		return Creatable<Instance>::create<Explosion>();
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

// removed: prop_SkyRt is initialized by its gated unit.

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

template class boost::function1<void, RBX::Security::Context*, std::allocator<boost::function_base> >;
template class boost::function1<void, void*, std::allocator<boost::function_base> >;
template class boost::shared_ptr<std::string const>;
template void RBX::Name::callDoDeclare<RBX::sScript>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item,
    sRenderSettings>::Creator::create() const;

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	namespace Lua
	{
		YieldingThreads::YieldingThreads(ScriptContext* context) : context(context) {}

		void YieldingThreads::queueWaiter(lua_State* L)
		{
			queueWaiter(L, 0.0);
		}

		void YieldingThreads::queueWaiter(lua_State* L, double delay)
		{
			RobloxExtraSpace::get(L)->yieldCaptured = true;
			waitingThreads.push_back(WaitingThread(L, delay));
		}

		void YieldingThreads::resume(Heartbeat heartbeat)
		{
			if (waitingThreads.empty())
				return;
			std::vector<WaitingThread> copy = waitingThreads;
			waitingThreads.erase(waitingThreads.begin(), waitingThreads.end());
			for (std::vector<WaitingThread>::iterator it = copy.begin(); it != copy.end(); ++it)
			{
				if (it->thread->empty())
					continue;
				it->elapsedTime += heartbeat.step;
				if (it->elapsedTime < it->requestedDelay)
				{
					waitingThreads.push_back(*it);
					continue;
				}
				lua_State* L = it->thread->thread();
				const int oldTop = lua_gettop(L);
				lua_pushnumber(L, it->elapsedTime);
				lua_pushnumber(L, heartbeat.time);
				context->resume(L, 2);
				lua_settop(L, oldTop);
			}
		}
	}
}
#pragma float_control(pop)
