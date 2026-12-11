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
struct vtable_base {
    void (*manager)(const function_buffer& in_buffer, function_buffer& out_buffer, int op);
};
inline bool has_empty_target(...) { return false; }
struct function_obj_tag {};
}}
struct B {
    int d[0x16];
    B(const B&);
    ~B();
};
struct A1 { int a; }; struct A2 { int b; }; struct Y : A1, A2 { void m(); };
struct BoundFn {
    void (Y::*f_)();
    struct L : B { } l_;
};
namespace detail { namespace function {
struct basic_vtable0 {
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
template bool basic_vtable0::assign_to<BoundFn>(BoundFn, function_buffer&, function_obj_tag);
}}
}
