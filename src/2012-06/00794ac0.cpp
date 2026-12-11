// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GF /GS- /EHsc /MD /Ob1 /Oy
bool __cdecl chk(int);
struct S {
    char pad[0x214];
    int x;
    void g(int);
    void f(int a);
};
void S::f(int a)
{
    if (!chk(a)) {
        g(a);
        x = 0;
    }
}