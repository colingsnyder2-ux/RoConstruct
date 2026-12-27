// MarshalWindow.cpp
// Hidden window that runs events posted from other threads on the UI thread.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/MarshalWindow.h"
#include "util/EventDataBase.h"
#include <map>

namespace RBX
{
	CMarshalWindow::CMarshalWindow(DWORD thread) : references(0)
	{
		threadId = thread;
		Create(NULL, NULL, NULL, WS_POPUP);
	}

	void CMarshalWindow::post(EventDataBase* event)
	{
		PostMessage(WM_USER + 101, 0, reinterpret_cast<LPARAM>(event));
	}

	CMarshalWindow::~CMarshalWindow() {}

	void CMarshalWindow::OnFinalMessage(HWND)
	{
		delete this;
	}

	// Executes and frees a posted event.
	LRESULT CMarshalWindow::OnMarshalEvent(UINT, WPARAM, LPARAM value, BOOL&)
	{
		EventDataBase* event = reinterpret_cast<EventDataBase*>(value);
		event->execute();
		delete event;
		return 0;
	}

	// Frees any events still queued when the window is destroyed.
	LRESULT CMarshalWindow::OnDestroy(UINT, WPARAM, LPARAM, BOOL& handled)
	{
		ATL::CCritSecLock lock(criticalSection);
		MSG message;
		for (;;)
		{
			HWND window = m_hWnd;
			if (!::PeekMessage(&message, window, WM_USER + 101, WM_USER + 101, PM_REMOVE))
				break;
			delete reinterpret_cast<EventDataBase*>(message.lParam);
		}
		handled = FALSE;
		lock.Unlock();
		return 0;
	}

// util/MarshaledListener.h has a stray '}', so the two declarations are repeated here.

	CMarshalWindow* __cdecl acquireMarshalWindow();
	void __cdecl releaseMarshalWindow(CMarshalWindow*);
	extern std::map<DWORD, CMarshalWindow*> marshalWindows;
	extern ATL::CCriticalSection marshalRegistryLock;

	// Returns this thread's shared marshalling window, creating it on first use.
	// 00432ce0
	CMarshalWindow* __cdecl acquireMarshalWindow()
	{
		ATL::CCritSecLock lock(marshalRegistryLock);
		DWORD thread = GetCurrentThreadId();
		std::map<DWORD, CMarshalWindow*>::iterator it = marshalWindows.find(thread);
		if (it != marshalWindows.end())
		{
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

	// Drops a reference and destroys the marshalling window when none remain.
	// 00432bd0
	void __cdecl releaseMarshalWindow(CMarshalWindow* window)
	{
		ATL::CCritSecLock lock(marshalRegistryLock);
		if (--window->references == 0)
		{
			marshalWindows.erase(window->threadId);
			window->DestroyWindow();
		}
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	std::map<DWORD, CMarshalWindow*> marshalWindows;
	ATL::CCriticalSection marshalRegistryLock;
}

#pragma float_control(pop)
