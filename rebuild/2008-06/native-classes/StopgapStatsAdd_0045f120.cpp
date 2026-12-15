// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#define Control Control_0045f120
#define ItemBase ItemBase_0045f120
#define Shared Shared_0045f120
#define StatsItem StatsItem_0045f120
#include <string>
#define String String_0045f120
#define Temporary Temporary_0045f120
// STOPGAP: 0045f120 addTime + 0045f230 addCount from server-exact mined analog (src/2008-06/0045f120.cpp); local stubs. X6
// from server: 100% by king_originala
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
