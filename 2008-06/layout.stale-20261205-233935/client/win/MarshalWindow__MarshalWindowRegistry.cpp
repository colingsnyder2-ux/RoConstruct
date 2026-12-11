// =============================================================================
// MarshalWindow__MarshalWindowRegistry.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MarshalWindow__MarshalWindowRegistry.cpp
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

#include "util/MarshalWindow.h"
#include <map>

namespace RBX
{
CMarshalWindow* __cdecl acquireMarshalWindow();
void __cdecl releaseMarshalWindow(CMarshalWindow*);
extern std::map<DWORD, CMarshalWindow*> marshalWindows;
extern ATL::CCriticalSection marshalRegistryLock;

CMarshalWindow* __cdecl acquireMarshalWindow()
{
    ATL::CCritSecLock lock(marshalRegistryLock);
    DWORD thread = GetCurrentThreadId();
    std::map<DWORD, CMarshalWindow*>::iterator it = marshalWindows.find(thread);
    if (it != marshalWindows.end()) {
        ++it->second->references;
        CMarshalWindow* result = it->second;
        lock.Unlock();
        return result;
    }
    CMarshalWindow* result = new CMarshalWindow(thread);
    marshalWindows[thread] = result;
    ++result->references;
    lock.Unlock();
    return result;
}

void __cdecl releaseMarshalWindow(CMarshalWindow* window)
{
    ATL::CCritSecLock lock(marshalRegistryLock);
    if (--window->references == 0) {
        marshalWindows.erase(window->threadId);
        window->DestroyWindow();
    }
}
}

template class ATL::CWindowImplBaseT<ATL::CWindow,ATL::CWinTraits<1442840576,0> >;
