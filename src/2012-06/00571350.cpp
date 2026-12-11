// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
extern "C" long __cdecl _InterlockedIncrement(long volatile*);
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)
namespace boost {
namespace detail {
class sp_counted_base {
public:
    long use_count_;
    long weak_count_;
    virtual ~sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy() { delete this; }
    void add_ref_copy() { _InterlockedIncrement(&use_count_); }
    void release() {
        if (_InterlockedDecrement(&use_count_) == 0) { dispose(); weak_release(); }
    }
    void weak_release() { if (_InterlockedDecrement(&weak_count_) == 0) destroy(); }
};
class shared_count {
public:
    sp_counted_base* pi_;
    shared_count() : pi_(0) {}
    shared_count(shared_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~shared_count() { if (pi_ != 0) pi_->release(); }
};
}
template<class T> class shared_ptr {
public:
    T* px;
    detail::shared_count pn;
    T* get() const { return px; }
    T* operator->() const { return px; }
};
}

namespace FLog { extern unsigned char NetworkInstances; }
namespace RBX {
void FastLog(unsigned char level, const char* fmt, const void* p);
void FastLogV(int level, const char* fmt, ...);
class Instance { public: void removeFromParent(); };
namespace Network {
class Replicator : public Instance {
public:
    char pad[0x61];
    bool flag61;
};
void removeReplicator(boost::shared_ptr<Replicator> r)
{
    if (FLog::NetworkInstances)
        FastLogV(FLog::NetworkInstances, "Removing replicator instance: %p", r.get());
    r->flag61 = false;
    r->removeFromParent();
}
}}
