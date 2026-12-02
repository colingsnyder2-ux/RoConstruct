// =============================================================================
// UtilMiscN.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscN.cpp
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

// 2008-06 RunService::stop (00554460, 16 B, inactive): joins the run thread (boost::thread::join 005a6850) when RunService::runThread (+0x27c) is set.
#include "util/RunStateOwner.h"
#include <boost/thread/thread.hpp>

namespace RBX
{
    void RunService::stop()
    {
        if (runThread)
            runThread->join();
    }
}

// 00557330 boost::call_once (boost 1.34 win32 once, named-mutex variant)
#include <windows.h>
#include <sstream>

namespace boost {

// INFERRED: signature from mangled name ?call_once@boost@@YAXP6AXXZAAJ@Z
void call_once(void (__cdecl* func)(void), long& flag)
{
    if (InterlockedCompareExchange(&flag, 1, 1) == 0) {
        std::ostringstream strm;
        strm << "2AC1A572DB6944B0A65C38C4140AF2F4" << std::hex << GetCurrentProcessId() << (const void*)&flag;
        HANDLE mutex = CreateMutexA(0, 0, strm.str().c_str());
        WaitForSingleObject(mutex, INFINITE);
        try {
            if (InterlockedCompareExchange(&flag, 1, 1) == 0) {
                func();
                InterlockedExchange(&flag, 1);
            }
        } catch (...) {
            ReleaseMutex(mutex);
            CloseHandle(mutex);
            throw;
        }
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
}

}
