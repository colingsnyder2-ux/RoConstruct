// MarshaledListener.h
// Declares MarshaledListener, EventData, FilteredListener.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/Events.h"
#include <atlbase.h>
#include <atlwin.h>
#include <atlsync.h>
#include "util/Object.h"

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
namespace RBX {
// Original vtable 0080f860 and scalar destructor 00421110: no owning members.
class EventDataBase {
public:
    virtual void execute() = 0;
    virtual ~EventDataBase() throw() {}
};
}

namespace RBX {
CMarshalWindow* __cdecl acquireMarshalWindow();
void __cdecl releaseMarshalWindow(CMarshalWindow*);

// INFERRED: from binary evidence at 00464af0 - EventData layout observation.
// The binary's EventData constructor initializes [esi+0x0]=vptr(0x81b390),
// [esi+0x4]=listener(NULL), [esi+0x8]=reserved(0), [esi+0xC]=event,
// [esi+0x10]=source, [esi+0x14]=flag(1). These offsets are inferred from
// the assembly and match the C++ class layout.
// The binary's EventData constructor initializes [esi+0x0]=vptr(0x81b390),
// [esi+0x4]=listener(NULL), [esi+0x8]=reserved(0), [esi+0xC]=event,
// [esi+0x10]=source, [esi+0x14]=flag(1). These offsets are inferred from
// the assembly and match the C++ class layout.

// Inactive recovery. Original RTTI proves four template parameters and the
// Listener base; selected Selection dispatch/filter bodies match. Global lifetime
// and game integration remain open.
template<class Source, class Event, class Target = Source, class TargetEvent = Event>
class MarshaledListener : public Listener<Source, Event> {
public:
    class EventData : public EventDataBase {
    public:
        boost::shared_ptr<const Source> source;
        MarshaledListener* listener;
        Event event;
        EventData(MarshaledListener* owner, const Source* from, Event value)
            : listener(owner), event(value)
        {
            setSource(from);
        }
        void setSource(const Source* from) { source = shared_from(from); }
        virtual ~EventData()
        {
            if (listener) listener->remove(this);
        }
        virtual void execute()
        {
            if (listener) {
                try {
                    listener->remove(this);
                    listener->onMarshaledEvent(static_cast<const Target*>(source.get()), event);
                } catch (...) {
                }
                listener = NULL;
            }
        }
    };
    std::vector<EventData*> pending;
    DWORD threadId;
    CMarshalWindow* window;

    MarshaledListener() : threadId(GetCurrentThreadId()), window(acquireMarshalWindow()) {}
    virtual ~MarshaledListener() { detach(); releaseMarshalWindow(window); }
    virtual void onEvent(const Source* source, Event event) throw()
    {
        ATL::CCritSecLock lock(window->criticalSection);
        marshal(source, event);
    }
    virtual void onMarshaledEvent(const Target*, TargetEvent) = 0;
    virtual void marshal(const Source* source, Event event) throw()
    {
        EventData* data = new EventData(this, source, event);
        pending.push_back(data);
        window->post(data);
    }
    void remove(EventData* data)
    {
        ATL::CCritSecLock lock(window->criticalSection);
        for (std::vector<EventData*>::iterator it = pending.begin(); it != pending.end(); ++it) {
            if (*it == data) {
                pending.erase(it);
                break;
            }
        }
    }
    void detach()
    {
        ATL::CCritSecLock lock(window->criticalSection);
        for (std::vector<EventData*>::iterator it = pending.begin(); it != pending.end(); ++it)
            (*it)->listener = NULL;
        pending.erase(pending.begin(), pending.end());
    }
};

template<class Source, class Event, class Target = Source, class TargetEvent = Event>
class FilteredListener : public MarshaledListener<Source, Event, Target, TargetEvent> {
public:
    virtual void marshal(const Source* source, Event event) throw()
    {
        for (std::vector<EventData*>::iterator it = pending.begin(); it != pending.end(); ++it) {
            if (filter(source, event, (*it)->source.get(), (*it)->event)) {
                if ((*it)->source.get() != source) (*it)->setSource(NULL);
                return;
            }
        }
        MarshaledListener<Source, Event, Target, TargetEvent>::marshal(source, event);
    }
    virtual bool filter(const Source*, const Event&, const Source*, const Event&) = 0;
};
}
