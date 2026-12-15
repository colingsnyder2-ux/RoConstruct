#pragma once
#include "afxwin.h"

namespace ATL {
template<class T> struct CComPtr {
    T* p = nullptr;
    T* operator->() const { return p; }
    operator T*() const { return p; }
    T** operator&() { return &p; }
};
template<class T, const GUID* piid = nullptr> struct CComQIPtr : public CComPtr<T> {};
struct CWindow { HWND m_hWnd = nullptr; };
template<class T, class TBase = CWindow, class TWinTraits = void>
class CWindowImpl : public TBase {
public:
    virtual ~CWindowImpl() = default;
    virtual BOOL ProcessWindowMessage(HWND, UINT, WPARAM, LPARAM, LRESULT&, DWORD = 0) { return FALSE; }
};
struct CEvent {
    BOOL Create(void*, BOOL, BOOL, LPCTSTR) { return TRUE; }
    BOOL Set() { return TRUE; }
    BOOL Reset() { return TRUE; }
};
struct CCriticalSection {
    void Enter() {}
    void Leave() {}
};
struct CCritSecLock {
    CCriticalSection& cs;
    explicit CCritSecLock(CCriticalSection& c, bool = true) : cs(c) { cs.Enter(); }
    ~CCritSecLock() { cs.Leave(); }
};
using ::CString;
using ::CStringA;
} // namespace ATL

using ATL::CComPtr;
using ATL::CComQIPtr;
using ATL::CWindowImpl;

#define BEGIN_MSG_MAP(theClass) \
    BOOL ProcessWindowMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT& lResult, DWORD dwMsgMapID = 0) { \
        BOOL bHandled = TRUE; (void)hWnd; (void)uMsg; (void)wParam; (void)lParam; (void)lResult; (void)dwMsgMapID; (void)bHandled;
#define MESSAGE_HANDLER(msg, func) \
        if (uMsg == (msg)) { lResult = func(uMsg, wParam, lParam, bHandled); if (bHandled) return TRUE; }
#define END_MSG_MAP() \
        return FALSE; \
    }

// ATL DECLARE_WND_CLASS: the class name the window registers (no Win32 window classes in the browser).
#define DECLARE_WND_CLASS(WndClassName) static LPCTSTR GetWndClassName() { return WndClassName; }

inline DWORD GetCurrentThreadId() { return 1; }
