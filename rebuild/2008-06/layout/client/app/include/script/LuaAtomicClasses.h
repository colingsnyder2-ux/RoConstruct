// LuaAtomicClasses.h
// Declares Lua atomic, object/instance bridge classes, and bridge helpers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8datamodel/BrickColor.h"
#include "lua/LuaBridge.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "G3D/format.h"
#include "G3D/CoordinateFrame.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "lauxlib.h"

namespace RBX
{
    namespace Lua
    {
        class CoordinateFrameBridge : public Bridge<G3D::CoordinateFrame, true>
        {
            friend class Bridge<G3D::CoordinateFrame, true>;

        private:
            static const luaL_Reg classLibrary[4];

        public:
            static void registerClassLibrary(lua_State* L)
            {
                luaL_register(L, className, classLibrary);
                lua_pop(L, 1);
            }
            static void pushCoordinateFrame(lua_State* L, G3D::CoordinateFrame CF)
            {
                pushNewObject(L, CF);
            }

        private:
            static int newCoordinateFrame(lua_State* L);
            static int fromEulerAnglesXYZ(lua_State* L);
            static int fromAxisAngle(lua_State* L);
            static int on_add(lua_State* L);
            static int on_sub(lua_State* L);
            static int on_mul(lua_State* L);
            static int on_inverse(lua_State* L);
            static int on_toWorldSpace(lua_State* L);
            static int on_toObjectSpace(lua_State* L);
            static int on_pointToWorldSpace(lua_State* L);
            static int on_pointToObjectSpace(lua_State* L);
            static int on_vectorToWorldSpace(lua_State* L);
            static int on_vectorToObjectSpace(lua_State* L);
            static int on_toEulerAnglesXYZ(lua_State* L);
            static int on_components(lua_State* L);
        };

        class Vector3Bridge : public Bridge<G3D::Vector3, true>
        {
            friend class Bridge<G3D::Vector3, true>;

        private:
            static const luaL_Reg classLibrary[2];

        public:
            static void registerClassLibrary(lua_State* L)
            {
                luaL_register(L, className, classLibrary);
                lua_pop(L, 1);
            }
            static void pushVector3(lua_State* L, G3D::Vector3 color)
            {
                pushNewObject(L, color);
            }

        private:
            static int newVector3(lua_State* L);
            static int on_add(lua_State* L);
            static int on_sub(lua_State* L);
            static int on_mul(lua_State* L);
            static int on_div(lua_State* L);
            static int on_unm(lua_State* L);
        };

        class Color3Bridge : public Bridge<G3D::Color3, true>
        {
        private:
            static const luaL_Reg classLibrary[2];

        public:
            static void registerClassLibrary(lua_State* L)
            {
                luaL_register(L, className, classLibrary);
                lua_pop(L, 1);
            }
            static void pushColor3(lua_State* L, G3D::Color3 color)
            {
                pushNewObject(L, color);
            }

        private:
            static int newColor3(lua_State* L);
        };

        class BrickColorBridge : public Bridge<BrickColor, true>
        {
        private:
            static const luaL_Reg classLibrary[13];

        public:
            static void registerClassLibrary(lua_State* L)
            {
                luaL_register(L, className, classLibrary);
                lua_pop(L, 1);
            }

        private:
            static int newBrickColor(lua_State* L);
            static int randomBrickColor(lua_State* L);
        };

        template<>
        void Vector3Bridge::registerClass(lua_State *L)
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

            lua_pushstring(L, "__eq");
            lua_pushcfunction(L, on_eq);
            lua_settable(L, -3);

            lua_pushstring(L, "__tostring");
            lua_pushcfunction(L, on_tostring);
            lua_settable(L, -3);

            lua_pushstring(L, "__add");
            lua_pushcfunction(L, Vector3Bridge::on_add);
            lua_settable(L, -3);

