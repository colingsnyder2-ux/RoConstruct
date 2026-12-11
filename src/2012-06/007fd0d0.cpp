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
template<class A1, class A2, class A3, class A4> struct storage4 {
    A1 a1_; A4 a4_;
    storage4(const storage4& o);
    ~storage4();
};
template<class A1, class A2, class A3, class A4> class list4 : private storage4<A1, A2, A3, A4> {
public:
    list4(A1 a1, A2 a2, A3 a3, A4 a4);
};
template<class R, class F, class L> class bind_t {
public:
    bind_t(F f, L const& l) : f_(f), l_(l) {}
    F f_;
    L l_;
};
}
template<class R, class B1, class B2, class B3, class B4, class A1, class A2, class A3, class A4>
_bi::bind_t<R, R (*)(B1, B2, B3, B4), _bi::list4<_bi::value<A1>, A2, A3, _bi::value<A4> > >
bind(R (*f)(B1, B2, B3, B4), A1 a1, A2 a2, A3 a3, A4 a4)
{
    typedef R (*F)(B1, B2, B3, B4);
    typedef _bi::list4<_bi::value<A1>, A2, A3, _bi::value<A4> > list_type;
    return _bi::bind_t<R, F, list_type>(f, list_type(a1, a2, a3, a4));
}
}
namespace RBX { class P; }
typedef boost::weak_ptr<RBX::P> W;
typedef boost::function0<void> Fn;
template boost::_bi::bind_t<void, void (*)(W, int, int, Fn), boost::_bi::list4<boost::_bi::value<W>, boost::arg<1>, boost::arg<2>, boost::_bi::value<Fn> > >
boost::bind<void, W, int, int, Fn, W, boost::arg<1>, boost::arg<2>, Fn>(void (*)(W, int, int, Fn), W, boost::arg<1>, boost::arg<2>, Fn);