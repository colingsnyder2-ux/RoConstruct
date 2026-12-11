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

namespace RBX {
struct IA { virtual ~IA(); };
struct IB { virtual ~IB(); int d[4]; };
struct IC { virtual ~IC(); };
struct ID { virtual ~ID(); };
class Instance : public IA, public IB, public IC, public ID {
public:
    virtual ~Instance();
    char pad[0x1f0 - 0x20];
};
template<class T> class DescribedCreatable : public Instance {
public:
    virtual ~DescribedCreatable() {}
};
struct Connection { ~Connection(); void* p; };
class Sky;
class Lighting : public DescribedCreatable<Lighting> {
public:
    Connection connection;
    boost::shared_ptr<Sky> sky;
    Lighting();
};
Lighting::Lighting()
{
}
}