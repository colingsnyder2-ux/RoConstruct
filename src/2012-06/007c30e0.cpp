// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct S
{
    void g(int);
    void h();
    unsigned char pad[0x31c];
    bool flag;
    void f(int);
};
void S::f(int x)
{
    if (!flag)
    {
        flag = true;
        g(x);
        h();
    }
}