// =============================================================================
// MarshalWindow.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MarshalWindow.cpp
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
#include "util/EventDataBase.h"

namespace RBX {
CMarshalWindow::CMarshalWindow(DWORD thread) : references(0)
{
    threadId = thread;
    Create(NULL, NULL, NULL, WS_POPUP);
}

void CMarshalWindow::post(EventDataBase* event)
{
    PostMessage(WM_USER + 101, 0, reinterpret_cast<LPARAM>(event));
}

CMarshalWindow::~CMarshalWindow()
{
}

void CMarshalWindow::OnFinalMessage(HWND)
{
    delete this;
}

LRESULT CMarshalWindow::OnMarshalEvent(UINT, WPARAM, LPARAM value, BOOL&)
{
    EventDataBase* event = reinterpret_cast<EventDataBase*>(value);
    event->execute();
    delete event;
    return 0;
}

LRESULT CMarshalWindow::OnDestroy(UINT, WPARAM, LPARAM, BOOL& handled)
{
    ATL::CCritSecLock lock(criticalSection);
    MSG message;
    for (;;) {
        HWND window = m_hWnd;
        if (!::PeekMessage(&message, window, WM_USER + 101, WM_USER + 101, PM_REMOVE)) break;
        delete reinterpret_cast<EventDataBase*>(message.lParam);
    }
    handled = FALSE;
    lock.Unlock();
    return 0;
}
}

// Narrow include: util/MarshalWindow.h (CMarshalWindow) instead of util/MarshaledListener.h, whose stray '}'
// (core header, proposal filed) breaks every includer. The two declarations below match MarshaledListener.h exactly.
#include <map>

namespace RBX {
CMarshalWindow* __cdecl acquireMarshalWindow();
void __cdecl releaseMarshalWindow(CMarshalWindow*);
extern std::map<DWORD, CMarshalWindow*> marshalWindows;
extern ATL::CCriticalSection marshalRegistryLock;

// 00432ce0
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

// 00432bd0
void __cdecl releaseMarshalWindow(CMarshalWindow* window)
{
    ATL::CCritSecLock lock(marshalRegistryLock);
    if (--window->references == 0) {
        marshalWindows.erase(window->threadId);
        window->DestroyWindow();
    }
}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class ATL::CWindowImplBaseT<ATL::CWindow,ATL::CWinTraits<1442840576,0> >;
