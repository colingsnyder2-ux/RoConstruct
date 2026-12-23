// =============================================================================
// LuaAtomicClasses.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/script/LuaAtomicClasses.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include "v8datamodel/BrickColor.h"
#include "lua/LuaBridge.h"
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
    }
}
