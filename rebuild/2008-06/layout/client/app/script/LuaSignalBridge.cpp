// =============================================================================
// LuaSignalBridge.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/LuaSignalBridge.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Inactive 2008-06 native recovery: RBX::Lua signal bridge and script slots.
// Body shapes follow the donor reconstruction; counted rows are proven by tests/record_native_lua_bridge2008.py.
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "G3D/format.h"
#include "util/standardout.h"

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

template<>
int SignalBridge::on_index(const boost::shared_ptr<Reflection::SignalInstance>& object, const char* name, lua_State* L)
{
    if (!object.get())
        throw std::runtime_error(G3D::format("The %s event has been deleted", name));

    if (strcmp(name, "connect") == 0)
    {
        lua_pushcfunction(L, SignalBridge::connect);
        return 1;
    }

    if (strcmp(name, "wait") == 0)
    {
        lua_pushcfunction(L, SignalBridge::wait);
        return 1;
    }

    if (strcmp(name, "disconnect") == 0)
        throw std::runtime_error(G3D::format("Event:disconnect() has been deprecated. Use connection object returned by connect()"));

    throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

template<>
void SignalBridge::on_newindex(boost::shared_ptr<Reflection::SignalInstance>& object, const char* name, lua_State* L)
{
    if (!object.get())
        throw std::runtime_error(G3D::format("The %s event has been deleted", name));

    throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
}

// The specialization above is of a member lua/LuaBridge.h defines inside the class body, which MSVC emits only when
// referenced (it is treated as inline): the __newindex wrapper that calls it (ScriptContext unit) is instantiated here
// so that 0061f220 is emitted. The wrapper instance itself is not a row.
namespace RBX { namespace Lua {
template int Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::on_newindex(lua_State*);
}}

static size_t pushArgs(lua_State* L, const Arguments& arguments)
{
    Arguments::const_iterator iter = arguments.begin();
    Arguments::const_iterator end = arguments.end();

    for (; iter != end; iter++)
    {
        const type_info& argType = iter->type();

        if (argType == typeid(std::string))
        {
            lua_pushstring(L, boost::any_cast<std::string>(*iter).c_str());
        }
        else if (argType == typeid(int))
        {
            lua_pushinteger(L, boost::any_cast<int>(*iter));
        }
        else if (argType == typeid(size_t))
        {
            lua_pushinteger(L, boost::any_cast<size_t>(*iter));
        }
        else if (argType == typeid(float))
        {
            lua_pushnumber(L, boost::any_cast<float>(*iter));
        }
        else if (argType == typeid(double))
        {
            lua_pushnumber(L, boost::any_cast<double>(*iter));
        }
        else if (argType == typeid(bool))
        {
            lua_pushboolean(L,boost::any_cast<bool>(*iter));
        }
        else if (argType == typeid(boost::shared_ptr<Instance>))
        {
            ObjectBridge::push(L, boost::any_cast<boost::shared_ptr<Instance>>(*iter));
        }
        else if (argType == typeid(const Reflection::PropertyDescriptor*))
        {
            lua_pushstring(L, boost::any_cast<const Reflection::PropertyDescriptor*>(*iter)->name.c_str());
        }
        else if (argType == typeid(const char*))
        {
            lua_pushstring(L, boost::any_cast<const char*>(*iter));
        }
        else
        {
            // 2008: the unknown argument type's name is taken (unused) and nil is pushed in its place
            // (lua_pushnil 006121e0 at 0061fe48).
            argType.name();
            lua_pushnil(L);
        }
    }

    return arguments.size();
}

FunctionScriptSlot::FunctionScriptSlot(lua_State* thread, int functionIndex)
    : context(ScriptContext::getContext(thread)),
      function(FunctionRef(thread, functionIndex)),
      cachedSlotThread(ThreadRef()),
      callDepth(0)
{
}

void FunctionScriptSlot::operator()(const Arguments& arguments)
{
    bool reentrant = callDepth > 0;
    const int depth = callDepth + 1;
    ScopedAssign2008 depthScope(callDepth, depth);

    if (callDepth > 6)
    {
        StandardOut::singleton()->print(MESSAGE_ERROR, "maximum event re-entrancy depth exceeded");
        return;
    }

    lua_State* mainThread = function.thread();

    if (!mainThread)
    {
        cnction->disconnect();
        return;
    }

    lua_State* newThread = reentrant ? NULL : cachedSlotThread.thread();
    bool createdThread;

    if (newThread)
        createdThread = false;
    else
    {
        newThread = lua_newthread(mainThread);

        if (!newThread)
            throw std::runtime_error("Unable to create a new event handler thread");

        createdThread = true;
    }

    lua_pushfunction(mainThread, function);
    lua_xmove(mainThread, newThread, 1);
    int narg = static_cast<int>(pushArgs(newThread, arguments));
    ScriptContext::Result resumeResult = context.resume(newThread, narg);

    switch (resumeResult)
    {
    case ScriptContext::Yield:
        if (!reentrant)
            cachedSlotThread.reset();
        break;

    case ScriptContext::Error:
        if (!reentrant)
            cachedSlotThread.reset();
        cnction->disconnect();
        break;
    }

    if (!function.thread())
        cnction->disconnect();

    if (createdThread)
    {
        if (!reentrant && resumeResult == ScriptContext::Success && function.thread())
            cachedSlotThread = ThreadRef(newThread);

        lua_pop(mainThread, 1);
    }

    lua_settop(newThread, 0);
}

WaitScriptSlot::WaitScriptSlot(lua_State* thread)
    : waitThread(ThreadRef(thread))
{
}

void WaitScriptSlot::operator()(const Arguments& arguments)
{
	Slot::cnction->disconnect();
	
	if (lua_State* state = waitThread.thread())
	{
		int top = lua_gettop(state);
		ScriptContext::getContext(state).resume(state, pushArgs(state, arguments));
		lua_settop(state, top);
	}
}

int SignalBridge::connect(lua_State* L)
{
    boost::shared_ptr<Reflection::SignalInstance> si = getObject(L, 1);

    FunctionScriptSlot slot(L, 2);
    *(slot.cnction) = si->connectGeneric(slot, boost::signals::at_front);

    SignalConnectionBridge::pushNewObject(L, *(slot.cnction));

    return 1;
}

int SignalBridge::wait(lua_State* L)
{
    // what's with the scope? connect probably does the same thing
    {
        boost::shared_ptr<Reflection::SignalInstance> si = getObject(L, 1);

        WaitScriptSlot slot(L);
        *(slot.cnction) = si->connectGeneric(slot, boost::signals::at_front);

        RobloxExtraSpace::get(L)->yieldCaptured = true;
    }

    return lua_yield(L, 0);
}

template<>
int SignalConnectionBridge::on_index(const boost::signals::connection& object, const char* name, lua_State* L)
{
    if (strcmp(name, "disconnect") == 0)
    {
        lua_pushcfunction(L, SignalConnectionBridge::disconnect);
        return 1;
    }
    else if (strcmp(name, "connected") == 0)
    {
        lua_pushboolean(L, object.connected());
        return 1;
    }

    throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

int SignalConnectionBridge::disconnect(lua_State* L)
{
    boost::signals::connection& cnction = getObject(L, 1);
    cnction.disconnect();
    return 0;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Lua::Bridge<boost::signals::connection,1>;
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template class boost::shared_ptr<boost::mutex>;
template class boost::shared_ptr<boost::signals::connection>;
template class std::_Vector_const_iterator<boost::any,std::allocator<boost::any> >;

#include "CRobloxApp.h"

ErrorUploader::~ErrorUploader()
{
}

// INFERRED: layouts guessed from the disassembly; boost::signals internals are reached through fn_ externs.
extern "C" void* fn_006a0920(int size); // INFERRED: operator new(0x2c)
extern "C" void __fastcall fn_00591e00(void* list, int unusedEdx);
extern "C" void __fastcall fn_00595780(void* self, int unusedEdx, void* node);
extern "C" void __fastcall fn_00595470(void* sc, int unusedEdx, void* conn);
extern "C" void __fastcall fn_005950f0(void* dst, int unusedEdx, void* src);
extern "C" void __fastcall fn_00595020(void* trackable, int unusedEdx, void* conn, void* bound);
extern "C" void* __fastcall fn_00595140(void* list, int unusedEdx, void* a, void* b, void* c);
extern "C" void __fastcall fn_00595190(void* list, int unusedEdx, int n);
extern "C" void __fastcall fn_00595500(void* sc, int unusedEdx, void* out);
extern "C" void __fastcall fn_00595370(void* conn, int unusedEdx);
extern "C" void __fastcall fn_005954b0(void* sc, int unusedEdx);

// INFERRED: unknown global at 0x47d410 (binder vtable)
extern "C" char g_0047d410[];

struct Slots {
    void** begin;   // +0
    int pad[2];
    void** cur;     // +0xc
    void** end;     // +0x10
};

struct Owner {
    Slots* slots;   // +0
};

struct Binder {
    Owner* owner;      // +0
    int zero;          // +4
    void* vtbl;        // +8
    char flag;         // +0xc
    int pad;
    char list[0x1c];   // +0x10
};

extern "C" void __fastcall fn_00595840(Owner* self, int unusedEdx)
{
    Binder* b = (Binder*)fn_006a0920(0x2c);
    if (b)
        fn_00591e00(b->list, 0);
    b->owner = self;
    b->zero = 0;
    b->flag = 0;
    b->vtbl = (void*)g_0047d410;
    fn_00595780((char*)self->slots + 0x18, 0, b);

    char sc[12];
    fn_00595470(sc, 0, (char*)self->slots + 0x18);

    // INFERRED: iterate slot vector, re-connecting each trackable into the binder's list
    void** it = self->slots->cur;
    while (it != self->slots->end) {
        char conn[12];
        char bound[12];
        fn_005950f0(conn, 0, (char*)self->slots + 0x18);
        fn_00595020(*it, 0, conn, bound);
        void* n = fn_00595140(b->list, 0, 0, 0, bound);
        fn_00595190(b->list, 0, 1);
        (void)n;
        ++it;
    }

    char out[12];
    fn_00595500(sc, 0, out);
    fn_00595370(out, 0);
    *((char*)self->slots + 0x24) = 1;
    fn_005954b0(sc, 0);
}
