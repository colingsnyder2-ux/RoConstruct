// ThreadRef.cpp
// Reference-counted handles to Lua threads and functions, and resuming of yielded threads.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "script/LuaYieldingThreads.h"

namespace RBX
{
	namespace Lua
	{
		// Creates a tracked registry reference to a Lua thread and links it into that state's ref list.
		ThreadRef::ThreadRef(lua_State* thread)
		    : sync(syncSingleton),
		      node(NULL),
		      previous(NULL),
		      next(NULL),
		      L(thread),
		      threadId(0)
		{
			boost::mutex::scoped_lock lock(*sync);

			node = Node::get(thread).get();
			addToNode();
			addRef();
		}

		// Copies a thread reference, adding its own registry ref and list entry.
		ThreadRef::ThreadRef(const ThreadRef& other) : sync(syncSingleton), node(other.node), L(other.L)
		{
			boost::mutex::scoped_lock lock(*sync);

			addRef();
			addToNode();
		}

		ThreadRef::~ThreadRef()
		{
			reset();
		}

		// Unlinks the reference and releases its Lua registry entry.
		void ThreadRef::reset()
		{
			boost::mutex::scoped_lock lock(*sync);

			removeFromNode();
			removeRef();
		}

		// Releases the old thread and takes a new registry reference to the other one.
		ThreadRef& ThreadRef::operator=(const ThreadRef& other)
		{
			if (L != other.L)
			{
				boost::mutex::scoped_lock lock(*sync);

				removeRef();
				L = other.L;

				if (L)
				{
					lua_pushthread(L);
					threadId = luaL_ref(L, LUA_REGISTRYINDEX);
				}
			}

			if (node != other.node)
			{
				boost::mutex::scoped_lock lock(*sync);

				removeFromNode();

				node = other.node;
				addToNode();
			}

			return *this;
		}

		// Releases the old function ref, then copies the thread and takes a new ref to the other function.
		// FunctionRef::operator=.
		FunctionRef& FunctionRef::operator=(const FunctionRef& other)
		{
			if (thread() != NULL)
			{
				luaL_unref(thread(), LUA_REGISTRYINDEX, functionId);
			}

			ThreadRef::operator=(other);

			if (thread() == NULL)
			{
				functionId = 0;
			}
			else
			{
				lua_rawgeti(thread(), LUA_REGISTRYINDEX, other.functionId);

				functionId = luaL_ref(thread(), LUA_REGISTRYINDEX);
			}

			return *this;
		}

		// Creates the per-state ref list node and stores it in the Lua globals.
		ThreadRef::NodePtr ThreadRef::Node::create(lua_State* thread)
		{
			lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_THREADREFNODE);
			ThreadRef::NodePtr* newPtr = NodeBridge::pushNewObject(thread);
			lua_settable(thread, LUA_GLOBALSINDEX);

			*newPtr = ThreadRef::NodePtr(new Node());
			return *newPtr;
		}

		// Unrefs the held Lua thread and clears the reference.
		void ThreadRef::removeRef()
		{
			if (L)
			{
				lua_unref(L, threadId);
				threadId = 0;
				L = NULL;
			}
		}

		template<>
		int ThreadRef::NodeBridge::on_index(const ThreadRef::NodePtr& object, const char* name, lua_State* L)
		{
			throw std::runtime_error(G3D::format("%s is not a valid member", name));
		}

		// ThreadRef::removeRef inlined after the function reference is released.
		void FunctionRef::removeRef()
		{
			if (functionId && !empty())
			{
				lua_unref(thread(), functionId);
				functionId = 0;
			}

			ThreadRef::removeRef();
		}

		void lua_pushfunction(lua_State* L, const FunctionRef& function)
		{
			lua_rawgeti(L, LUA_REGISTRYINDEX, function.functionId);
		}

		// Releases every reference in this state's list and detaches them.
		void ThreadRef::Node::eraseAllRefs()
		{
			boost::mutex::scoped_lock lock(*sync);

			for (ThreadRef* ref = first; ref; ref = ref->next)
			{
				ref->removeRef();
				ref->node = NULL;
			}

			first = NULL;
		}

		ThreadRef::Node::~Node()
		{
			eraseAllRefs();
		}

		FunctionRef::FunctionRef(const FunctionRef& other) : ThreadRef(other)
		{
			if (empty())
			{
				functionId = 0;
			}
			else
			{
				lua_getref(thread(), other.functionId);
				functionId = luaL_ref(thread(), LUA_REGISTRYINDEX);
			}
		}

		// Looks up the ref list node stored in the Lua state's globals.
		ThreadRef::NodePtr ThreadRef::Node::get(lua_State* thread)
		{
			lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_THREADREFNODE);
			lua_gettable(thread, LUA_GLOBALSINDEX);
			ThreadRef::NodePtr& node = NodeBridge::getObject(thread, lua_gettop(thread));
			lua_pop(thread, 1);
			return node;
		}

		FunctionRef::FunctionRef(lua_State* thread, int functionIndex) : ThreadRef(thread)
		{
			lua_pushvalue(thread, functionIndex);
			functionId = luaL_ref(thread, LUA_REGISTRYINDEX);
		}

		FunctionRef::~FunctionRef()
		{
			if (functionId && !empty())
				lua_unref(thread(), functionId);
		}
	}
}

