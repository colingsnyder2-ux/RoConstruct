// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <vector>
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
    void weak_add_ref() { _InterlockedIncrement(&weak_count_); }
    void release() {
        if (_InterlockedDecrement(&use_count_) == 0) { dispose(); weak_release(); }
    }
    void weak_release() { if (_InterlockedDecrement(&weak_count_) == 0) destroy(); }
};
class weak_count;
class shared_count {
public:
    sp_counted_base* pi_;
    shared_count() : pi_(0) {}
    shared_count(shared_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~shared_count() { if (pi_ != 0) pi_->release(); }
    shared_count& operator=(shared_count const& r) {
        sp_counted_base* tmp = r.pi_;
        if (tmp != pi_) { if (tmp != 0) tmp->add_ref_copy(); if (pi_ != 0) pi_->release(); pi_ = tmp; }
        return *this;
    }
    void swap(shared_count& r) { sp_counted_base* tmp = r.pi_; r.pi_ = pi_; pi_ = tmp; }
};
class weak_count {
public:
    sp_counted_base* pi_;
    weak_count() : pi_(0) {}
    weak_count(shared_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->weak_add_ref(); }
    weak_count(weak_count const& r) : pi_(r.pi_) { if (pi_ != 0) pi_->weak_add_ref(); }
    ~weak_count() { if (pi_ != 0) pi_->weak_release(); }
};
}
template<class T> class shared_ptr {
public:
    T* px;
    detail::shared_count pn;
    shared_ptr() : px(0), pn() {}
    template<class Y> shared_ptr(shared_ptr<Y> const& r) : px(r.px), pn(r.pn) {}
    T* operator->() const { return px; }
    T* get() const { return px; }
    void swap(shared_ptr<T>& other) { T* t = px; px = other.px; other.px = t; pn.swap(other.pn); }
    void reset() { shared_ptr<T>().swap(*this); }
};
template<class T> class weak_ptr {
public:
    T* px;
    detail::weak_count pn;
    weak_ptr() : px(0), pn() {}
    template<class Y> weak_ptr(shared_ptr<Y> const& r) : px(r.px), pn(r.pn) {}
};
}

namespace RBX {
class Instance;
class World;
struct Primitive { char pad[0xa4]; World* world; };
class PartInstance { public: char pad[0x170]; Primitive* primitive; };
class RootInstance;
boost::shared_ptr<PartInstance> shared_from(PartInstance* p);
void getParts(Instance* root, std::vector<boost::weak_ptr<PartInstance> >& out);
class MegaDragger {
public:
    boost::weak_ptr<PartInstance> mousePart;
    std::vector<boost::weak_ptr<PartInstance> > dragParts;
    bool joined;
    RootInstance* rootInstance;
    PartInstance* part;
    World* world;
    MegaDragger(PartInstance* mousePart, Instance* selection, PartInstance* part, RootInstance* rootInstance);
};
MegaDragger::MegaDragger(PartInstance* mousePart, Instance* selection, PartInstance* part, RootInstance* rootInstance)
    : mousePart(shared_from(mousePart)), joined(true), rootInstance(rootInstance), part(part), world(part->primitive->world)
{
    getParts(selection, dragParts);
}
}
