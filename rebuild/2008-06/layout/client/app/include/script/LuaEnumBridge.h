// LuaEnumBridge.h
// Declares SingletonBridge, AllEnumDescriptors, Enums, Enum.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "script/LuaAtomicClasses.h"
#include "reflection/enumconverter.h"

namespace RBX
{
    namespace Lua
    {
        template<class T>
        class SingletonBridge : protected Bridge<T, false>
        {
        public:
            static void registerClass(lua_State* L)
            {
                Bridge<T, false>::registerClass(L);
            }

            static void registerClassLibrary(lua_State* L)
            {
                lua_pushlightuserdata(L, (void*)&push);
                lua_newtable(L);
                lua_rawset(L, LUA_REGISTRYINDEX);
            }

            static void push(lua_State* L, T item)
            {
                // the instances call lua_gettop (00611c10 at 005a9a97) and discard the result (the donor's debug
                // stack-depth check without its assert).
                lua_gettop(L);
                lua_pushlightuserdata(L, (void*)&push);
                lua_rawget(L, LUA_REGISTRYINDEX);

                lua_pushlightuserdata(L, (void*)item);
                lua_rawget(L, -2);

                if (lua_isnil(L, -1))
                {
                    lua_pop(L, 1);
                    Bridge<T, false>::pushNewObject(L, item);
                    lua_pushlightuserdata(L, (void*)item);
                    lua_pushvalue(L, -2);
                    lua_rawset(L, -4);
                }
                lua_remove(L, -2);
            }
        };

        // Lua's global "Enum" table object: one static instance (0097bf5c, pushed by declareAllEnums 0061f050).
        class AllEnumDescriptors
        {
        };
        typedef const AllEnumDescriptors* AllEnumDescriptorsPtr;

        class Enums : public SingletonBridge<AllEnumDescriptorsPtr>
        {
        public:
            static void declareAllEnums(lua_State* L);
        };

        typedef const Reflection::EnumDescriptor* EnumDescriptorPtr;

        class Enum : public SingletonBridge<EnumDescriptorPtr>
        {
        };

        typedef const Reflection::EnumDescriptor::Item* EnumDescriptorItemPtr;

        class EnumItem : public SingletonBridge<EnumDescriptorItemPtr>
        {
        };
    }
}
