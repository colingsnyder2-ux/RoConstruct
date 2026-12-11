// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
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
};
}

namespace boost {
namespace detail {
class weak_count {
public:
    sp_counted_base* pi_;
    weak_count(weak_count const& r) : pi_(r.pi_) { if (pi_ != 0) _InterlockedIncrement(&pi_->weak_count_); }
    ~weak_count() { if (pi_ != 0) pi_->weak_release(); }
};
}
template<class T> class weak_ptr {
public:
    T* px;
    detail::weak_count pn;
};
template<int I> struct arg {};
namespace _bi {
template<class T> struct value {
    T t_;
    value(T const& t) : t_(t) {}
};
template<class A1, class A2> struct storage2 {
    A1 a1_; A2 a2_;
    storage2(A1 a1, A2 a2);
    ~storage2();
};
template<class A1, class A2, class A3> struct storage3;
template<class A1, class A2, int I> struct storage3<A1, A2, boost::arg<I> > : public storage2<A1, A2> {
    typedef storage2<A1, A2> inherited;
    storage3(A1 a1, A2 a2, boost::arg<I>) : storage2<A1, A2>(a1, a2) {}
};
}
}
namespace RBX { class P; }
template struct boost::_bi::storage3<boost::_bi::value<boost::weak_ptr<RBX::P> >, boost::_bi::value<int>, boost::arg<1> >;