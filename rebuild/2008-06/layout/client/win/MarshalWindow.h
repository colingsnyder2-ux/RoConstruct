// MarshalWindow.h
// Declares CMarshalWindow.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <atlbase.h>
#include <atlwin.h>
#include <atlsync.h>

namespace RBX {
class EventDataBase;

// Native window/registry recovery; original global initialization remains open.
class CMarshalWindow : public ATL::CWindowImpl<CMarshalWindow> {
public:
    DECLARE_WND_CLASS("Roblox.MarshalWindow")   // orig WNDCLASSEX name 0x811c60
    unsigned references;
    DWORD threadId;
    ATL::CCriticalSection criticalSection;

    explicit CMarshalWindow(DWORD);
    virtual ~CMarshalWindow();
    void post(EventDataBase*);
    BEGIN_MSG_MAP(CMarshalWindow)
        MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
        MESSAGE_HANDLER(WM_USER + 101, OnMarshalEvent)
    END_MSG_MAP()
    virtual void OnFinalMessage(HWND);
    LRESULT OnDestroy(UINT, WPARAM, LPARAM, BOOL&);
    LRESULT OnMarshalEvent(UINT, WPARAM, LPARAM, BOOL&);
};
}
