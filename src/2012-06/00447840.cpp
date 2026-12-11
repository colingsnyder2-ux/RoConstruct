// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace boost {
namespace mpl { struct true_ {}; struct false_ {}; }
namespace detail { namespace function {
class X;
union function_buffer {
    void* obj_ptr;
    struct { const void* type; bool const_qualified; bool volatile_qualified; } type;
    void (*func_ptr)();
    struct { void (X::*memfunc_ptr)(int); void* obj_ptr; } bound_memfunc_ptr;
    char data;
};
enum functor_manager_operation_type { clone_functor_tag, move_functor_tag, destroy_functor_tag, check_functor_type_tag, get_functor_type_tag };
struct vtable_base {
    void (*manager)(const function_buffer& in_buffer, function_buffer& out_buffer, functor_manager_operation_type op);
};
inline bool has_empty_target(...) { return false; }
struct function_obj_tag {};
}}
class function_base {
public:
    function_base() : vtable(0) {}
    bool empty() const { return !vtable; }
    detail::function::vtable_base* vtable;
    mutable detail::function::function_buffer functor;
};
struct vtable_type {
    detail::function::vtable_base base;
    void* invoker;
    void clear(detail::function::function_buffer& functor) const {
        if (base.manager) base.manager(functor, functor, detail::function::destroy_functor_tag);
    }
};
class function0 : public function_base {
public:
    function0(const function0& f) : function_base() { this->assign_to_own(f); }
    ~function0() { clear(); }
    void clear() {
        if (vtable) {
            reinterpret_cast<vtable_type*>(vtable)->clear(this->functor);
            vtable = 0;
        }
    }
    void assign_to_own(const function0& f) {
        if (!f.empty()) {
            this->vtable = f.vtable;
            f.vtable->manager(f.functor, this->functor, detail::function::clone_functor_tag);
        }
    }
};
struct BoundFn {
    void (*f_)(void*, function0);
    struct L { void* a1_; function0 a2_; } l_;
};
namespace detail { namespace function {
struct basic_vtable1 {
    vtable_base base;
    void* invoker;
    template<typename FunctionObj> void assign_functor(FunctionObj f, function_buffer& functor, mpl::false_);
    template<typename FunctionObj> bool assign_to(FunctionObj f, function_buffer& functor, function_obj_tag) {
        if (!boost::detail::function::has_empty_target(&f)) {
            assign_functor(f, functor, mpl::false_());
            return true;
        } else {
            return false;
        }
    }
};
template bool basic_vtable1::assign_to<BoundFn>(BoundFn, function_buffer&, function_obj_tag);
}}
}