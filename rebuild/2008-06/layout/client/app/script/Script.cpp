// Script.cpp
// Script instance: source code by text or content id, ownership, and yielding thread resumption.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h" // the 2008 service class (the 2007 util/ContentProvider.h singleton was 0x88 B)   // first: later headers include the 2007 file
#include "script/ScriptContext.h"
#include "LuaFunctionCom2008.h"
#include "util/TextureId.h"
#include "v8datamodel/Feature.h"
#include "reflection/reflection.inl"
#include "reflection/type.inl"
#include "LuaBridge2008/LuaArguments2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "script/ThreadRef.h"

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

// Replaces the inline source code and notifies.
void Script::setEmbeddedCode(const std::string& value)
{
	if (getEmbeddedCode() != value)
	{
		embeddedSource.reset(new std::string(value));
		raisePropertyChanged(prop_EmbeddedSourceCode);
	}
}

// Sets the source content id, fetches it and notifies.
void Script::setScriptId(const ContentId& value)
{
	if (getScriptId() != value)
	{
		scriptId = value;
		requestCode();
		raisePropertyChanged(prop_SourceCodeId);
	}
}

// Finds the nearest ancestor that will run the script and moves ownership to it.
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

// Removes the script from the old script context and prefetches source for the new one.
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

CString applicationBaseUrlText;

CString applicationBaseUrl()
{
	return applicationBaseUrlText;
}

// COM stub that returns an empty array and reports not implemented.
STDMETHODIMP CLuaFunction::Slot8(DWORD, void** result)
{
	AFX_MAINTAIN_STATE2 state(AfxGetAppModuleState());
	if (result)
		*result = makeSafeArray(0);
	return E_NOTIMPL;
}

namespace RBX
{
// INFERRED: sub_0049a260 (placeholder name for 0049a260)

// INFERRED: sub_005c0e50 (placeholder name for 005c0e50)

// INFERRED: no class header was provided. Vtable slots are written through unknown-global vtable symbols at the offsets shown in the disassembly.

	bool Script::askSetParent(const Instance*) const
	{
		return true;
	}

	void IScriptOwner::runScript(Script*, ScriptContext*) {}

	void IScriptOwner::releaseScript(Script*) {}

	// Returns the source, either embedded or fetched by content id.
	boost::shared_ptr<const std::string> Script::requestCode()
	{
		if (scriptId.isNull())
			return embeddedSource;
		if (ContentProvider* provider = ServiceProvider::create<ContentProvider>(this))
			return provider->sub_00562730(scriptId);
		return boost::shared_ptr<const std::string>();
	}
}

#pragma float_control(precise, on, push)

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

		// Advances waiting script threads by the heartbeat and resumes those whose wait has ended.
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

namespace RBX
{
	namespace Lua
	{
		int LuaArguments2008::push(const Reflection::Value& value, lua_State* const L)
		{
			if (value.isVoid())
				return 0;

			if (value.isType<int>())
			{
				lua_pushinteger(L, value.cast<int>());
				return 1;
			}
			if (value.isType<bool>())
			{
				lua_pushboolean(L, value.cast<bool>());
				return 1;
			}
			if (value.isType<float>())
			{
				lua_pushnumber(L, value.cast<float>());
				return 1;
			}
			if (value.isType<double>())
			{
				lua_pushnumber(L, value.cast<double>());
				return 1;
			}
			if (value.isType<FunctionRef>())
			{
				lua_pushfunction(L, value.cast<const FunctionRef&>());
				return 1;
			}
			if (value.isType<std::string>())
			{
				lua_pushstring(L, value.cast<const std::string&>().c_str());
				return 1;
			}
			if (value.isType<G3D::Vector3>())
			{
				Vector3Bridge::pushVector3(L, value.cast<const G3D::Vector3&>());
				return 1;
			}
			if (value.isType<G3D::CoordinateFrame>())
			{
				CoordinateFrameBridge::pushCoordinateFrame(L, value.cast<const G3D::CoordinateFrame&>());
				return 1;
			}
			if (value.isType<G3D::Color3>())
			{
				Color3Bridge::pushColor3(L, value.cast<const G3D::Color3&>());
				return 1;
			}
			if (value.isType<BrickColor>())
			{
				BrickColorBridge::pushNewObject(L, value.cast<const BrickColor&>());
				return 1;
			}
			if (value.isType<ContentId>())
			{
				lua_pushstring(L, value.cast<const ContentId&>().toString().c_str());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Instance> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Instance> &>());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Reflection::DescribedBase> &>());
				return 1;
			}
			if (value.isType<Reflection::ValueCollection>())
			{
				const Reflection::ValueCollection& v = value.cast<const Reflection::ValueCollection&>();
				return pushTable(v.begin(), v.end(), L);
			}
			if (value.isType<Reflection::Tuple>())
			{
				const Reflection::Tuple& tuple = value.cast<const Reflection::Tuple&>();
				int count = 0;
				for (Reflection::ValueCollection::const_iterator it = tuple.values.begin(), end = tuple.values.end(); it != end; ++it)
					count += push(*it, L);
				return count;
			}
			if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > v =
				    value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
				if (!v)
				{
					lua_createtable(L, 0, 0);
					return 1;
				}
				lua_createtable(L, (int)v->size(), 0);
				int i = 0;
				for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = v->begin(); it != v->end(); ++it)
				{
					ObjectBridge::push(L, *it);
					lua_rawseti(L, -2, ++i);
				}
				return 1;
			}
			return 0;
		}
	} // namespace Lua
}
