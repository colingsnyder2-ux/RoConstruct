// INFERRED: sub_005a88d0 (placeholder name for 005a88d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "script/ScriptContext.h"

namespace RBX {

boost::shared_ptr<Instance>& sub_005a88d0(lua_State* L, unsigned int index)
{
	return Lua::Bridge<boost::shared_ptr<Instance>, true>::getObject(L, index);
}

}

// INFERRED: sub_005a9a50 (placeholder name for 005a9a50 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BrickColor.h"

extern "C" {


}

namespace RBX {

int sub_005a9a50(lua_State* L)
{
	typedef Lua::Bridge<BrickColor, true> B;
	lua_pushboolean(L, B::getObject(L, 1) == B::getObject(L, 2));
	return 1;
}

}

// 005aba10: real name from the identity registry; body byte-proved against the native headers (named lane)

struct S;

int __cdecl invoke(S* s, int x)
{
	return (*reinterpret_cast<int (__cdecl **)(int)>(s))(x);
}

#include "script/Script.h"
#include "v8datamodel/Value.h"

extern "C" const unsigned int g_0084978c[];
extern "C" const unsigned int g_00849780[];
extern "C" const unsigned int g_00849778[];
extern "C" const unsigned int g_00849770[];
extern "C" const unsigned int g_00849760[];
extern "C" const unsigned int g_00849750[];
extern "C" const unsigned int g_00849740[];
extern "C" const unsigned int g_00849730[];
extern "C" const unsigned int g_00849720[];
extern "C" const unsigned int g_00849710[];
extern "C" const float g_0097d320;
extern "C" const float g_0097d324;
extern "C" const float g_0097d328;

namespace
{
    typedef RBX::DescribedCreatable<RBX::Script, RBX::Instance,
        RBX::sScript> ValueConstructorBase;

    // INFERRED: The three floats begin at +0x130.
    struct __declspec(novtable) Color3ValueLayout : ValueConstructorBase
    {
        float x;
        float y;
        float z;

        __forceinline Color3ValueLayout()
        {
            unsigned int* p = reinterpret_cast<unsigned int*>(this);
            p[0x00 / 4] = reinterpret_cast<unsigned int>(g_0084978c);
            p[0x10 / 4] = reinterpret_cast<unsigned int>(g_00849780);
            p[0x14 / 4] = reinterpret_cast<unsigned int>(g_00849778);
            p[0x20 / 4] = reinterpret_cast<unsigned int>(g_00849770);
            p[0x24 / 4] = reinterpret_cast<unsigned int>(g_00849760);
            p[0x44 / 4] = reinterpret_cast<unsigned int>(g_00849750);
            p[0x64 / 4] = reinterpret_cast<unsigned int>(g_00849740);
            p[0x84 / 4] = reinterpret_cast<unsigned int>(g_00849730);
            p[0xa4 / 4] = reinterpret_cast<unsigned int>(g_00849720);
            p[0xc4 / 4] = reinterpret_cast<unsigned int>(g_00849710);

            x = g_0097d320;
            y = g_0097d324;
            z = g_0097d328;

            std::string name("Value");
            RBX::Instance::setName(name);
        }
    };
}

extern "C" RBX::Color3Value* __fastcall fn_006388b0(
    RBX::Color3Value* self, int unusedEdx)
{
    // INFERRED: Direct construction removes the allocation null branch.
    // MSVC 2008 byte match remains unverified.
    Color3ValueLayout* value = reinterpret_cast<Color3ValueLayout*>(self);
    value->Color3ValueLayout::Color3ValueLayout();
    return self;
}
