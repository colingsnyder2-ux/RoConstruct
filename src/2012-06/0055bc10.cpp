// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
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

namespace RBX {
class Instance;
namespace Reflection {
class Type {
public:
    template<class T> static const Type& singleton();
};
struct Holder {
    template<class T> void assign(const T& v);
};
class Value {
public:
    const Type* type;
    Holder holder;
    template<class T> void set(const T& v)
    {
        type = &Type::singleton<T>();
        holder.assign(v);
    }
};
}
class __multiple_inheritance C;
template<class R, class A1, class A2, class A3, class A4, class A5>
void call5(C* obj, R (C::*f)(A1, A2, A3, A4, A5), Reflection::Value& result, const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5)
{
    result.set((obj->*f)(a1, a2, a3, a4, a5));
}
template void call5<boost::shared_ptr<Instance>, int, std::string, int, int, int>(C*, boost::shared_ptr<Instance> (C::*)(int, std::string, int, int, int), Reflection::Value&, const int&, const std::string&, const int&, const int&, const int&);
}