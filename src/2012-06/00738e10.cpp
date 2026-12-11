// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Desc;
extern Desc prop_A;
extern Desc prop_B;
struct S {
    void base();
    void raisePropertyChanged(Desc&);
    void f();
};
void S::f()
{
    base();
    raisePropertyChanged(prop_A);
    raisePropertyChanged(prop_B);
}