// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /arch:SSE
extern char d1[];
struct S {
    char pad[0x88];
    double v;
    void notify(void *);
    void f(double n);
};
void S::f(double n)
{
    if (n != v) {
        v = n;
        notify(d1);
    }
}