// Boost.Signals library

// Copyright Douglas Gregor 2001-2004. Use, modification and
// distribution is subject to the Boost Software License, Version
// 1.0. (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

// For more information, see http://www.boost.org

namespace boost
{
	namespace BOOST_SIGNALS_NAMESPACE
	{
		namespace detail
		{
			// Creates the connection object that ties a slot to its signal so it can be disconnected.
			void slot_base::create_connection()
			{
				// Create a new connection object
				basic_connection* con = new basic_connection();

				/* nothrow */ {
					// The signal portion isn't really necessary, except that we need a
					// signal for the connection to be connected.
					con->signal = static_cast<void*>(this);
					con->signal_data = 0;
					con->blocked_ = false;
					con->signal_disconnect = &bound_object_destructed;
				}

				// This connection watches for destruction of bound objects. Note
				// that the reset routine will delete con if an allocation throws
				data->watch_bound_objects.reset(con);

				// We create a scoped connection, so that exceptions thrown while
				// adding bound objects will cause a cleanup of the bound objects
				// already connected.
				scoped_connection safe_connection(data->watch_bound_objects);

				// Now notify each of the bound objects that they are connected to this
				// slot.
				for (std::vector<const trackable*>::iterator i = data->bound_objects.begin();
				    i != data->bound_objects.end(); ++i)
				{
					// Notify the object that the slot is connecting to it
					BOOST_SIGNALS_NAMESPACE::detail::bound_object binding;
					(*i)->signal_connected(data->watch_bound_objects, binding);

					// This will notify the bound object that the connection just made
					// should be disconnected if an exception is thrown before the
					// end of this iteration
					BOOST_SIGNALS_NAMESPACE::detail::auto_disconnect_bound_object disconnector(binding);

					// Add the binding to the list of bindings for the connection
					con->bound_objects.push_back(binding);

					// The connection object now knows about the bound object, so if an
					// exception is thrown later the connection object will notify the
					// bound object of the disconnection automatically
					disconnector.release();
				}

				// No exceptions will be thrown past this point.
				safe_connection.release();

				data->watch_bound_objects.set_controlling(true);
			}
		} // end namespace detail
	} // end namespace BOOST_SIGNALS_NAMESPACE
} // end namespace boost

namespace RBX
{
	namespace Lua
	{
		YieldingThreads2008::YieldingThreads2008(ScriptContext* context) : context(context) {}

		void YieldingThreads2008::queueWaiter(lua_State* L)
		{
			queueWaiter(L, 0.0);
		}

		void YieldingThreads2008::queueWaiter(lua_State* L, double delay)
		{
			RobloxExtraSpace::get(L)->yieldCaptured = true;
			waitingThreads.push_back(WaitingThread(L, delay));
		}

		// Resumes the threads that were waiting at the start of this heartbeat.
		void YieldingThreads2008::resume(Heartbeat heartbeat)
		{
			if (waitingThreads.empty())
				return;

			std::vector<WaitingThread> copy = waitingThreads;
			waitingThreads.erase(waitingThreads.begin(), waitingThreads.end());

			std::vector<WaitingThread>::iterator it = copy.begin();
			for (; it != copy.end(); it++)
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

	namespace Reflection
	{
		// Returns the value as a Lua function reference, treating an empty value as a null function.
		template<>
		Lua::FunctionRef& Value::convert<Lua::FunctionRef>()
		{
			if (isType<void>())
			{
				value = Lua::FunctionRef();
				_type = &Type::singleton<Lua::FunctionRef>();
			}
			Lua::FunctionRef* result = boost::any_cast<Lua::FunctionRef>(&value);
			if (!result)
				throw std::runtime_error("Unable to cast value to RBX::Lua::FunctionRef");
			return *result;
		}
	}
}

#include "util/ContentProvider.h" // the 2008 service class (the 2007 util/ContentProvider.h singleton was 0x88 B)   // first: later headers include the 2007 file
#include "script/ScriptContext.h"
#include "v8datamodel/Feature.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	char sScript[] = "Script";           // doDeclare / getClassName 00586310
	char sLocalScript[] = "LocalScript"; // getClassName 005863c0

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.
}

using namespace RBX;

const Reflection::PropDescriptor<Script, std::string> Script::prop_EmbeddedSourceCode(
    "Source", "Data", &Script::getEmbeddedCode, &Script::setEmbeddedCode, Reflection::PropertyDescriptor::STANDARD);
const Reflection::PropDescriptor<Script, ContentId> Script::prop_SourceCodeId(
    "LinkedSource", "Data", &Script::getScriptId, &Script::setScriptId, Reflection::PropertyDescriptor::STANDARD);
Reflection::BoundProp<bool, true> Script::prop_Disabled(
    "Disabled", "Behavior", &Script::disabled, Reflection::PropertyDescriptor::STANDARD);

static boost::shared_ptr<const std::string> helloWorld;
static boost::once_flag flagInitScriptCpp = BOOST_ONCE_INIT;

void initScriptCpp() // 005862a0 (boost::call_once target)
{
	helloWorld.reset(new std::string("print(\"Hello world!\")\r\n"));
}

Script::Script()
    : DescribedCreatable("Script"),
      disabled(false),
      owner(NULL)
{
	boost::call_once(&initScriptCpp, flagInitScriptCpp);
	embeddedSource = helloWorld;
}

LocalScript::LocalScript()
{
	setName("LocalScript");
}

Script::~Script()
{
}

LocalScript::~LocalScript()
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
			return provider->getContentString(scriptId);
		return boost::shared_ptr<const std::string>();
	}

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
	} // namespace Lua
}

