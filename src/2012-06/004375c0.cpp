// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace boost {
class __declspec(dllimport) thread {
public:
    thread();
    ~thread();
private:
    void* a; void* b;
};
template<class T> inline void checked_delete(T* x) { delete x; }
template<class T> class scoped_ptr {
    T* ptr;
    typedef scoped_ptr<T> this_type;
public:
    explicit scoped_ptr(T* p = 0) : ptr(p) {}
    ~scoped_ptr() { boost::checked_delete(ptr); }
    void reset(T* p = 0) { this_type(p).swap(*this); }
    void swap(scoped_ptr& b) { T* tmp = b.ptr; b.ptr = ptr; ptr = tmp; }
};
template class scoped_ptr<thread>;
}