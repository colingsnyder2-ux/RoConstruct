// =============================================================================
// StopgapStatsAdd_0045f120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/StopgapStatsAdd_0045f120.cpp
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

#define Control Control_0045f120
#define ItemBase ItemBase_0045f120
#define Shared Shared_0045f120
#define StatsItem StatsItem_0045f120
#include <string>
#define String String_0045f120
#define Temporary Temporary_0045f120
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)

struct Control
{
    virtual void unused();
    virtual void dispose();
    virtual void destroy();

    volatile long strong;
    volatile long weak;

    void release();
};

__forceinline void Control::release()
{
    if (_InterlockedDecrement(&strong) == 0)
    {
        dispose();
        if (_InterlockedDecrement(&weak) == 0)
            destroy();
    }
}

typedef std::string String;

struct StatsItem;

struct ItemBase
{
    virtual void unused();
    virtual void setName(const String&);

    inline void attach(StatsItem*);
};

namespace RBX { class Instance { public: void setParent(Instance*); }; }
inline void ItemBase::attach(StatsItem* parent) { ((RBX::Instance*)this)->setParent((RBX::Instance*)parent); }
struct Temporary
{
    ItemBase* object;
    Control* control;

    ~Temporary();
};

__forceinline Temporary::~Temporary()
{
    if (control)
        control->release();
}

struct Shared
{
    ItemBase* object;
    Control* control;

    Shared(const Temporary&);
    ~Shared();
};

__forceinline Shared::Shared(const Temporary& source)
    : object(source.object), control(source.control)
{
    if (control)
        _InterlockedIncrement(&control->strong);
}

__forceinline Shared::~Shared()
{
    if (control)
        control->release();
}

Temporary __cdecl createTime(void*);
Temporary __cdecl createCount(void*);

struct StatsItem : ItemBase
{
    StatsItem* addTime(const char*, void*);
    StatsItem* addCount(const char*, void*);
};
#define ADD(NAME, CREATE) StatsItem* StatsItem::NAME(const char* name, void* argument) { Shared item(CREATE(argument)); { String text(name); item.object->setName(text); }   item.object->attach(this); return (StatsItem*)item.object; }
ADD(addTime, createTime)
ADD(addCount, createCount)
