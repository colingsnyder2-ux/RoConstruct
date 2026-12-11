// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /GR
namespace boost { template<class T> struct shared_ptr { T* px; void* pn; T* get() const { return px; } }; }
namespace RBX {
class Instance { public: virtual ~Instance(); };
class IAdornable { public: virtual ~IAdornable(); };
struct Adorn { void remove(IAdornable*); };
struct Base {
    void onDescendentRemoving(const boost::shared_ptr<Instance>&);
};
struct Workspace : Base {
    char pad[0x1a8]; Adorn* adorn;
    void onDescendentRemoving(const boost::shared_ptr<Instance>&);
};
void Workspace::onDescendentRemoving(const boost::shared_ptr<Instance>& i)
{
    if (IAdornable* a = dynamic_cast<IAdornable*>(i.get()))
        adorn->remove(a);
    Base::onDescendentRemoving(i);
}
}