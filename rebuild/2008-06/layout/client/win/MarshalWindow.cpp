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
}

// Narrow include: util/MarshalWindow.h (CMarshalWindow) instead of util/MarshaledListener.h, whose stray '}'
// (core header, proposal filed) breaks every includer. The two declarations below match MarshaledListener.h exactly.

namespace RBX
{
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

template class ATL::CWindowImplBaseT<ATL::CWindow, ATL::CWinTraits<1442840576, 0> >;

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	std::map<DWORD, CMarshalWindow*> marshalWindows;
	ATL::CCriticalSection marshalRegistryLock;
}

template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> > >;
template class std::_Tmap_traits<unsigned long, RBX::CMarshalWindow*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >, 0>;
template class std::_Tree<std::_Tmap_traits<unsigned long, RBX::CMarshalWindow*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >, 0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<unsigned long, RBX::CMarshalWindow*,
    std::less<unsigned long>, std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >, 0> >::_Node*>;
template class std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >;
template class std::map<unsigned long, RBX::CMarshalWindow*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> > >;
#pragma float_control(pop)
