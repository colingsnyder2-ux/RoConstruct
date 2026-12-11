// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 21022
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
};
}

namespace RBX { class A; class B; }
namespace boost {
template<class T> struct type {};
namespace _bi {
template<class A1, class A2> struct list2 {
    A1 a1_; A2 a2_;
    list2(A1 a1, A2 a2) : a1_(a1), a2_(a2) {}
};
struct L {
    int v;
    template<class R, class F, class A> R operator()(type<R>, F& f, A& a, long);
};
template<class R, class F, class L> struct bind_t {
    F f_; L l_;
    template<class A1, class A2> R operator()(A1& a1, A2& a2)
    {
        list2<A1&, A2&> a(a1, a2);
        return l_(type<R>(), f_, a, 0);
    }
};
}
namespace detail { namespace function {
union function_buffer { void* obj_ptr; char data; };
template<class FunctionObj, class R, class T0, class T1>
struct function_obj_invoker2 {
    static R invoke(function_buffer& function_obj_ptr, T0 a0, T1 a1)
    {
        FunctionObj* f = reinterpret_cast<FunctionObj*>(&function_obj_ptr.data);
        return (*f)(a0, a1);
    }
};
}}
}
typedef int (*Fn)(void*);
template struct boost::detail::function::function_obj_invoker2<boost::_bi::bind_t<int, Fn, boost::_bi::L>, int, boost::shared_ptr<RBX::A>, boost::shared_ptr<RBX::B> >;