// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
namespace RBX {
class Instance { public: virtual ~Instance(); };
class IAdornable : public Instance { };
}
struct M { void add(RBX::IAdornable *); };
struct S {
    char pad[0xb0];
    M *m;
    void base(RBX::Instance *);
    void f(RBX::Instance *a);
};
void S::f(RBX::Instance *a)
{
    base(a);
    RBX::IAdornable *g = dynamic_cast<RBX::IAdornable *>(a);
    if (g)
        m->add(g);
}