#include "script/LuaMemory.h"
#include "v8datamodel/Stats.h"
#include <G3D/Stopwatch.h>
#include "util/Log.h"
#include <boost/pool/singleton_pool.hpp>

void LuaAllocator::getHeapStats(size_t& bytes, size_t& blocks) const
{
	bytes = heapSize;
	blocks = heapCount;
}

namespace RBX
{
	// Shows a stopwatch stat as its smoothed time, with frames per second when above zero.
	template<>
	void Stats::Item::formatValue<G3D::Stopwatch>(const G3D::Stopwatch& sw)
	{
		val = sw.smoothElapsedTime();
		if (sw.smoothElapsedTime() > 0)
		{
			std::string t = Log::formatTime(sw.smoothElapsedTime());
			sValue = G3D::format("%s (%.3gfps)", t.c_str(), 1.0 / sw.smoothElapsedTime());
		}
		else
		{
			sValue = Log::formatTime(sw.smoothElapsedTime());
		}
	}
}

// LuaAllocator::realloc.

void LuaAllocator::clearHeapMax()
{
	maxHeapSize = 0;
	maxHeapCount = 0;
}

// LuaAllocator::getHeapStats, the four fields +0x0 / +0x4 / +0x8 / +0xc in order.
void LuaAllocator::getHeapStats(size_t& heapSize, size_t& heapCount, size_t& maxHeapSize, size_t& maxHeapCount) const
{
	heapSize = this->heapSize;
	heapCount = this->heapCount;
	maxHeapSize = this->maxHeapSize;
	maxHeapCount = this->maxHeapCount;
}

// Reallocates a Lua block, moving it between the two size pools and the malloc heap.
template<int a, int b>
void* bucketRealloc(void* ptr, size_t osize, size_t nsize)
{
	void* result;

	if (nsize > b)
	{
		if (osize <= b && osize)
		{
			result = malloc(nsize);
			memcpy(result, ptr, osize);

			if (osize > a)
				boost::singleton_pool<LuaAllocator, b>::free(ptr);
			else
				boost::singleton_pool<LuaAllocator, a>::free(ptr);
		}
		else
		{
			result = realloc(ptr, nsize);
		}
	}
	else
	{
		if (nsize > a)
		{
			if (osize > b)
			{
				result = boost::singleton_pool<LuaAllocator, b>::malloc();
				memcpy(result, ptr, nsize);
				free(ptr);
			}
			else
			{
				if (osize > a)
				{
					result = ptr;
				}
				else
				{
					result = boost::singleton_pool<LuaAllocator, b>::malloc();

					if (osize > 0)
					{
						memcpy(result, ptr, osize);
						boost::singleton_pool<LuaAllocator, a>::free(ptr);
					}
				}
			}
		}
		else
		{
			if (nsize > 0)
			{
				if (osize > b)
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
					memcpy(result, ptr, nsize);
					free(ptr);
				}
				else if (osize > a)
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
					memcpy(result, ptr, nsize);
					boost::singleton_pool<LuaAllocator, b>::free(ptr);
				}
				else if (osize > 0)
				{
					result = ptr;
				}
				else
				{
					result = boost::singleton_pool<LuaAllocator, a>::malloc();
				}
			}
			else
			{
				if (osize > b)
				{
					free(ptr);
				}
				else if (osize > a)
				{
					boost::singleton_pool<LuaAllocator, b>::free(ptr);
				}
				else if (osize > 0)
				{
					boost::singleton_pool<LuaAllocator, a>::free(ptr);
				}

				result = 0;
			}
		}
	}

	return result;
}

// Lua allocation hook: reallocates through the pools and tracks current and peak heap use.
void* LuaAllocator::alloc(void* ptr, size_t osize, size_t nsize)
{
	void* result = bucketRealloc<16, 32>(ptr, osize, nsize);

	heapSize += (nsize - osize);

	if (osize == 0)
		heapCount++;

	if (nsize == 0)
		heapCount--;

	maxHeapSize = std::max<size_t>(maxHeapSize, heapSize);
	maxHeapCount = std::max<size_t>(maxHeapCount, heapCount);

	return result;
}

LuaAllocator::LuaAllocator() : heapSize(0), heapCount(0), maxHeapSize(0), maxHeapCount(0) {}

void* LuaAllocator::alloc(void* ud, void* ptr, size_t osize, size_t nsize)
{
	return static_cast<LuaAllocator*>(ud)->alloc(ptr, osize, nsize);
}
