// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Base { double d[0x11]; Base(const Base&); ~Base(); };
struct Sub : Base { };
struct Functor { void* fn; Sub l; };
struct function {
    void* vtable;
    function(Functor f, int = 0);
    void assign_to(Functor f);
};
function::function(Functor f, int) : vtable(0)
{
    assign_to(f);
}
