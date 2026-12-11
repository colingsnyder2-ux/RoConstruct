// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
void operator delete(void*) throw();
struct Base { char pad[0x38]; ~Base(); };
struct D : Base {
    void* p38; void* p3c;
    __forceinline ~D() { operator delete(p3c); operator delete(p38); }
};
void f(D* d) { delete d; }