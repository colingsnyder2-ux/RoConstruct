// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP q2: server mined unit src/2008-06/0044bee0.cpp copied for compile.
// from server: 100% by king_originala
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Control {
    virtual ~Control();
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    volatile long strong;
    volatile long weak;
    void release();
};

struct Object {
    void set(void*);
};

struct Shared {
    Object* pointer;
    Control* control;

    ~Shared()
    {
        if (control)
            control->release();
    }

    Object* get() const { return pointer; }
};

inline void Control::release()
{
    if (_InterlockedDecrement(&strong) == 0) {
        dispose();
        if (_InterlockedDecrement(&weak) == 0)
            destroy();
    }
}

struct Lock {
    void acquire();
    void release();
};

struct Guard {
    Lock* lock;
    bool acquired;

    Guard(Lock* p) : lock(p)
    {
        lock->acquire();
        acquired = true;
    }

    ~Guard()
    {
        if (acquired)
            lock->release();
    }
};

extern Lock q2_cfgLock;
extern void* q2_cfgSingleton;
Shared __cdecl create();
Shared __cdecl factory();

void* __cdecl f()
{
    Guard guard(&q2_cfgLock);
    if (q2_cfgSingleton == 0) {
        Shared object = create();
        object.pointer->set(factory().get());
    }
    return q2_cfgSingleton;
}
