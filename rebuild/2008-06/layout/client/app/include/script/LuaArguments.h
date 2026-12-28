// LuaArguments.h
// Declares LuaArguments2008.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "reflection/function.h"
#include "lua.h"

namespace RBX
{
    namespace Lua
    {
        class LuaArguments2008 : public Reflection::FunctionDescriptor::Arguments
        {
        private:
            const int offset;
            lua_State* L;

        public:
            LuaArguments2008(lua_State* L, int offset)
                : offset(offset),
                  L(L)
            {
            }
            virtual size_t size() const;
            virtual void get(int index, Reflection::Value& value) const;
            // Inline at its only caller ObjectBridge::callMemberFunction 0061c0e0 (0061c22a..0061c234): the static
            // push 005aba50 is called with (&returnValue at args+4, L at args+0x10) and its result is returned.
            int pushReturnValue() const
            {
                return push(returnValue, L);
            }

        public:
            // 005ad380 (ScriptContext unit, external target bound by its evidence name).
            static bool get(lua_State* L, int luaIndex, Reflection::Value& value, bool nested);
            // 005aba50 (external target, outside this unit): cdecl (const Value& at [ebp+8], lua_State* at [ebp+0xc])
            // returning the pushed count (type_info tests of the Value type, then e.g. 1 after a push); called only
            // through pushReturnValue from 0061c234.
            static int push(const Reflection::Value& value, lua_State* const L);

            // Donor script/LuaArguments.h pushTable (lua_createtable 00612570 with the element count, push 005aba50 per
            // element, lua_rawseti(L, -2, ++i) 00612780, return 1). Instances: vector<Value>::const_iterator 005aa000
            // (the ValueCollection case of push) and vector<shared_ptr<Instance> >::const_iterator 005ac2f0 (each
            // element converted to a temporary Value: Type singleton 0056cae0, holder vtable 00821718).
            template<typename T>
            static int pushTable(T first, T last, lua_State* const L)
            {
                lua_createtable(L, last - first, 0);

                int i = 0;
                for (; first != last; first++)
                {
                    push(*first, L);
                    lua_rawseti(L, -2, ++i);
                }

                return 1;
            }
        };
    }
}
