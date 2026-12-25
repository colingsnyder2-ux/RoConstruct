// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaBridge2008/LuaYieldingThreads2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"

namespace RBX
{
	namespace Lua
	{
		// 00593e40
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

		// 00593f70
		ThreadRef::ThreadRef(const ThreadRef& other) : sync(syncSingleton), node(other.node), L(other.L)
		{
			boost::mutex::scoped_lock lock(*sync);

			addRef();
			addToNode();
		}

		// 00594380
		ThreadRef::~ThreadRef()
		{
			reset();
		}

		// 00594060
		void ThreadRef::reset()
		{
			boost::mutex::scoped_lock lock(*sync);

			removeFromNode();
			removeRef();
		}

		// 00594100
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

		// 00594310 (100 B, ret 4): FunctionRef::operator=, between ThreadRef::operator=
		// 00594100 (which it calls) and ~ThreadRef 00594380. luaL_unref 00611170 / lua_rawgeti 00612530 / luaL_ref 006110c0
		// with LUA_REGISTRYINDEX (0xffffd8f0) on L +0x18 and functionId +0x20; caller CLuaHtmlView 00417b97. Body: the 2007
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

		// 005948f0
		ThreadRef::NodePtr ThreadRef::Node::create(lua_State* thread)
		{
			lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_THREADREFNODE);
			ThreadRef::NodePtr* newPtr = NodeBridge::pushNewObject(thread);
			lua_settable(thread, LUA_GLOBALSINDEX);

			*newPtr = ThreadRef::NodePtr(new Node());
			return *newPtr;
		}

		// 00593bb0
		void ThreadRef::removeRef()
		{
			if (L)
			{
				lua_unref(L, threadId);
				threadId = 0;
				L = NULL;
			}
		}

		// 00593be0: G3D::format 00509b10, std::runtime_error(const std::string&) 00409d50, _CxxThrowException.
		template<>
		int ThreadRef::NodeBridge::on_index(const ThreadRef::NodePtr& object, const char* name, lua_State* L)
		{
			throw std::runtime_error(G3D::format("%s is not a valid member", name));
		}

		// 00593c60: ThreadRef::removeRef inlined after the function reference is released.
		void FunctionRef::removeRef()
		{
			if (functionId && !empty())
			{
				lua_unref(thread(), functionId);
				functionId = 0;
			}

			ThreadRef::removeRef();
		}
	}
}

// 2008-06 native RBX::Lua::lua_pushfunction (script/ThreadRef.cpp). Flags copied from LuaThreadRef.cpp
// (same compilation unit, application range 00593bb0..00594400).
// Identity: 00593c40 ?lua_pushfunction@Lua@RBX@@YAXPAUlua_State@@ABVFunctionRef@12@@Z (identity-registry.json), between
// ThreadRef::removeRef 00593bb0 / Bridge<NodePtr>::on_index 00593be0 and FunctionRef::removeRef 00593c60; callers in the
// signal/instance bridges (LuaBridge2008Signal.cpp, LuaBridge2008Instance.cpp, Inferred_005aed40.cpp). The body reads
// FunctionRef::functionId at +0x20 (after the 0x20-byte ThreadRef base) and calls lua_rawgeti 00612530 with
// LUA_REGISTRYINDEX (-10000).

namespace RBX
{
	namespace Lua
	{
		// 00593c40
		void lua_pushfunction(lua_State* L, const FunctionRef& function)
		{
			lua_rawgeti(L, LUA_REGISTRYINDEX, function.functionId);
		}

		// 00594210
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

		// 00594290: eraseAllRefs 00594210, then the inlined release of the shared_ptr<mutex> sync (+4/+8).
		ThreadRef::Node::~Node()
		{
			eraseAllRefs();
		}

		// 005944e0: ThreadRef copy 00593f70, FunctionRef vtable 0080ebd0, then functionId = 0 for an empty ref or
		// lua_rawgeti(L, LUA_REGISTRYINDEX, other.functionId) 00612530 + luaL_ref 006110c0.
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

		// 00593cb0
		ThreadRef::NodePtr ThreadRef::Node::get(lua_State* thread)
		{
			lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_THREADREFNODE);
			lua_gettable(thread, LUA_GLOBALSINDEX);
			ThreadRef::NodePtr& node = NodeBridge::getObject(thread, lua_gettop(thread));
			lua_pop(thread, 1);
			return node;
		}

