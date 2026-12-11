// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)
extern void (__cdecl *free_import)(void*);
struct Counts { volatile long strong; volatile long weak; };
struct Obj
{
    virtual void destroy(int flags);
    virtual void slot1();
    virtual bool check();
};inline void intrusive_ptr_release(Obj* p)
{
    char* a = (char*)p + 5;
    Obj* o = a ? (Obj*)(a - 5) : 0;
    Counts* c = (Counts*)((char*)o - 8);
    if (_InterlockedDecrement(&c->strong) == 0)
    {
        o->destroy(0);
        if (_InterlockedDecrement(&c->weak) == 0)
            free_import(c);
    }
}
template<class T> struct intrusive_ptr
{
    T* p;
    intrusive_ptr() : p(0) {}
    intrusive_ptr(T* q, bool) : p(q) {}
    intrusive_ptr(const intrusive_ptr& o);
    ~intrusive_ptr() { if (p != 0) intrusive_ptr_release(p); }
    T* get() const { return p; }
    T* operator->() const { return p; }
    typedef T* intrusive_ptr::*unspecified_bool_type;
    operator unspecified_bool_type() const { return p == 0 ? 0 : &intrusive_ptr::p; }
    bool operator!() const { return p == 0; }
};
typedef intrusive_ptr<Obj> Ptr;
bool try_add_ref(void*);
struct Weak { Obj* p; Ptr lock() const { if (p && try_add_ref((char*)p + 5)) return Ptr(p, false); return Ptr(); } };
struct Conn { Weak w; bool connected() const; };bool Conn::connected() const
{
    Ptr sp(w.lock());
    return sp && sp->check();
}


