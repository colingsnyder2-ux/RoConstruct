// LuaBridge.h
// Declares Lua, Bridge, SharedPtrBridge.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
// INFERRED: Bridge<T>::getValue casts lua_touserdata to const T* (not const Object*), as in the authentic
// 2008-06 App/include/lua/LuaBridge.h.  The donor tools/rbxgs copy uses const Object*, which makes
// value = *object call boost::any::operator=(const any&) instead of inlining
// RBX::Reflection::Value::operator=<T>; the binary at 005ac150/005ac1e0/005ac560 proves const T*.
#include "lua.h"
#include "lauxlib.h"
#include "boost/shared_ptr.hpp"
#include "util/Utilities.h"
#include "G3D/format.h"
#include <stdexcept>
#include "boost/type_traits/is_pointer.hpp"

namespace RBX
{
    namespace Lua
    {
        template <typename T, bool isComparable>
        class Bridge
        {
        protected: 
            static const char* className;
  
        public:
            static T* pushNewObject(lua_State* L)
            {
                T* ptr = static_cast<T*>(lua_newuserdata(L, sizeof(T)));
                new(ptr) T();
                luaL_getmetatable(L, className);
                lua_setmetatable(L, -2);
                return ptr;
            }
            static T& getObject(lua_State* L, size_t index)
            {
                return *static_cast<T*>(luaL_checkudata(L, static_cast<int>(index), className));
            }
            static void registerClass(lua_State* L)
            {
                luaL_newmetatable(L, className);

                lua_pushstring(L, "__index");
                lua_pushcfunction(L, on_index);
                lua_settable(L, -3);

                lua_pushstring(L, "__newindex");
                lua_pushcfunction(L, on_newindex);
                lua_settable(L, -3);

                lua_pushstring(L, "__gc");
                lua_pushcfunction(L, on_gc);
                lua_settable(L, -3);

                // INFERRED: 005a9c70/005aabf0/005aacc0 register __eq for the pointer-valued enum bridges too
                if (isComparable || boost::is_pointer<T>::value)
                {
                    lua_pushstring(L, "__eq");
                    lua_pushcfunction(L, on_eq);
                    lua_settable(L, -3);
                }

                lua_pushstring(L, "__tostring");
                lua_pushcfunction(L, on_tostring);
                lua_settable(L, -3);

                lua_pop(L, 1);
            }

        public:
            template<typename Param1Type>
            static T* pushNewObject(lua_State* L, Param1Type param1)
            {
                T* ptr = static_cast<T*>(lua_newuserdata(L, sizeof(T)));
                new(ptr) T(param1);
                luaL_getmetatable(L, className);
                lua_setmetatable(L, -2);
                return ptr;
            }

            template<typename Object>
            static bool getValue(lua_State* L, size_t index, Object& value)
            {
                const T* object = static_cast<const T*>(lua_touserdata(L,static_cast<int>(index)));
                if (object)
                {
                    if (lua_getmetatable(L, static_cast<int>(index)))
                    {
                        luaL_getmetatable(L, className);
                        if (lua_rawequal(L, -1, -2))
                        {
                            lua_pop(L, 2);
                            value = *object;
                            return true;
                        }
                    }
                    else
                    {
                        lua_pop(L, 1);
                    }
                }

                return false;
            }

        protected:
            static int on_index(lua_State* L)
            {
                const char* name = luaL_checkstring(L, 2);
                T& object = getObject(L, 1);
                return on_index(object, name, L);
            }
            static int on_index(const T& object, const char* name, lua_State* L);
            static int on_newindex(lua_State* L)
            {
                // TODO: when compiled this code doesn't return
                // not unless the call to on_newindex is removed
                const char* name = luaL_checkstring(L, 2);
                T& object = getObject(L, 1);
                on_newindex(object, name, L);
                return 0;
            }
            static void on_newindex(T& object, const char* name, lua_State* L);
            static int on_tostring(lua_State* L)
            {
                T& object = getObject(L, 1);
                return on_tostring(object, L);
            }
            static int on_tostring(const T& object, lua_State* L)
            {
                std::string name = StringConverter<T>::convertToString(object);
                lua_pushstring(L, name.c_str());
                return 1;
            }
            static int on_gc(lua_State* L)
            {
                T& object = getObject(L, 1);
                object.~T();
                return 0;
            }
            static int on_eq(lua_State* L)
            {
                lua_pushboolean(L, getObject(L, 1) == getObject(L, 2));
                return 1;
            }
        public:
        	static int sub_005aad90(lua_State* L);   // INFERRED: 005aad90, placeholder name (identity tier), body byte-proved (Inferred_005aad90.cpp)
        };

        template <typename T>
        class SharedPtrBridge : protected Bridge<boost::shared_ptr<T>, false>
        {
        public:
            static void registerClass(lua_State* L)
            {
                Bridge<boost::shared_ptr<T>, false>::registerClass(L);
            }
            static void registerClassLibrary(lua_State* L)
            {
                lua_pushlightuserdata(L, push);
                newweaktable(L, "v");
                lua_rawset(L, LUA_REGISTRYINDEX);
            }
            static void push(lua_State* L, boost::shared_ptr<T> instance)
            {
                if (!instance)
                {
                    lua_pushnil(L);
                }
                else
                {
                    lua_gettop(L);
                    lua_pushlightuserdata(L, push);
                    lua_rawget(L, LUA_REGISTRYINDEX);
                    lua_pushlightuserdata(L, instance.get());
                    lua_rawget(L, -2);

                    if (lua_type(L, -1) == LUA_TNIL)
                    {
                        lua_pop(L, 1);
                        pushNewObject(L, instance);
                        lua_pushlightuserdata(L, instance.get());
                        lua_pushvalue(L, -2);
                        lua_rawset(L, -4);
                    }

                    lua_remove(L, -2);
                }
            }
            static boost::shared_ptr<T> getPtr(lua_State* L, size_t index)
            {
                // TODO: check match for T=boost::shared_ptr<Reflection::DescribedBase>
                // when security is implemented
                
                if (lua_type(L, static_cast<int>(index)) == LUA_TNIL)
                {
                    return boost::shared_ptr<T>();
                }
                else
                {
                    return getObject(L, index);
                }
            }

        public:
            template<typename ValueType>
            static bool getPtr(lua_State* L, size_t index, ValueType& value)
            {
                if (lua_type(L, static_cast<int>(index)) == LUA_TNIL)
                {
                    value = boost::shared_ptr<T>();
                    return 1;
                }

                return getValue(L, index, value);
            }
        };
    }
}

