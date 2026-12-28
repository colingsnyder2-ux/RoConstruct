// LuaYieldingThreads.h
// Declares YieldingThreads2008, WaitingThread.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "lua.h"
#include "script/ScriptContext.h"
#include "script/ThreadRef.h"
#include "util/RunStateOwner.h"
#include "boost/shared_ptr.hpp"
#include <vector>

namespace RBX
{
    class ScriptContext;

    namespace Lua
    {
        class YieldingThreads2008
        {
        private:
            struct WaitingThread
            {
            public:
                boost::shared_ptr<ThreadRef> thread;
                double requestedDelay;
                double elapsedTime;

            public:
                WaitingThread(lua_State* L, double requestedDelay)
                    : thread(new ThreadRef(L)),
                      requestedDelay(requestedDelay),
                      elapsedTime(0.0)
                {
                }
            };

        private:
            ScriptContext* context;
            std::vector<WaitingThread> waitingThreads;

        public:
            YieldingThreads2008(ScriptContext* context);
            void queueWaiter(lua_State* L, double delay);
            void queueWaiter(lua_State* L);
            void resume(Heartbeat heartbeat);
        };
    }
}
