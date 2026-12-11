// =============================================================================
// LuaBridge2008Yield.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/LuaBridge2008Yield.cpp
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

#include "LuaBridge2008/LuaYieldingThreads2008.h"

namespace RBX
{
    namespace Lua
    {
        YieldingThreads2008::YieldingThreads2008(ScriptContext* context)
            : context(context)
        {
        }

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
template class std::_Vector_const_iterator<RBX::Lua::YieldingThreads2008::WaitingThread,std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;
template class std::_Vector_iterator<RBX::Lua::YieldingThreads2008::WaitingThread,std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;
