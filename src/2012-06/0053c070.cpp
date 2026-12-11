// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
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
    void weak_add_ref() { _InterlockedIncrement(&weak_count_); }
    void release() {
        if (_InterlockedDecrement(&use_count_) == 0) { dispose(); weak_release(); }
    }
    void weak_release() { if (_InterlockedDecrement(&weak_count_) == 0) destroy(); }
};
class weak_count;
class shared_count {
public:
    sp_counted_base* pi_;
    shared_count() : pi_(0) {}
    shared_count(shared_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~shared_count() { if (pi_ != 0) pi_->release(); }
    shared_count& operator=(shared_count const& r) {
        sp_counted_base* tmp = r.pi_;
        if (tmp != pi_) { if (tmp != 0) tmp->add_ref_copy(); if (pi_ != 0) pi_->release(); pi_ = tmp; }
        return *this;
    }
    void swap(shared_count& r) { sp_counted_base* tmp = r.pi_; r.pi_ = pi_; pi_ = tmp; }
};
class weak_count {
public:
    sp_counted_base* pi_;
    weak_count() : pi_(0) {}
    weak_count(shared_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->weak_add_ref(); }
    weak_count(weak_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->weak_add_ref(); }
    ~weak_count() { if (pi_ != 0) pi_->weak_release(); }
};
}
template<class T> class shared_ptr {
public:
    T* px;
    detail::shared_count pn;
    shared_ptr() : px(0), pn() {}
    template<class Y> shared_ptr(shared_ptr<Y> const& r) : px(r.px), pn(r.pn) {}
    T* operator->() const { return px; }
    T* get() const { return px; }
    void swap(shared_ptr<T>& other) { T* t = px; px = other.px; other.px = t; pn.swap(other.pn); }
    void reset() { shared_ptr<T>().swap(*this); }
};
template<class T> class weak_ptr {
public:
    T* px;
    detail::weak_count pn;
    weak_ptr() : px(0), pn() {}
    template<class Y> weak_ptr(shared_ptr<Y> const& r) : px(r.px), pn(r.pn) {}
};
}

namespace RBX {
class Instance;
struct Signal {
    void operator()(boost::shared_ptr<Instance> p, int a);
};
class Player {
public:
    char pad[0x158];
    Signal sig;
    void fire(boost::shared_ptr<Instance> p, int a);
};
void Player::fire(boost::shared_ptr<Instance> p, int a)
{
    sig(p, a);
}
}