            lua_pushstring(L, "__sub");
            lua_pushcfunction(L, Vector3Bridge::on_sub);
            lua_settable(L, -3);

            lua_pushstring(L, "__mul");
            lua_pushcfunction(L, Vector3Bridge::on_mul);
            lua_settable(L, -3);

            lua_pushstring(L, "__div");
            lua_pushcfunction(L, Vector3Bridge::on_div);
            lua_settable(L, -3);

            lua_pushstring(L, "__unm");
            lua_pushcfunction(L, Vector3Bridge::on_unm);
            lua_settable(L, -3);

            lua_pop(L, 1);
        }

        template<>
        void CoordinateFrameBridge::registerClass(lua_State *L)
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

            lua_pushstring(L, "__eq");
            lua_pushcfunction(L, on_eq);
            lua_settable(L, -3);

            lua_pushstring(L, "__tostring");
            lua_pushcfunction(L, on_tostring);
            lua_settable(L, -3);

            lua_pushstring(L, "__add");
            lua_pushcfunction(L, CoordinateFrameBridge::on_add);
            lua_settable(L, -3);

            lua_pushstring(L, "__sub");
            lua_pushcfunction(L, CoordinateFrameBridge::on_sub);
            lua_settable(L, -3);

            lua_pushstring(L, "__mul");
            lua_pushcfunction(L, CoordinateFrameBridge::on_mul);
            lua_settable(L, -3);

            lua_pushstring(L, "inverse");
            lua_pushcfunction(L, CoordinateFrameBridge::on_inverse);
            lua_settable(L, -3);

            lua_pop(L, 1);
        }

        void newweaktable(lua_State* L, const char* mode);

        template <>
        int SharedPtrBridge<Reflection::DescribedBase>::on_tostring(const boost::shared_ptr<Reflection::DescribedBase>& object, lua_State* L)
        {
            Instance* instance = dynamic_cast<Instance*>(object.get());

            if (instance)
                lua_pushstring(L, instance->getName().c_str());
            else
                lua_pushstring(L, object->getDescriptor().name.c_str());

            return 1;
        }

        class ObjectBridge : public SharedPtrBridge<Reflection::DescribedBase>
        {
        private:
            static const luaL_Reg classLibrary[2];

        public:
            static int callMemberFunction(lua_State* L);
            static void registerInstanceClassLibrary(lua_State* L)
            {
                luaL_register(L, "Instance", classLibrary);
                lua_pop(L, 1);
            }
            static int newInstance(lua_State* thread);
            // 0061aac0: the message reads the descriptor pointer at +8 inline (getDescriptor), not classDescriptor().
            static boost::shared_ptr<Instance> getInstance(lua_State* L, size_t index)
            {
                boost::shared_ptr<Reflection::DescribedBase> object = getPtr(L, index);
                Reflection::DescribedBase* object2 = object.get();

                if (object2 && !dynamic_cast<Instance*>(object2))
                    throw std::runtime_error(G3D::format("Object %s is not an Instance", object2->getDescriptor().name.c_str()));

                return shared_from(static_cast<Instance*>(object2));
            }
        };

        // 0061c830 (atomic bridge unit, also called from the instance bridge 0061b255 / 0061b29c): lapi lua_tonumber 00611f60
        // clamped into float range (+-inf -> float infinities via the MSVCP90 _Inf/_FInf imports, NaN passes, +-FLT_MAX clamp).
        // The 2008 name is not in the image; the declaration is a codegen analog.
        float tonumberClamped(lua_State* L, int index);
        // 0061c790 / 0061c7b0 (atomic unit, called from the instance bridge and ScriptContext): lua_tostring returning "" (the
        // pointer variable emptyString 0095b1cc) or throwing std::runtime_error("String expected") for a non-string.
        // Names are codegen analogs.
        extern const char* emptyString;
        const char* tostringOrEmpty(lua_State* L, int index);
        const char* tostringChecked(lua_State* L, int index);
    }
}
