// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern char d1[], d2[], d3[];
struct S {
    char pad[0x24c];
    int v;
    void notify(void *);
    void f(int n);
};
void S::f(int n)
{
    if (v != n) {
        v = n;
        notify(d3);
        notify(d2);
    }
}
