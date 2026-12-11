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
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;

template class std::_Vector_const_iterator<RBX::Lua::YieldingThreads2008::WaitingThread,std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;

template class std::_Vector_iterator<RBX::Lua::YieldingThreads2008::WaitingThread,std::allocator<RBX::Lua::YieldingThreads2008::WaitingThread> >;

