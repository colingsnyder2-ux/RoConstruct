// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct A { int a; };
struct B { int b; };
struct T : A, B { void m(float, float); };
struct slot {
    virtual void call(float a, float b);
    int pad[2];
    void (T::*f)(float, float);
    T* obj;
};
void slot::call(float a, float b)
{
    (obj->*f)(a, b);
}