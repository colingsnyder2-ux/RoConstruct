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
struct X; struct A { int a; }; struct B { int b; }; struct Y : A, B { void m(); };
struct F {
    void (Y::*f)();
    shared_ptr<X> a;
    bool b;
};
namespace detail { namespace function {
union function_buffer { void* obj_ptr; char data; };
struct function_obj_tag {};
struct basic_vtable0 {
    void* manager;
    void* invoker;
    template<typename Fn> bool assign_to(Fn f, function_buffer& functor) {
        typedef function_obj_tag tag;
        return assign_to(f, functor, tag());
    }
    template<typename Fn> bool assign_to(Fn f, function_buffer& functor, function_obj_tag);
};
template bool basic_vtable0::assign_to<F>(F, function_buffer&);
}}
}