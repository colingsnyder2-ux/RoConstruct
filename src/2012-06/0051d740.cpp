// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
struct F {
    struct VT { void* manager; void (*destroy)(void*); };
    VT* vt;
    int functor[3];
    ~F() { if (vt) vt->destroy(functor); }
};
struct P { std::string s; int x; F f; ~P(); };
P::~P() {}