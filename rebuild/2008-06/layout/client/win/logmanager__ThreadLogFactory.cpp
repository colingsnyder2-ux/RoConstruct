// =============================================================================
// logmanager__ThreadLogFactory.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/logmanager__ThreadLogFactory.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
