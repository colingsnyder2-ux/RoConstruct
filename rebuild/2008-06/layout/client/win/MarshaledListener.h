// =============================================================================
// MarshaledListener.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MarshaledListener.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include "util/Events.h"
#include "util/MarshalWindow.h"
#include "util/EventDataBase.h"
#include "util/Object.h"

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
