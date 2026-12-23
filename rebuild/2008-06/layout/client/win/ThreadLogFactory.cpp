// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxApp.h"
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>

const char* currentThreadName();

LogManager::LogManager(const char* label)
    : log(0), threadId(GetCurrentThreadId()), name(label)
{
}

ThreadLogManager::ThreadLogManager() : LogManager(currentThreadName())
{
}

namespace {
boost::thread_specific_ptr<ThreadLogManager>* threadLogs;
boost::once_flag threadLogsOnce = BOOST_ONCE_INIT;

void initializeThreadLogs()
{
    static boost::thread_specific_ptr<ThreadLogManager> storage;
    threadLogs = &storage;
}
}

ThreadLogManager* currentThreadLogManager()
{
    boost::call_once(initializeThreadLogs, threadLogsOnce);
    ThreadLogManager* manager = threadLogs->get();
    if (!manager) {
        manager = new ThreadLogManager;
        threadLogs->reset(manager);
    }
    return manager;
}