		// 00594400 ??0FunctionRef@Lua@RBX@@QAE@PAUlua_State@@H@Z (103 B, ret 8): ThreadRef(lua_State*) 00593e40,
		// FunctionRef vtable 0080ebd0, lua_pushvalue 00611dd0, luaL_ref(L, LUA_REGISTRYINDEX) 006110c0 into +0x20.
		FunctionRef::FunctionRef(lua_State* thread, int functionIndex) : ThreadRef(thread)
		{
			lua_pushvalue(thread, functionIndex);
			functionId = luaL_ref(thread, LUA_REGISTRYINDEX);
		}

		// 00594470 ??1FunctionRef@Lua@RBX@@QAE@XZ (103 B): vtable 0080ebd0, luaL_unref(L, LUA_REGISTRYINDEX, functionId)
		// 00611170 when functionId (+0x20) and L (+0x18) are set, then ~ThreadRef 00594380.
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

#define BOOST_SIGNALS_SOURCE

namespace boost
{
	namespace BOOST_SIGNALS_NAMESPACE
	{
		namespace detail
		{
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
}

template class boost::shared_ptr<RBX::Lua::ThreadRef>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;
template class std::_Vector_const_iterator<RBX::Lua::YieldingThreads2008::WaitingThread,
    std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;
template class std::_Vector_iterator<RBX::Lua::YieldingThreads2008::WaitingThread,
    std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;

// ---- merged from LuaBridgeEnum.cpp ----
using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

namespace RBX
{
	namespace Lua
	{
		template<>
		const char* Bridge<AllEnumDescriptorsPtr, false>::className = "Enums";
		template<>
		const char* Bridge<EnumDescriptorPtr, false>::className = "Enum";
		template<>
		const char* Bridge<EnumDescriptorItemPtr, false>::className = "EnumItem";
	}
}

template<>
void Bridge<AllEnumDescriptorsPtr, false>::on_newindex(AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
{
	throw std::runtime_error(G3D::format("Enums cannot be modified"));
}

template<>
void Bridge<EnumDescriptorPtr, false>::on_newindex(EnumDescriptorPtr& object, const char* name, lua_State* L)
{
	throw std::runtime_error(G3D::format("Enum cannot be modified"));
}

template<>
int Bridge<EnumDescriptorItemPtr, false>::on_index(const EnumDescriptorItemPtr& object, const char* name, lua_State* L)
{
	if (strcmp(name, "Name") == 0)
	{
		lua_pushstring(L, object->name.c_str());
		return 1;
	}

	if (strcmp(name, "Value") == 0)
	{
		lua_pushnumber(L, object->value);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

template<>
void Bridge<EnumDescriptorItemPtr, false>::on_newindex(EnumDescriptorItemPtr& object, const char* name, lua_State* L)
{
	throw std::runtime_error(G3D::format("EnumItem cannot be modified"));
}

template<>
int Bridge<EnumDescriptorPtr, false>::on_index(const EnumDescriptorPtr& object, const char* name, lua_State* L)
{
	if (const EnumDescriptor::Item* item = object->lookup(name))
	{
		EnumItem::push(L, item);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
}

static AllEnumDescriptors allEnumDescriptors;

void Enums::declareAllEnums(lua_State* L)
{
	lua_pushstring(L, "Enum");
	push(L, &allEnumDescriptors);
	lua_settable(L, LUA_GLOBALSINDEX);
}

namespace RBX
{
	namespace Lua
	{
	}
}

template<>
int Bridge<AllEnumDescriptorsPtr, false>::on_index(const AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
{
	if (const EnumDescriptor* desc = EnumDescriptor::lookupDescriptor(Name::lookup(name)))
	{
		Enum::push(L, desc);
		return 1;
	}

	throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
}

template int Bridge<AllEnumDescriptorsPtr, false>::on_newindex(lua_State*);
template int Bridge<EnumDescriptorPtr, false>::on_newindex(lua_State*);
template int Bridge<EnumDescriptorItemPtr, false>::on_newindex(lua_State*);
