// ScriptEvent.h
// Declares Lua, YieldingThreads, WaitingThread.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "script/ScriptContext.h"
#include "script/ThreadRef.h"
#include "util/RunStateOwner.h"
#include "lua.h"

namespace RBX
{
    class ScriptContext;

    namespace Lua
    {
        class YieldingThreads
        {
        private:
            struct WaitingThread
            {
            public:
                boost::shared_ptr<ThreadRef> thread;
                double requestedDelay; // 2008-06: double (0x18-byte WaitingThread, 00620b10)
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
            YieldingThreads(ScriptContext* context);
            void queueWaiter(lua_State* L, double delay);
            void queueWaiter(lua_State* L);
            void resume(Heartbeat heartbeat);
  
        private:
            void clearAllSinks();
        };
    }
}
// 2008-06 native header port of rbxgs App/include/script/ScriptEvent.h (2007 text). Kept only because every dependent exact native unit
// compiles to an identical object with it in native-headers (proof: work/donorfree-route/header_port_proof.json).
