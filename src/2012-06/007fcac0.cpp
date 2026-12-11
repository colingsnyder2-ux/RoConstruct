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

namespace boost {
namespace detail {
class weak_count {
public:
    sp_counted_base* pi_;
    weak_count(weak_count const& r) : pi_(r.pi_) { if (pi_ != 0) _InterlockedIncrement(&pi_->weak_count_); }
    ~weak_count() { if (pi_ != 0) pi_->weak_release(); }
};
namespace function {
struct X;
union function_buffer {
    void* obj_ptr;
    struct type_t { const void* type; bool c; bool v; } type;
    void (*func_ptr)();
    struct bound_memfunc_ptr_t { void (X::*memfunc_ptr)(int); void* obj_ptr; } bound_memfunc_ptr;
    double d;
    char data[0x18];
};
enum functor_manager_operation_type { clone_functor_tag, move_functor_tag, destroy_functor_tag, check_functor_type_tag, get_functor_type_tag };
struct vtable_base {
    void (*manager)(const function_buffer& in_buffer, function_buffer& out_buffer, functor_manager_operation_type op);
    void clear(function_buffer& functor)
    {
        if (manager)
            manager(functor, functor, destroy_functor_tag);
    }
};
}}
template<class T> class weak_ptr {
public:
    T* px;
    detail::weak_count pn;
};
class function_base {
public:
    function_base() : vtable(0) {}
    bool empty() const { return !vtable; }
    detail::function::vtable_base* vtable;
    mutable detail::function::function_buffer functor;
};
template<class R> class function0 : public function_base {
public:
    function0(const function0& f) : function_base() { assign_to_own(f); }
    ~function0() { if (this->vtable) this->vtable->clear(this->functor); }
    void assign_to_own(const function0& f)
    {
        if (!f.empty()) {
            this->vtable = f.vtable;
            f.vtable->manager(f.functor, this->functor, detail::function::clone_functor_tag);
        }
    }
};
template<int I> struct arg {};
namespace _bi {
template<class T> struct value {
    T t_;
    value(T const& t) : t_(t) {}
};
template<class A1, class A2, class A3, class A4, class A5, class A6> struct storage6 {
    A3 a3_; A4 a4_; A5 a5_; A6 a6_;
    storage6(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6);
    ~storage6();
};
template<class A1, class A2, class A3, class A4, class A5, class A6, class A7> struct storage7 : public storage6<A1, A2, A3, A4, A5, A6> {
    typedef storage6<A1, A2, A3, A4, A5, A6> inherited;
    storage7(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7) : inherited(a1, a2, a3, a4, a5, a6), a7_(a7) {}
    A7 a7_;
};
}
}
namespace RBX { class P; class Q; }
template struct boost::_bi::storage7<boost::arg<1>, boost::arg<2>, boost::_bi::value<boost::weak_ptr<RBX::P> >, boost::_bi::value<int>, boost::_bi::value<int>, boost::_bi::value<boost::shared_ptr<RBX::Q> >, boost::_bi::value<boost::function0<void> > >;